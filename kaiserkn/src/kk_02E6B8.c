/* ROM 0x02E6B8: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02E6B8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002E6FEu: goto L_02E6FE;   /* other entry of this span */
    case 0x0002E736u: goto L_02E736;   /* other entry of this span */
    case 0x0002E76Eu: goto L_02E76E;   /* other entry of this span */
    case 0x0002E6DAu: goto L_02E6DA;
    case 0x0002E6ECu: goto L_02E6EC;
    case 0x0002E6FAu: goto L_02E6FA;
    case 0x0002E718u: goto L_02E718;
    case 0x0002E732u: goto L_02E732;
    case 0x0002E750u: goto L_02E750;
    case 0x0002E76Au: goto L_02E76A;
    case 0x0002E788u: goto L_02E788;
    case 0x0002E7A8u: goto L_02E7A8;
    default: goto L_02E6B8;
    }

L_02E6B8:
    push_long(m, r, 0x0002E6BEu);                                        /* 0x02E6B8 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002E83Eu);           /* 0x02E6BE beq.w $2e83e */
L_02E6C2:
    if (rd16(m, r->a[3] + 0x5Cu) == 0u) goto L_02E6DC;                 /* 0x02E6C2 tst.w $5c(a3); 0x02E6C6 beq.w $2e6dc */
    push_long(m, r, 0x0002E6D0u);                                        /* 0x02E6CA jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02E6D0 clr.w $58(a2) */
    push_long(m, r, 0x0002E6DAu);                                        /* 0x02E6D4 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02E6DA:
    goto L_02E6C2;                                                     /* 0x02E6DA bra.b $2e6c2 */
L_02E6DC:
    push_long(m, r, 0x0002E6E0u);                                        /* 0x02E6DC jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_02E6F0;                           /* 0x02E6E0 bmi.b $2e6f0 */
    r->d[0] = set_word(r->d[0], 0x3Cu);                                /* 0x02E6E2 move.w #$3c, d0 */
    push_long(m, r, 0x0002E6ECu);                                        /* 0x02E6E6 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02E6EC:
    return leave(r, 0x0002D4D8u);                                        /* 0x02E6EC bra.w $2d4d8 */
L_02E6F0:
    r->d[0] = set_word(r->d[0], 0x32u);                                /* 0x02E6F0 move.w #$32, d0 */
    push_long(m, r, 0x0002E6FAu);                                        /* 0x02E6F4 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02E6FA:
    return leave(r, 0x0002D4D8u);                                        /* 0x02E6FA bra.w $2d4d8 */
L_02E6FE:
    push_long(m, r, 0x0002E704u);                                        /* 0x02E6FE jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002E83Eu);           /* 0x02E704 beq.w $2e83e */
L_02E708:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02E708 clr.w $58(a2) */
    push_long(m, r, 0x0002E712u);                                        /* 0x02E70C jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x0002E718u);                                        /* 0x02E712 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02E718:
    if ((int16_t)rd16(m, r->a[3] + 0x62u) <= 0x18) goto L_02E708;      /* 0x02E718 cmpi.w #$18, $62(a3); 0x02E71E ble.b $2e708 */
    push_long(m, r, 0x0002E724u);                                        /* 0x02E720 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x0002D4D8u);              /* 0x02E724 bmi.w $2d4d8 */
    r->d[0] = set_word(r->d[0], 0x32u);                                /* 0x02E728 move.w #$32, d0 */
    push_long(m, r, 0x0002E732u);                                        /* 0x02E72C jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02E732:
    return leave(r, 0x0002D4D8u);                                        /* 0x02E732 bra.w $2d4d8 */
L_02E736:
    push_long(m, r, 0x0002E73Cu);                                        /* 0x02E736 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002E83Eu);           /* 0x02E73C beq.w $2e83e */
L_02E740:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02E740 clr.w $58(a2) */
    push_long(m, r, 0x0002E74Au);                                        /* 0x02E744 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x0002E750u);                                        /* 0x02E74A jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02E750:
    if ((int16_t)rd16(m, r->a[3] + 0x62u) <= 0xF) goto L_02E740;       /* 0x02E750 cmpi.w #$f, $62(a3); 0x02E756 ble.b $2e740 */
    push_long(m, r, 0x0002E75Cu);                                        /* 0x02E758 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x0002D4D8u);              /* 0x02E75C bmi.w $2d4d8 */
    r->d[0] = set_word(r->d[0], 0x32u);                                /* 0x02E760 move.w #$32, d0 */
    push_long(m, r, 0x0002E76Au);                                        /* 0x02E764 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02E76A:
    return leave(r, 0x0002D4D8u);                                        /* 0x02E76A bra.w $2d4d8 */
L_02E76E:
    push_long(m, r, 0x0002E774u);                                        /* 0x02E76E jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002E83Eu);           /* 0x02E774 beq.w $2e83e */
L_02E778:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02E778 clr.w $58(a2) */
    push_long(m, r, 0x0002E782u);                                        /* 0x02E77C jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x0002E788u);                                        /* 0x02E782 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02E788:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0002D4D8u);             /* 0x02E788 tst.l d6; 0x02E78A bpl.w $2d4d8 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) < 0x16) goto L_02E778;       /* 0x02E78E cmpi.w #$16, $62(a3); 0x02E794 blt.b $2e778 */
    push_long(m, r, 0x0002E79Au);                                        /* 0x02E796 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x0002D4D8u);              /* 0x02E79A bmi.w $2d4d8 */
    r->d[0] = set_word(r->d[0], 0x32u);                                /* 0x02E79E move.w #$32, d0 */
    push_long(m, r, 0x0002E7A8u);                                        /* 0x02E7A2 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02E7A8:
    return leave(r, 0x0002D4D8u);                                        /* 0x02E7A8 bra.w $2d4d8 */
}
