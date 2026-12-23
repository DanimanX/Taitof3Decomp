/* ROM 0x02F6A4, 0x02F6BC, 0x02F6D4, 0x02F782: CPU fighter at close range: handlers of the table at 0x02F550 (chosen by
 * 0x02F670); they wait frame by frame (0x02A8A2) for a chance to attack and end at 0x02E88C. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02F6A4(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02F6BAu: goto L_02F6BA;
    case 0x02F6BCu: goto L_02F6BC;          /* entered by a branch from another fragment */
    case 0x02F6D2u: goto L_02F6D2;
    case 0x02F6D4u: goto L_02F6D4;          /* entered by a branch from another fragment */
    case 0x02F736u: goto L_02F736;
    case 0x02F758u: goto L_02F758;
    case 0x02F766u: goto L_02F766;
    case 0x02F77Eu: goto L_02F77E;
    case 0x02F782u: goto L_02F782;          /* entered by a branch from another fragment */
    case 0x02F7B2u: goto L_02F7B2;
    case 0x02F7EAu: goto L_02F7EA;
    case 0x02F7FAu: goto L_02F7FA;
    case 0x02F82Eu: goto L_02F82E;
    case 0x02F840u: goto L_02F840;
    default: break;
    }
L_02F6A4:
    if ((int32_t)r->d[6] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02F6A4 tst.l d6 ; 0x02F6A6 bpl.w $2e88c */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02F6AA clr.w $58(a2) */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                  /* 0x02F6AE move.b #$ff, $67(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02F6BAu);                           /* 0x02F6B4 jsr $2a8a2.l */
L_02F6BA:
    goto L_02F6A4;                                                   /* 0x02F6BA bra.b $2f6a4 */
L_02F6BC:
    if ((int32_t)r->d[6] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02F6BC tst.l d6 ; 0x02F6BE bpl.w $2e88c */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02F6C2 clr.w $58(a2) */
    CALL(Kk_02A770, 0x02A770u, 0x02F6CCu);                           /* 0x02F6C6 jsr $2a770.l */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02F6D2u);                           /* 0x02F6CC jsr $2a8a2.l */
L_02F6D2:
    goto L_02F6BC;                                                   /* 0x02F6D2 bra.b $2f6bc */
L_02F6D4:
    r->d[0] = 4u;                                                    /* 0x02F6D4 moveq #$4, d0 */
    if ((uint16_t)r->d[2] <= 0x90u) goto L_02F6E0;                   /* 0x02F6D6 cmpi.w #$90, d2 ; 0x02F6DA bls.b $2f6e0 */
    r->d[0] = 5u;                                                    /* 0x02F6DC moveq #$5, d0 */
    goto L_02F6EC;                                                   /* 0x02F6DE bra.b $2f6ec */
L_02F6E0:
    if ((uint16_t)r->d[2] > 0x70u) goto L_02F738;                    /* 0x02F6E0 cmpi.w #$70, d2 ; 0x02F6E4 bhi.b $2f738 */
    r->d[0] = 6u;                                                    /* 0x02F6E6 moveq #$6, d0 */
    goto L_02F76C;                                                   /* 0x02F6E8 bra.w $2f76c */
L_02F6EC:
    if ((int16_t)r->d[3] > 0x50) goto L_02F738;                      /* 0x02F6EC cmpi.w #$50, d3 ; 0x02F6F0 bgt.b $2f738 */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) >= 0) goto L_02F738;       /* 0x02F6F2 tst.l $3c(a3) ; 0x02F6F6 bpl.b $2f738 */
L_02F6F8:
    if ((int32_t)r->d[6] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02F6F8 tst.l d6 ; 0x02F6FA bpl.w $2e88c */
    if ((uint16_t)r->d[2] <= 0x58u) goto L_02F726;                   /* 0x02F6FE cmpi.w #$58, d2 ; 0x02F702 bls.b $2f726 */
    if ((uint16_t)r->d[2] >= 0x74u) goto L_02F726;                   /* 0x02F704 cmpi.w #$74, d2 ; 0x02F708 bcc.b $2f726 */
    if ((int16_t)r->d[3] <= 0x18) goto L_02F75C;                     /* 0x02F70A cmpi.w #$18, d3 ; 0x02F70E ble.w $2f75c */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) { r->pc = 0x02F948u; return 0; } /* 0x02F712 cmpi.w #$6, $5c(a3) ; 0x02F718 beq.w $2f948 */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) { r->pc = 0x02FCE2u; return 0; } /* 0x02F71C cmpi.w #$b, $5c(a3) ; 0x02F722 beq.w $2fce2 */
L_02F726:
    CALL(Kk_02A770, 0x02A770u, 0x02F72Cu);                           /* 0x02F726 jsr $2a770.l */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02F72C clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02F736u);                           /* 0x02F730 jsr $2a8a2.l */
L_02F736:
    goto L_02F6F8;                                                   /* 0x02F736 bra.b $2f6f8 */
L_02F738:
    r->d[1] = r->d[0];                                               /* 0x02F738 move.l d0, d1 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02F73Eu);                           /* 0x02F73A jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02F73E andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02F76A;                      /* 0x02F742 beq.b $2f76a */
    r->d[0] = r->d[1];                                               /* 0x02F744 move.l d1, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02F746 swap d0 */
    r->d[0] = set_word(r->d[0], 0x22u);                              /* 0x02F748 move.w #$22, d0 */
    r->d[1] = 0x800068u;                                             /* 0x02F74C move.l #$800068, d1 */
    CALL(Kk_02AA50, 0x02AA50u, 0x02F758u);                           /* 0x02F752 jsr $2aa50.l */
