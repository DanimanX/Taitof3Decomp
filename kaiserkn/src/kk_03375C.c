/* ROM 0x03375C: AI handlers 0x03375C-0x033775 (bra 032E6E), ending in 0x030FBC */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03375C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03376Eu: goto L_03376E;
    default: goto L_03375C;
    }

L_03375C:
    r->a[1] = rd32(m, r->a[2] + 0x2Cu);                                /* 0x03375C movea.l $2c(a2), a1 */
    if ((int8_t)rd8(m, r->a[1] + 1u) < 0) return leave(r, 0x030FBCu);  /* 0x033760 tst.b $1(a1); 0x033764 bmi.w $30fbc */
    push_long(m, r, 0x03376Eu);                                        /* 0x033768 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03376E:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x03376E clr.w $138(a2) */
    return leave(r, 0x030FBCu);                                        /* 0x033772 bra.w $30fbc */
}
