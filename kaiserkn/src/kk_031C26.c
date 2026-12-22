/* ROM 0x031C26: AI handlers 0x031C26-0x031C63 (targets of the weight table 0x03137A), ending in 0x030FBC, 0x030FFC */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_031C26(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x031C40u: goto L_031C40;   /* other entry of this span */
    case 0x031C32u: goto L_031C32;
    case 0x031C4Cu: goto L_031C4C;
    case 0x031C5Cu: goto L_031C5C;
    default: goto L_031C26;
    }

L_031C26:
    r->a[0] = 0x031ECEu;                                               /* 0x031C26 lea.l $31ece.l, a0 */
    push_long(m, r, 0x031C32u);                                        /* 0x031C2C jsr $31fac.l */
    return leave(r, 0x031FACu);
L_031C32:
    if ((uint8_t)r->d[0] == 0u) return leave(r, 0x030FFCu);            /* 0x031C32 tst.b d0; 0x031C34 beq.w $30ffc */
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x031C38 clr.w $138(a2) */
    return leave(r, 0x030FBCu);                                        /* 0x031C3C bra.w $30fbc */
L_031C40:
    r->a[0] = 0x031ED4u;                                               /* 0x031C40 lea.l $31ed4.l, a0 */
    push_long(m, r, 0x031C4Cu);                                        /* 0x031C46 jsr $31fac.l */
    return leave(r, 0x031FACu);
L_031C4C:
    if ((uint8_t)r->d[0] == 0u) return leave(r, 0x030FFCu);            /* 0x031C4C tst.b d0; 0x031C4E beq.w $30ffc */
    r->d[0] = set_word(r->d[0], 0xCu);                                 /* 0x031C52 move.w #$c, d0 */
    push_long(m, r, 0x031C5Cu);                                        /* 0x031C56 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_031C5C:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x031C5C clr.w $138(a2) */
    return leave(r, 0x030FBCu);                                        /* 0x031C60 bra.w $30fbc */
}
