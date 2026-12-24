/* ROM 0x0515EE: sound/voice test menu task: moves the cursor over the records of 0x10 bytes at A5+0x61A6 with the player 1 stick, prints them and starts the chosen entry */
#include "kk_auto.h"

int Kk_0515EE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x05171Au: goto L_05171A;
    case 0x0516D4u: goto L_0516D4;
    case 0x051696u: goto L_051696;
    case 0x051650u: goto L_051650;
    case 0x051640u: goto L_051640;
    case 0x051634u: goto L_051634;
    case 0x000515EEu: goto L_0515EE;
    case 0x0005161Cu: goto L_05161C;
    case 0x000516E8u: goto L_0516E8;
    case 0x000516B4u: goto L_0516B4;
    case 0x0005166Eu: goto L_05166E;
    case 0x000516C4u: goto L_0516C4;
    case 0x00051744u: goto L_051744;
    case 0x00051752u: goto L_051752;
    case 0x0005177Au: goto L_05177A;
    case 0x000515F4u: goto L_0515F4;
    case 0x00051624u: goto L_051624;
    case 0x0005165Cu: goto L_05165C;
    case 0x00051728u: goto L_051728;
    default: goto L_0515EE;
    }

L_0515EE:
    goto L_05177A;                                                     /* 0x0515EE jmp $5177a.l */
L_0515F4:
    if (rd16(m, a5 + 0x62FEu) != 0u) goto L_051624;                    /* 0x0515F4..0x0515F8 tst.w $62fe(a5) ; bne.w $51624 */
    if ((int8_t)rd8(m, a5 + 0x6300u) < 0) goto L_051662;               /* 0x0515FC..0x051600 tst.b $6300(a5) ; bmi.w $51662 */
    if (rd8(m, a5 + 0x6300u) == 0u) goto L_051728;                     /* 0x051604 beq.w $51728 */
    goto L_051752;                                                     /* 0x051608 jmp $51752.l */
L_05160E:
    goto L_05166E;                                                     /* 0x05160E jmp $5166e.l */
L_051614:
    push_word(m, r, 0x0001u);                                          /* 0x051614 move.w #$1, -(a7) */
    push_long(m, r, 0x0005161Cu);                                      /* 0x051618 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05161C:
    r->a[7] += 2u;                                                     /* 0x05161C addq.l #$2, a7 */
    goto L_0515EE;                                                     /* 0x05161E jmp $515ee.l */
L_051624:
    r->a[1] = rd32(m, a5 + 0x6302u);                                   /* 0x051624 movea.l $6302(a5), a1 */
    wr16(m, a5 + 0x6314u, 0x0001u);                                    /* 0x051628 move.w #$1, $6314(a5) */
    push_long(m, r, 0x00051634u);                                      /* 0x05162E jsr $5187a.l */
    if (Kk_05187A(m, r) < 0) return -1;
L_051634:
    wr8(m, a5 + 0x6312u, 0x04u);                                       /* 0x051634 move.b #$4, $6312(a5) */
    push_long(m, r, 0x00051640u);                                      /* 0x05163A jsr $51854.l */
    if (Kk_051854(m, r) < 0) return -1;
L_051640:
    r->a[1] = rd32(m, a5 + 0x62FAu);                                   /* 0x051640 movea.l $62fa(a5), a1 */
    r->a[0] = 0x00051978u;                                             /* 0x051644 lea.l $51978.l, a0 */
    push_long(m, r, 0x00051650u);                                      /* 0x05164A jsr $5187a.l */
    if (Kk_05187A(m, r) < 0) return -1;
L_051650:
    wr8(m, a5 + 0x6312u, 0x12u);                                       /* 0x051650 move.b #$12, $6312(a5) */
    push_long(m, r, 0x0005165Cu);                                      /* 0x051656 jsr $51854.l */
    if (Kk_051854(m, r) < 0) return -1;
L_05165C:
    goto L_05160E;                                                     /* 0x05165C jmp $5160e.l */
L_051662:
    wr8(m, a5 + 0x630Au, 0x00u);                                       /* 0x051662 move.b #$0, $630a(a5) */
    goto L_05160E;                                                     /* 0x051668 jmp $5160e.l */
L_05166E:
    r->a[0] = a5 + 0x138Au;                                            /* 0x05166E lea.l $138a(a5), a0 */
    if ((rd8(m, r->a[0] + 0x1u) & 0x10u) != 0u) goto L_051614;         /* 0x051672..0x051678 btst.b #$4, $1(a0) ; bne.b $51614 */
    if ((rd8(m, r->a[0]) & 0x10u) == 0u) goto L_051614;                /* 0x05167A..0x05167E btst.b #$4, (a0) ; beq.b $51614 */
    goto L_051686;                                                     /* 0x051680 jmp $51686.l */
L_051686:
    r->a[1] = rd32(m, a5 + 0x62FAu);                                   /* 0x051686 movea.l $62fa(a5), a1 */
    wr8(m, a5 + 0x6312u, 0x0Eu);                                       /* 0x05168A move.b #$e, $6312(a5) */
    push_long(m, r, 0x00051696u);                                      /* 0x051690 jsr $51854.l */
    if (Kk_051854(m, r) < 0) return -1;
