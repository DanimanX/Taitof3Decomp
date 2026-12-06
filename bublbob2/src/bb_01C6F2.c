/* ROM 0x01C6F2: blank a 0xE0-word text row: Line-A 0xA038 (0x0EA2BC ->
 * Bb_0EE180) returns the text RAM address of (column from the 0x64D4 table
 * indexed by A5-0x8000, row 0x602); every word there is cleared. d0-d1/a0 are
 * saved and restored.
 * Fixed (Codewhale, stack check): added the missing movem.l prologue save below SP (and the matching rts/stack accounting); Line-A frame: SR word and the PC the handler rewrites (0x0EA2CC) now match the ROM.
 * Fixed (r6 stack check): the $A038 frame's SR word is now the caller's live
 * mask (r->sr & 0xFF00) with the Z/N the 0x01C70A move.w d0,-(a7) leaves,
 * instead of a hard-coded 0x2004 (callers running with IPL 7 need 0x2704).
 */

#include "bb_auto.h"

/* 0x0EA2BC Line-A dispatcher for 0xA038: the column is at A6+0xC, the row at
 * A6+0xE; the text RAM address comes back in D0 (and in the A6-8 slot). */
static int trap_a038(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t args_sp,
                     uint16_t sr)
{
    uint32_t sv_a6 = r->a[6], frame;

    r->a[7] -= 8u;                             /* 68020 format-0 exception frame */
    wr16(m, r->a[7] + 0u, sr);               /* SR at the trap */
    wr32(m, r->a[7] + 2u, ret_pc + 2u);      /* 0x0EA2CC rewrites the PC */
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                    /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = 0x00000038u;                     /* 0x0EA2C8-0x0EA2D0 */
    push_long(m, r, 0x000EA2DAu);              /* 0x0EA2D4 jsr */
    if (Bb_0EE180(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);             /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = args_sp;
    return 0;
}

static int s_01C6F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] + 0xCu, a5 = 0x408000u;
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0];
    uint32_t d0 = r->d[0], d1 = r->d[1], a0, args_sp;
    uint32_t d0w;
    uint16_t sr;

    /* 0x01C6F2 movem.l d0-d1/a0,-(a7) */
    r->a[7] = sp - 12u;
    /* 0x01C6F6 move.w #$df,d1 */
    d1 = (d1 & 0xFFFF0000u) | 0x00DFu;
    r->d[1] = d1;
    /* 0x01C6FA move.w -$8000(a5),d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a5 - 0x8000u);
    d0w = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    /* 0x01C6FE move.w $64d4(d0.w*2),d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, 0x64D4u + d0w * 2u);
    /* 0x01C706 move.w #$602,-(a7) ; 0x01C70A move.w d0,-(a7) */
    push_word(m, r, 0x0602u);
    push_word(m, r, (uint16_t)d0);
    args_sp = r->a[7];
    /* the SR the trap stacks: the live interrupt mask plus the CCR left by the
     * 0x01C70A `move.w d0,-(a7)` (N/Z of the pushed word, V/C cleared). */
    {
        uint16_t w = (uint16_t)d0;
        sr = (uint16_t)((r->sr & 0xFF00u) | (w == 0u ? 0x04u : 0u) |
                        ((w & 0x8000u) ? 0x08u : 0u));
    }
    /* 0x01C70C dc.w $a038 -> 0x0EA2BC Line-A handler */
    if (trap_a038(m, r, 0x0001C70Eu, args_sp, sr) < 0)
        return -1;
    r->a[7] = args_sp + 4u;                    /* 0x01C710 adda.w #$4,a7 */
    a0 = r->d[0];                              /* 0x01C714 movea.l d0,a0 */
    for (;;) {
        /* 0x01C716 move.w #$0,(a0)+ */
        wr16(m, a0, 0u);
        a0 += 2u;
        /* 0x01C71A dbra d1,0x1C716 */
        d1 = ((d1 - 1u) & 0xFFFFu) | (d1 & 0xFFFF0000u);
        if ((d1 & 0xFFFFu) == 0xFFFFu)
            break;
    }
    /* 0x01C71E movem.l (a7)+,d0-d1/a0 ; 0x01C722 rts */
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    r->a[7] = sp + 4u;
    return 0;
}

/* prologue/epilogue restore: the ROM saves d0-d1/a0 at entry (movem.l d0-d1/a0,-(a7))
 * and pops it before the rts; the body is s_01C6F2 (unchanged translation). */
int Bb_01C6F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    int rc;

    r->a[7] = sp0 - 0xCu;                    /* movem.l d0-d1/a0,-(a7) */
    wr32(m, r->a[7] + 0x00u, r->d[0]);
    wr32(m, r->a[7] + 0x04u, r->d[1]);
    wr32(m, r->a[7] + 0x08u, r->a[0]);
    rc = s_01C6F2(m, r);
    r->a[7] = sp0 + 4u;                     /* movem.l (a7)+ ; rts */
    return rc;
}
