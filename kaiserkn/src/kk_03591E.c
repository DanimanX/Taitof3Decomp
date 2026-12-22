/* ROM 0x03591E: set action D0.w = 0x41 and call Kk_02A96A (writes A2+0x58, sets D1=7, yields 1 frame via 0x02A8A2 -> 0x000A86); trailing bra.w 0x0337C8 is after the yield. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03591E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x035928u: goto L_035928;
    default: goto L_03591E;
    }

L_03591E:
    r->d[0] = set_word(r->d[0], 0x41u);                                /* 0x03591E move.w #$41, d0 */
    push_long(m, r, 0x035928u);                                        /* 0x035922 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_035928:
    return leave(r, 0x0337C8u);                                        /* 0x035928 bra.w $337c8 */
}