L_051696:
    r->a[0] = rd32(m, a5 + 0x62FAu);                                   /* 0x051696 movea.l $62fa(a5), a0 */
    if (rd32(m, r->a[0] + 0x8u) == 0u) goto L_0516AE;                  /* 0x05169A..0x05169E tst.l $8(a0) ; beq.w $516ae */
    goto L_0516B4;                                                     /* 0x0516A2 jmp $516b4.l */
L_0516A8:
    r->a[0] = rd32(m, r->a[0] + 0x8u);                                 /* 0x0516A8 movea.l $8(a0), a0 */
    r->pc = r->a[0];                                                   /* 0x0516AC jmp (a0) */
    if (r->pc == 0x00051B30u) wr8(m, a5 + 0x13CBu, 0xFFu);             /* 0x051B30 jmp $5600.l ; 0x005600 st.b $13cb(a5) */
    if (r->pc == 0x00051B30u || r->pc == 0x00051970u) { r->pc = rd32(m, r->a[7]); r->a[7] += 4u; } /* 0x005604, 0x051970 rts; any other entry: the dispatcher goes on at r->pc */
    return 0;
L_0516AE:
    goto L_051614;                                                     /* 0x0516AE jmp $51614.l */
L_0516B4:
    r->d[0] = set_word(r->d[0], 0x0001u);                              /* 0x0516B4 move.w #$1, d0 */
L_0516B8:
    r->a[1] = 0x004161A6u;                                             /* 0x0516B8 lea.l $4161a6.l, a1 */
L_0516BE:
    goto L_0516FC;                                                     /* 0x0516BE jmp $516fc.l */
L_0516C4:
    if (r->a[1] == r->a[0]) goto L_0516D4;                             /* 0x0516C4..0x0516C6 cmpa.l a0, a1 ; beq.w $516d4 */
    wr16(m, a5 + 0x6314u, (uint16_t)r->d[0]);                          /* 0x0516CA move.w d0, $6314(a5) */
    push_long(m, r, 0x000516D4u);                                      /* 0x0516CE jsr $51854.l */
    if (Kk_051854(m, r) < 0) return -1;
L_0516D4:
    r->a[1] += 0x10u;                                                  /* 0x0516D4 adda.w #$10, a1 */
    if ((int32_t)rd32(m, r->a[1]) >= 0) goto L_0516BE;                 /* 0x0516D8..0x0516DA tst.l (a1) ; bpl.b $516be */
    r->d[1] = set_word(r->d[1], 0x0002u);                              /* 0x0516DC move.w #$2, d1 */
L_0516E0:
    push_word(m, r, 0x0001u);                                          /* 0x0516E0 move.w #$1, -(a7) */
    push_long(m, r, 0x000516E8u);                                      /* 0x0516E4 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0516E8:
    r->a[7] += 2u;                                                     /* 0x0516E8 addq.l #$2, a7 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));             /* 0x0516EA dbra d1, $516e0 */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_0516E0;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x0516EE addq.w #$1, d0 */
    if ((int16_t)r->d[0] > 25) goto L_0516A8;                          /* 0x0516F0..0x0516F4 cmpi.w #$19, d0 ; bgt.b $516a8 */
    goto L_0516B8;                                                     /* 0x0516F6 jmp $516b8.l */
L_0516FC:
    r->a[2] = a5 + 0x138Au;                                            /* 0x0516FC lea.l $138a(a5), a2 */
    if ((rd8(m, r->a[2] + 0x1u) & 0x20u) != 0u) goto L_0516C4;         /* 0x051700..0x051706 btst.b #$5, $1(a2) ; bne.b $516c4 */
    r->a[2] = 0x004161A6u;                                             /* 0x051708 lea.l $4161a6.l, a2 */
L_05170E:
    wr16(m, a5 + 0x6314u, 0x0019u);                                    /* 0x05170E move.w #$19, $6314(a5) */
    push_long(m, r, 0x0005171Au);                                      /* 0x051714 jsr $51854.l */
    if (Kk_051854(m, r) < 0) return -1;
L_05171A:
    r->a[2] += 0x10u;                                                  /* 0x05171A adda.w #$10, a2 */
    if ((int32_t)rd32(m, r->a[2]) < 0) goto L_0516A8;                  /* 0x05171E..0x051720 tst.l (a2) ; bmi.b $516a8 */
    goto L_05170E;                                                     /* 0x051722 jmp $5170e.l */
L_051728:
    wr32(m, a5 + 0x6302u, rd32(m, a5 + 0x62FAu));                      /* 0x051728 move.l $62fa(a5), $6302(a5) */
    r->a[1] = rd32(m, a5 + 0x62FAu);                                   /* 0x05172E movea.l $62fa(a5), a1 */
    if (rd16(m, r->a[1]) != 0u) goto L_051744;                         /* 0x051732..0x051734 tst.w (a1) ; bne.w $51744 */
    wr32(m, a5 + 0x62FAu, rd32(m, a5 + 0x62F6u));                      /* 0x051738 move.l $62f6(a5), $62fa(a5) */
    goto L_051624;                                                     /* 0x05173E jmp $51624.l */
