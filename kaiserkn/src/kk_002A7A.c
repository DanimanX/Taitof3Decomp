/* ROM 0x002A7A: post-enqueue continuation after 0x002D8A; record palette slot pointer/seq at A2+0x12/+0x16 and advance state to 0x002A9A, or tick delay at A2+6.
 * ROM 0x002A98: Ghidra's separate entry for the rts ending the A2+0x12/+0x16 record path inside this routine (covered by this translation).
 */
#include "kk_auto.h"

int Kk_002A7A(const f3mem_t *m, f3regs_t *r)
{
    /* Entry follows jsr $2d8a.w at 0x002A76: D1.w == 0 reflects Z=1 from 0x002D8A. */
    if ((r->d[1] & 0xFFFFu) == 0u) {                               /* 0x002A7A beq.b $2a8a */
        wr32(m, r->a[2] + 0x12u, r->a[0]);                         /* 0x002A8A move.l a0,$12(a2) */
        wr16(m, r->a[2] + 0x16u, rd16(m, r->a[0]));                /* 0x002A8E move.w (a0),$16(a2) */
        wr32(m, r->a[2], 0x00002A9Au);                             /* 0x002A92 move.l #$2a9a,(a2) */
        r->a[7] += 4u;                                             /* 0x002A98 rts */
        return 0;
    }

    /* 0x002A7C (not run in this copy, not counted here: validated in another file) */
    if ((int16_t)rd16(m, r->a[2] + 6u) > 0) {
        wr16(m, r->a[2] + 6u, (uint16_t)(rd16(m, r->a[2] + 6u) - 0x0010u));
    }
    r->a[7] += 4u;
    return 0;
}
