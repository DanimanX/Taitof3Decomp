/* ROM 0x0EE20A: continuation of the line-RAM rebuild loop 0x0EE1D4-0x0EE222
 * after the first Line-A 0xA039: drop the two words pushed for that call,
 * fill the section's column again (count 0xDF, start line 1, value D2,
 * section D1) through Line-A 0xA039 (0x0EE11C), drop those two words too and
 * then repeat the loop (dbra D0) or return to the caller. Captured path:
 * D0.w = 0, so the dbra underflows to 0xFFFF and the routine returns.
 * Fixed: Line-A frame SR is the supervisor value (0x2000) and the stacked PC
 * is 0x0EE21C (dispatcher skips opcode + extension word). */
#include "bb_auto.h"

/* ROM 0x0EA2BC: Line-A dispatcher frame for one service (see bb_0004BA.c):
 * format-0 frame (SR, PC, $0028), link.w a6,#0, movem.l d0/a0,-(a7), then
 * jsr through the handler table; the dispatcher reloads D0/A0 and rtes, so
 * the pushed arguments stay on the stack at A6+0xC.. */
static int la_a039(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_a6 = r->a[6], frame;

    r->a[7] -= 8u;                             /* 0x0EA2BC exception frame */
    /* The CPU pushes its supervisor SR (S set, no CCR bit left by the
     * preceding addq.l #8,a7) and the stacked PC points at the 0xA039
     * opcode; the dispatcher skips opcode + extension word before the
     * handler is entered (0x0EA2C8 addq.l #2,a0 ; 0x0EA2CC move.l a0,$6(a6)). */
    wr16(m, r->a[7] + 0u, (uint16_t)(r->sr | 0x2000u));
    wr32(m, r->a[7] + 2u, ret_pc + 2u);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                    /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000EA2DAu);              /* 0x0EA2D4 jsr ([$ea2e4,pc,d0.w*4]) */
    if (Bb_0EE11C(m, r) < 0)                   /* 0x0EA2D6 -> 0x0EE11C (0xA039) */
        return -1;
    r->d[0] = rd32(m, frame - 8u);             /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = frame + 12u;
    return 0;
}

int Bb_0EE20A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0;

    r->a[7] += 8u;                             /* 0x0EE20A addq.l #8,a7 */
    /* addq.l #8,a7 sets the CCR on the new SP (0x41E7F0: N=Z=V=C=0), so the
     * trap frame's SR is the supervisor word with a cleared CCR. */
    r->sr = r->sr & 0xFFF0u;
    push_word(m, r, (uint16_t)r->d[1]);        /* 0x0EE20C move.w d1,-(a7) */
    push_word(m, r, (uint16_t)r->d[2]);        /* 0x0EE20E move.w d2,-(a7) */
    push_word(m, r, 1u);                       /* 0x0EE210 move.w #$1,-(a7) */
    push_word(m, r, 0x00DFu);                  /* 0x0EE214 move.w #$df,-(a7) */
    if (la_a039(m, r, 0x000EE21Au) < 0)        /* 0x0EE218 dc.w $a039 -> PC 0x0EE21C */
        return -1;
    r->a[7] += 8u;                             /* 0x0EE21C addq.l #8,a7 */
    d0 = (uint16_t)((uint16_t)r->d[0] - 1u);   /* 0x0EE21E dbra d0,$ee1e0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 != 0xFFFFu) {
        /* back into the loop body at 0x0EE1E0 (inside 0x0EE1D4, which is not
         * translated): no capture reaches this path. */
        return -1;
    }
    r->a[7] += 4u;                             /* 0x0EE222 rts */
    return 0;
}