L_051744:
    wr32(m, a5 + 0x62FAu, rd32(m, a5 + 0x62FAu) - 0x00000010u);        /* 0x051744 subi.l #$10, $62fa(a5) */
    goto L_051624;                                                     /* 0x05174C jmp $51624.l */
L_051752:
    wr32(m, a5 + 0x6302u, rd32(m, a5 + 0x62FAu));                      /* 0x051752 move.l $62fa(a5), $6302(a5) */
    wr32(m, a5 + 0x62FAu, rd32(m, a5 + 0x62FAu) + 0x00000010u);        /* 0x051758 addi.l #$10, $62fa(a5) */
    r->a[1] = rd32(m, a5 + 0x62FAu);                                   /* 0x051760 movea.l $62fa(a5), a1 */
    if ((int16_t)rd16(m, r->a[1]) >= 0) goto L_051774;                 /* 0x051764..0x051766 tst.w (a1) ; bpl.w $51774 */
    r->a[1] = 0x004161A6u;                                             /* 0x05176A lea.l $4161a6.l, a1 */
    wr32(m, a5 + 0x62FAu, r->a[1]);                                    /* 0x051770 move.l a1, $62fa(a5) */
L_051774:
    goto L_051624;                                                     /* 0x051774 jmp $51624.l */
L_05177A:
    wr8(m, a5 + 0x6300u, 0xFFu);                                       /* 0x05177A move.b #$ff, $6300(a5) */
    r->a[0] = a5 + 0x138Au;                                            /* 0x051780 lea.l $138a(a5), a0 */
    if ((rd8(m, r->a[0] + 0x1u) & 0x1u) == 0u) goto L_0517A4;          /* 0x051784..0x05178A btst.b #$0, $1(a0) ; beq.w $517a4 */
    if ((rd8(m, r->a[0] + 0x1u) & 0x2u) == 0u) goto L_0517BE;          /* 0x05178E..0x051794 btst.b #$1, $1(a0) ; beq.w $517be */
    wr16(m, a5 + 0x62FEu, 0x0000u);                                    /* 0x051798 move.w #$0, $62fe(a5) */
L_05179E:
    goto L_0515F4;                                                     /* 0x05179E jmp $515f4.l */
L_0517A4:
    wr8(m, a5 + 0x6300u, 0x00u);                                       /* 0x0517A4 move.b #$0, $6300(a5) */
    if ((rd8(m, r->a[0]) & 0x1u) == 0u) goto L_0517D8;                 /* 0x0517AA..0x0517AE btst.b #$8, (a0) ; beq.w $517d8 */
    wr16(m, a5 + 0x62FEu, 0x0000u);                                    /* 0x0517B2 move.w #$0, $62fe(a5) */
    goto L_05179E;                                                     /* 0x0517B8 jmp $5179e.l */
L_0517BE:
    wr8(m, a5 + 0x6300u, 0x01u);                                       /* 0x0517BE move.b #$1, $6300(a5) */
    if ((rd8(m, r->a[0]) & 0x2u) == 0u) goto L_0517D8;                 /* 0x0517C4..0x0517C8 btst.b #$9, (a0) ; beq.w $517d8 */
    wr16(m, a5 + 0x62FEu, 0x0000u);                                    /* 0x0517CC move.w #$0, $62fe(a5) */
    goto L_05179E;                                                     /* 0x0517D2 jmp $5179e.l */
L_0517D8:
    if (rd8(m, 0x0041630Au) == 0u) goto L_0517E8;                      /* 0x0517D8..0x0517DE tst.b $41630a.l ; beq.w $517e8 */
    goto L_051800;                                                     /* 0x0517E2 jmp $51800.l */
L_0517E8:
    wr16(m, a5 + 0x62FEu, (uint16_t)(rd16(m, a5 + 0x62FEu) + 0x0001u)); /* 0x0517E8 addq.w #$1, $62fe(a5) */
    if (rd16(m, a5 + 0x62FEu) != 0x001Eu) goto L_05179E;               /* 0x0517EC..0x0517F2 cmpi.w #$1e, $62fe(a5) ; bne.b $5179e */
    wr8(m, a5 + 0x630Au, 0xFFu);                                       /* 0x0517F4 move.b #$ff, $630a(a5) */
    goto L_051812;                                                     /* 0x0517FA jmp $51812.l */
L_051800:
    wr16(m, a5 + 0x62FEu, (uint16_t)(rd16(m, a5 + 0x62FEu) + 0x0001u)); /* 0x051800 addq.w #$1, $62fe(a5) */
    if (rd16(m, a5 + 0x62FEu) != 0x0006u) goto L_05179E;               /* 0x051804..0x05180A cmpi.w #$6, $62fe(a5) ; bne.b $5179e */
    goto L_051812;                                                     /* 0x05180C jmp $51812.l */
L_051812:
    wr16(m, a5 + 0x62FEu, 0x0000u);                                    /* 0x051812 move.w #$0, $62fe(a5) */
    goto L_05179E;                                                     /* 0x051818 jmp $5179e.l */
}
