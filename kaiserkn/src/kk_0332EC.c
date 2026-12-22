/* ROM 0x0332EC: continuation after 0x02AC2E call inside 0x0332BC; if Z is set (SR bit 2) branch to 0x030FF6, else load D0.w = (A0) and tail-call Kk_02A96A (which yields at 0x000A86). */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0332EC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0332F8u: goto L_0332F8;
    default: goto L_0332EC;
    }

L_0332EC:
    if ((r->sr & 4u) != 0u) return leave(r, 0x030FF6u);                /* 0x0332EC beq.w $30ff6 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x0332F0 move.w (a0), d0 */
    push_long(m, r, 0x0332F8u);                                        /* 0x0332F2 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0332F8:
    return leave(r, 0x030FBCu);                                        /* 0x0332F8 bra.w $30fbc */
}
