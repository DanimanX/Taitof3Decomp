/* ROM 0x0B5DEC: round-intro repaint step — pop the one-word Line-A argument
 * and repaint the two message lines through 0x01C87E (the already-painted
 * branch: 0x01C98A refills the 0x201/0x202 line-RAM cells addressed by the
 * row table at A0+0x64D4, index = word A5-0x8000 * 2), then return.
 *
 *   0B5DEC 548F      addq.l #2,a7
 *   0B5DEE 4EB9 0001C87E  jsr $1c87e.l
 *   0B5DF4 4E75      rts
 *
 * 0x01C87E takes the short path when A5+0x344 is already set (it only runs
 * 0x01C98A and clears the flag); with the flag clear it paints row by row and
 * yields through $A038/$A010, which no single-activation capture covers, so
 * that side returns -1.
 *
 * Capture: F3_INJECT=0B5DEC F3_INJECT_AT=01B6E0 F3_EXIT=0B5DF4 F3_EXITPC=1
 * F3_INJECT_ABORT=1 F3_POKE8=408344=01 F3_NOIRQ=1, state P_play2500: 4/4
 * pairs (D0/A0/A1 = the line-RAM cells, gfx RAM rewritten).
 * Fix: F3_EXITPC=1 posts the capture at the 0x0B5DF4 rts, so SP ends at
 * entry+2; the trailing rts +4 was wrong.
 * Fix: the Line-A 0xA038 frames need SR 0x2704 and PC 0x01C99E / 0x01C9BC. */
#include "bb_auto.h"

/* ROM 0x0EA2BC Line-A 0xA038 text-RAM service (0x0EE180): with the code word
 * and the row word pushed, returns the line-RAM cell address in D0 (and in
 * the dispatcher's A6-8 slot) and leaves the two pushed words to the caller's
 * adda.w #4,a7. */
static uint32_t text_cell(const f3mem_t *m, f3regs_t *r, uint32_t code, uint32_t row,
                          uint32_t ret_pc)
{
    uint32_t sv_a6 = r->a[6], frame, y, cell;
    uint16_t fsr;

    push_word(m, r, (uint16_t)code);
    push_word(m, r, (uint16_t)row);
    y = r->a[7];
    r->a[7] -= 8u;                              /* 0x0EA2BC exception frame */
    /* SR at the trap: supervisor + IPL mask 7 plus the flags of the last
     * move.w (the pushed row: Z when zero). */
    fsr = (uint16_t)((r->sr & 0xF000u) | 0x0700u);
    if ((row & 0xFFFFu) == 0u) fsr |= 4u;
    else if (row & 0x8000u) fsr |= 8u;
    wr16(m, r->a[7] + 0u, fsr);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = 0x00000038u;                      /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x0000EA2DAu);              /* 0x0EA2D4 jsr 0x0EE180 */
    Bb_0EE180(m, r);
    cell = rd32(m, frame - 8u);                 /* 0x0EA2DC the cell 0x0EE180 left at A6-8 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = y;
    r->d[0] = cell;
    return cell;
}

/* ROM 0x01C98A: row = table[A0 + 0x64D4 + (int16)D0.w * 2] for the 0x201 and
 * 0x202 cells (0x3030 03B0 0000:64D4, base A0, index D0.w*2); fill 0xE0
 * words of the first with 0xBBBB, OR 0x1FF into the second, clear A5+0x344. */
static int h_01C98A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0, a1;
    uint16_t d1, row;
    uint32_t d0w;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x8000u);   /* 0x01C98A move.w -$8000(a5),d0 */
    d0w = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu);
    row = rd16(m, r->a[0] + 0x64D4u + d0w * 2u);                  /* 0x01C98E move.w $64d4(a0,d0.w*2),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | row;
    a0 = text_cell(m, r, 0x0201u, row, 0x0001C99Eu); /* 0x01C996 */
    r->a[7] += 4u;                              /* 0x01C9A0 adda.w #$4,a7 */
    r->a[0] = a0;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x8000u);   /* 0x01C9A6 */
    d0w = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu);
    row = rd16(m, r->a[0] + 0x64D4u + d0w * 2u);                  /* 0x01C9AA */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | row;
    a1 = text_cell(m, r, 0x0202u, row, 0x0001C9BCu); /* 0x01C9B2 */
    r->a[7] += 4u;                              /* 0x01C9BC adda.w #$4,a7 */
    r->a[1] = a1;
    d1 = 0x00DFu;                               /* 0x01C9C2 move.w #$df,d1 */
    do {                                        /* 0x01C9C6 dbra d1,0x1c9c6 */
        wr16(m, a0, 0xBBBBu);                   /* 0x01C9C6 move.w #$bbbb,(a0)+ */
        a0 += 2u;
        wr16(m, a1, (uint16_t)(rd16(m, a1) | 0x01FFu)); /* 0x01C9CA ori.w #$1ff,(a1)+ */
        a1 += 2u;
        d1 = (uint16_t)(d1 - 1u);
    } while (d1 != 0xFFFFu);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[0] = a0;
    r->a[1] = a1;
    wr8(m, a5 + 0x0344u, 0u);                   /* 0x01C9D2 clr.b $344(a5) */
    r->a[7] += 4u;                              /* 0x01C9D6 rts */
    return 0;
}

/* ROM 0x01C87E: already-painted branch only (A5+0x344 set). */
static int h_01C87E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x0344u) == 0u)             /* 0x01C87E tst.b ; 0x01C882 bne */
        return -1;                              /* 0x01C886.. the row-by-row paint path */
    push_long(m, r, 0x0001C8F4u);               /* 0x01C8F0 bsr.w $1c98a */
    if (h_01C98A(m, r) < 0)
        return -1;
    wr8(m, a5 + 0x0344u, 0u);                   /* 0x01C8F4 clr.b $344(a5) */
    r->a[7] += 4u;                              /* 0x01C8F8 rts */
    return 0;
}

int Bb_0B5DEC(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                              /* 0x0B5DEC addq.l #$2,a7 */
    push_long(m, r, 0x000B5DF4u);               /* 0x0B5DEE jsr $1c87e.l */
    if (h_01C87E(m, r) < 0)
        return -1;
    /* 0x0B5DF4 rts: capture exit PC, SP unchanged */
    return 0;
}