L_02F758:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02F758 bra.w $2e88c */
L_02F75C:
    r->d[0] = set_word(r->d[0], 0x1Fu);                              /* 0x02F75C move.w #$1f, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02F766u);                           /* 0x02F760 jsr $2a96a.l */
L_02F766:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02F766 bra.w $2e88c */
L_02F76A:
    r->d[0] = r->d[1];                                               /* 0x02F76A move.l d1, d0 */
L_02F76C:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02F76C swap d0 */
    r->d[0] = set_word(r->d[0], 0x13u);                              /* 0x02F76E move.w #$13, d0 */
    r->d[1] = 0x300044u;                                             /* 0x02F772 move.l #$300044, d1 */
    CALL(Kk_02AA50, 0x02AA50u, 0x02F77Eu);                           /* 0x02F778 jsr $2aa50.l */
L_02F77E:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02F77E bra.w $2e88c */
L_02F782:
    if ((int32_t)r->d[6] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02F782 tst.l d6 ; 0x02F784 bpl.w $2e88c */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) { r->pc = 0x02F948u; return 0; } /* 0x02F788 cmpi.w #$6, $5c(a3) ; 0x02F78E beq.w $2f948 */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) { r->pc = 0x02FCE2u; return 0; } /* 0x02F792 cmpi.w #$b, $5c(a3) ; 0x02F798 beq.w $2fce2 */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) < 0) goto L_02F7B4;        /* 0x02F79C tst.l $3c(a3) ; 0x02F7A0 bmi.b $2f7b4 */
    CALL(Kk_02A770, 0x02A770u, 0x02F7A8u);                           /* 0x02F7A2 jsr $2a770.l */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02F7A8 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02F7B2u);                           /* 0x02F7AC jsr $2a8a2.l */
L_02F7B2:
    goto L_02F782;                                                   /* 0x02F7B2 bra.b $2f782 */
L_02F7B4:
    if ((uint16_t)r->d[2] < 0x68u) goto L_02F7FE;                    /* 0x02F7B4 cmpi.w #$68, d2 ; 0x02F7B8 bcs.b $2f7fe */
L_02F7BA:
    if ((int32_t)r->d[6] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02F7BA tst.l d6 ; 0x02F7BC bpl.w $2e88c */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) { r->pc = 0x02F948u; return 0; } /* 0x02F7C0 cmpi.w #$6, $5c(a3) ; 0x02F7C6 beq.w $2f948 */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) { r->pc = 0x02FCE2u; return 0; } /* 0x02F7CA cmpi.w #$b, $5c(a3) ; 0x02F7D0 beq.w $2fce2 */
    if ((uint16_t)r->d[2] <= 0x70u) goto L_02F7EC;                   /* 0x02F7D4 cmpi.w #$70, d2 ; 0x02F7D8 bls.b $2f7ec */
L_02F7DA:
    CALL(Kk_02A770, 0x02A770u, 0x02F7E0u);                           /* 0x02F7DA jsr $2a770.l */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02F7E0 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02F7EAu);                           /* 0x02F7E4 jsr $2a8a2.l */
L_02F7EA:
    goto L_02F7BA;                                                   /* 0x02F7EA bra.b $2f7ba */
L_02F7EC:
    if ((int16_t)r->d[3] > 0x54) goto L_02F7DA;                      /* 0x02F7EC cmpi.w #$54, d3 ; 0x02F7F0 bgt.b $2f7da */
    r->d[0] = 9u;                                                    /* 0x02F7F2 moveq #$9, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02F7FAu);                           /* 0x02F7F4 jsr $2a96a.l */
L_02F7FA:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02F7FA bra.w $2e88c */
L_02F7FE:
    if ((int32_t)r->d[6] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02F7FE tst.l d6 ; 0x02F800 bpl.w $2e88c */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) { r->pc = 0x02F948u; return 0; } /* 0x02F804 cmpi.w #$6, $5c(a3) ; 0x02F80A beq.w $2f948 */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) { r->pc = 0x02FCE2u; return 0; } /* 0x02F80E cmpi.w #$b, $5c(a3) ; 0x02F814 beq.w $2fce2 */
    if ((uint16_t)r->d[2] <= 0x4Cu) goto L_02F830;                   /* 0x02F818 cmpi.w #$4c, d2 ; 0x02F81C bls.b $2f830 */
L_02F81E:
    CALL(Kk_02A770, 0x02A770u, 0x02F824u);                           /* 0x02F81E jsr $2a770.l */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02F824 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02F82Eu);                           /* 0x02F828 jsr $2a8a2.l */
L_02F82E:
    goto L_02F7FE;                                                   /* 0x02F82E bra.b $2f7fe */
L_02F830:
    if ((int16_t)r->d[3] > 0x58) goto L_02F81E;                      /* 0x02F830 cmpi.w #$58, d3 ; 0x02F834 bgt.b $2f81e */
    r->d[0] = set_word(r->d[0], 0xEu);                               /* 0x02F836 move.w #$e, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02F840u);                           /* 0x02F83A jsr $2a96a.l */
L_02F840:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02F840 bra.w $2e88c */
}
