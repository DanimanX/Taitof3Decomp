/* ROM 0x031D50: AI handlers 0x031D50-0x031D81 (targets of the weight table 0x03148E), ending in 0x030FBC, 0x030FFC */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_031D50(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x031D74u: goto L_031D74;
    default: goto L_031D50;
    }

L_031D50:
    if ((uint16_t)r->d[2] <= 0x70u) {                                  /* 0x031D50 cmpi.w #$70, d2; 0x031D54 bhi.b $31d58 */
        goto L_031D62;                                                 /* 0x031D56 bra.b $31d62 */
    }
    r->a[1] = 0x031DF0u;                                               /* 0x031D58 lea.l $31df0.l, a1 */
    goto L_031D68;                                                     /* 0x031D5E bra.w $31d68 */
L_031D62:
    r->a[1] = 0x031DECu;                                               /* 0x031D62 lea.l $31dec.l, a1 */
L_031D68:
    r->a[0] = 0x031EFEu;                                               /* 0x031D68 lea.l $31efe.l, a0 */
    push_long(m, r, 0x031D74u);                                        /* 0x031D6E jsr $31ff4.l */
    return leave(r, 0x031FF4u);
L_031D74:
    if ((uint8_t)r->d[0] == 0u) return leave(r, 0x030FFCu);            /* 0x031D74 tst.b d0; 0x031D76 beq.w $30ffc */
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x031D7A clr.w $138(a2) */
    return leave(r, 0x030FBCu);                                        /* 0x031D7E bra.w $30fbc */
}
