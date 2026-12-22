/* ROM 0x031C64: set AI animation table 0x031E38 and call Kk_031FAC (yields 1 frame at 0x000A86). */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_031C64(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x031C70u: goto L_031C70;
    case 0x031CA6u: goto L_031CA6;
    case 0x031CBCu: goto L_031CBC;
    case 0x031CCAu: goto L_031CCA;
    default: goto L_031C64;
    }

L_031C64:
    r->a[0] = 0x031E38u;                                               /* 0x031C64 lea.l $31e38.l, a0 */
    push_long(m, r, 0x031C70u);                                        /* 0x031C6A jsr $31fac.l */
    r->pc = 0x031FACu;
    if (Kk_031FAC(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_031C70:
    if ((uint8_t)r->d[0] == 0u) return leave(r, 0x030FFCu);            /* 0x031C70 tst.b d0; 0x031C72 beq.w $30ffc */
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x031C76 clr.w $138(a2) */
    if ((r->d[6] & 0x40000u) != 0u) return leave(r, 0x030FBCu);        /* 0x031C7A btst.b #$12, d6; 0x031C7E bne.w $30fbc */
    if ((uint16_t)r->d[2] > 0xA0u) return leave(r, 0x030FBCu);         /* 0x031C82 cmpi.w #$a0, d2; 0x031C86 bhi.w $30fbc */
    push_long(m, r, 0x031C90u);                                        /* 0x031C8A jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((int16_t)r->d[0] >= 0) {                                       /* 0x031C90 btst.b #$0, d0; 0x031C94 bmi.w $31c9c */
        goto L_031CC0;                                                 /* 0x031C98 bra.w $31cc0 */
    }
    r->d[0] = set_word(r->d[0], 0x1Fu);                                /* 0x031C9C move.w #$1f, d0 */
    push_long(m, r, 0x031CA6u);                                        /* 0x031CA0 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_031CA6:
    r->a[0] = 0x031EC8u;                                               /* 0x031CA6 lea.l $31ec8.l, a0 */
    if ((uint16_t)r->d[2] > rd16(m, r->a[0] + 2u)) return leave(r, 0x030FBCu); /* 0x031CAC cmp.w $2(a0), d2; 0x031CB0 bhi.w $30fbc */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x031CB4 move.w (a0), d0 */
    push_long(m, r, 0x031CBCu);                                        /* 0x031CB6 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_031CBC:
    return leave(r, 0x030FBCu);                                        /* 0x031CBC bra.w $30fbc */
L_031CC0:
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x031CC0 move.w #$33, d0 */
    push_long(m, r, 0x031CCAu);                                        /* 0x031CC4 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_031CCA:
    return leave(r, 0x030FBCu);                                        /* 0x031CCA bra.w $30fbc */
}
