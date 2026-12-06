/* ROM 0x0EF3E2: print the sound-driver "STYLE/HPOS/VPOS/COLOR" debug line.
 * Sets the text cursor to row 0x1B, column 0 (Line-A $A00D with the long
 * 0x001B0000, whose high word is the row), then prints the record at
 * A5-0x737E (0x400882) with the format " STYLE:%4.4x HPOS:%3d VPOS:%3d
 * COLOR:%2.2x" (Line-A $A00E): byte +0xE as a long, word +6, word +0xA and
 * the long +2 as its four arguments, then drops the 0x14 bytes of arguments.
 *
 *   0EF3E2  move.l #$1b0000,-(a7) ; 0EF3E8 dc.w $a00d (nop)
 *   0EF3EC  lea.l -$737e(a5),a0 ; 0EF3F0 clr.l d0
 *   0EF3F2  move.b $e(a0),d0 ; 0EF3F6 move.l d0,-(a7)
 *   0EF3F8  move.w $a(a0),-(a7) ; 0EF3FC move.w $6(a0),-(a7)
 *   0EF400  move.l $2(a0),-(a7) ; 0EF404 pea.l $ef412(pc)
 *   0EF408  dc.w $a00e (nop) ; 0EF40C adda.w #$14,a7 ; 0EF410 rts
 *
 * Line-A services modelled through the 0x0EA2BC dispatcher: $a00d ->
 * Bb_0EE83C (text cursor), $a00e -> Bb_0EE478 (formatted print).
 * Fixed: the dispatcher hands A0 = the stacked PC to the handler (the $a00e
 * handler's D0/A0 movem saves 0x0EF40C, not the caller's A0) and the frame
 * carries the CPU's supervisor SR with the Z of 0x0EF3F2's move.b.
 * Fixed (r6 stack check): both $A00D/$A00E SR words now take the caller's live
 * mask (r->sr & 0xFF00) and the CCR of the instruction before the trap (the
 * 0x0EF3E2 move.l #imm leaves N=Z=0, the 0x0EF400 move.l $2(a0),-(a7) sets
 * N/Z of that long), never the stale CCR bits. When the capture has no SR
 * sidecar (r->sr 0) the ROM's supervisor mask 0x2700 is kept.
 */
#include "bb_auto.h"

/* Line-A dispatcher 0x0EA2BC (index = low 7 bits of the dc.w $A0xx): build the
 * exception frame with the caller's stack arguments at A6+0xC, save D0/A0 in
 * the frame at A6-8/A6-4, run the handler (the ROM's jsr returns to 0x0EA2DA)
 * and reload D0/A0. */
static int sLineA(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint16_t sr,
                  int (*handler)(const f3mem_t *, f3regs_t *))
{
    const uint32_t sv_a6 = r->a[6];
    uint32_t frame;

    r->a[7] -= 8u;                                   /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, sr);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                          /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                                   /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->a[0] = ret_pc;                                /* 0x0EA2C4-0x0EA2CC */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)(rd16(m, ret_pc - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f */
    push_long(m, r, 0x000EA2DAu);                    /* 0x0EA2D4 jsr handler */
    if (handler(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);                   /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                        /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = frame + 12u;
    return 0;
}

int Bb_0EF3E2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    push_long(m, r, 0x001B0000u);                    /* 0x0EF3E2 move.l #$1b0000,-(a7) */
    /* 0x0EF3E8 dc.w $a00d: Line-A 0x0D -> Bb_0EE83C, cursor = row 0x1B col 0.
     * The push above leaves N=Z=0, so the stacked SR is just the live mask. */
    if (sLineA(m, r, 0x000EF3ECu, (uint16_t)(0x2700u | (r->sr & 0xFF00u)),
               Bb_0EE83C) < 0)
        return -1;

    r->a[0] = a5 - 0x737Eu;                          /* 0x0EF3EC lea.l -$737e(a5),a0 */
    r->d[0] = 0u;                                    /* 0x0EF3F0 clr.l d0 */
    r->d[0] = rd8(m, r->a[0] + 0x0Eu);               /* 0x0EF3F2 move.b $e(a0),d0 (long) */
    push_long(m, r, r->d[0]);                        /* 0x0EF3F6 move.l d0,-(a7) */
    push_word(m, r, rd16(m, r->a[0] + 0x0Au));       /* 0x0EF3F8 move.w $a(a0),-(a7) */
    push_word(m, r, rd16(m, r->a[0] + 0x06u));       /* 0x0EF3FC move.w $6(a0),-(a7) */
    {
        /* 0x0EF400 move.l $2(a0),-(a7): the trap stacks N/Z of THIS long. */
        uint32_t v = rd32(m, r->a[0] + 0x02u);
        uint16_t ccr = (uint16_t)((v == 0u ? 0x04u : 0u) |
                                  ((v & 0x80000000u) ? 0x08u : 0u));

        push_long(m, r, v);
        push_long(m, r, 0x000EF412u);                /* 0x0EF404 pea.l $ef412(pc) */
        /* 0x0EF408 dc.w $a00e: Line-A 0x0E -> Bb_0EE478, formatted print */
        if (sLineA(m, r, 0x000EF40Cu, (uint16_t)(0x2700u | (r->sr & 0xFF00u) | ccr),
                   Bb_0EE478) < 0)
            return -1;
    }
    r->a[7] += 0x14u;                                /* 0x0EF40C adda.w #$14,a7 */
    r->a[7] += 4u;                                   /* 0x0EF410 rts */
    return 0;
}
