/* ROM 0x03018A: swap D0, set action D0.w=9, and call Kk_02A902 (yields at 0x000A86). */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03018A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x030196u: goto L_030196;
    default: goto L_03018A;
    }

L_03018A:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03018A swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x03018C move.w #$9, d0 */
    push_long(m, r, 0x030196u);                                        /* 0x030190 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030196:
    return leave(r, 0x02FDDEu);                                        /* 0x030196 bra.w $2fdde */
}
