/* ROM 0x031D36: set AI animation table 0x031F4C and call Kk_031FAC (yields 1 frame at 0x000A86) */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_031D36(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x031D42u: goto L_031D42;
    default: goto L_031D36;
    }

L_031D36:
    r->a[0] = 0x031F4Cu;                                               /* 0x031D36 lea.l $31f4c.l, a0 */
    push_long(m, r, 0x031D42u);                                        /* 0x031D3C jsr $31fac.l */
    r->pc = 0x031FACu;
    if (Kk_031FAC(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_031D42:
    if ((uint8_t)r->d[0] == 0u) return leave(r, 0x030FFCu);            /* 0x031D42 tst.b d0; 0x031D44 beq.w $30ffc */
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x031D48 clr.w $138(a2) */
    return leave(r, 0x030FBCu);                                        /* 0x031D4C bra.w $30fbc */
}
