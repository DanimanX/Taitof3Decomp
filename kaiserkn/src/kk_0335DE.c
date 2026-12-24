/* ROM 0x0335DE: step back to distance 0xA0; on success 0x033662, else 0x030FBC */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0335DE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0335EAu: goto L_0335EA;
    default: goto L_0335DE;
    }

L_0335DE:
    r->d[0] = 0x3000A0u;                                               /* 0x0335DE move.l #$3000a0, d0 */
    push_long(m, r, 0x0335EAu);                                        /* 0x0335E4 jsr $2ac20.l */
    if ((r->pc = 0x02AC20u, Kk_02AC20(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0335EA:
    if ((r->sr & 4u) != 0u) return leave(r, 0x033662u);                /* 0x0335EA beq.w $33662 */
    return leave(r, 0x030FBCu);                                        /* 0x0335EE bra.w $30fbc */
}
