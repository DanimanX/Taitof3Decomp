/* ROM 0x023D8C: tail of the companion task 0x023A9E. 0x023D8C: next state by distance; 0x023D98: the companion is thrown (level
 * +0x58 selects speed and animation), flies until +0x54 is set, and returns to the fighter. */
#include "kk_auto.h"

/* ROM 0x024688: advance the animation record list A4 of object A2, integrate its position, draw it and yield one frame
 * (returns with r->pc = 0x000A86; the task resumes at 0x024748). */
static int sKk_024688(const f3mem_t *m, f3regs_t *r)
{
L_024688:
    wr16(m, r->a[2] + 0x62u, (uint16_t)(rd16(m, r->a[2] + 0x62u) + 0x0001u)); /* 0x024688 addq.w #$1, $62(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x62u));             /* 0x02468C move.w $62(a2), d0 */
L_024690:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4]));                     /* 0x024690..0x024692 move.w (a4), d1 ; bpl.b $2469e */
    if ((int16_t)r->d[1] >= 0) goto L_02469E;
    r->a[4] = rd32(m, r->a[4] + 0x2u);                                 /* 0x024694 movea.l $2(a4), a4 */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x024698 clr.w $62(a2) */
    goto L_024688;                                                     /* 0x02469C bra.b $24688 */
L_02469E:
    if ((int16_t)r->d[0] <= (int16_t)r->d[1]) goto L_0246B4;           /* 0x02469E..0x0246A0 cmp.w d1, d0 ; ble.b $246b4 */
    if (rd32(m, r->a[4] + 0xCu) == 0u) goto L_0246AE;                  /* 0x0246A2..0x0246A6 tst.l $c(a4) ; beq.b $246ae */
    r->a[4] += 0x1Au;                                                  /* 0x0246A8 lea.l $1a(a4), a4 */
    goto L_024690;                                                     /* 0x0246AC bra.b $24690 */
L_0246AE:
    r->a[4] += 0x10u;                                                  /* 0x0246AE lea.l $10(a4), a4 */
    goto L_024690;                                                     /* 0x0246B2 bra.b $24690 */
L_0246B4:
    r->d[1] = rd32(m, r->a[2] + 0x34u);                                /* 0x0246B4 move.l $34(a2), d1 */
    wr32(m, r->a[2] + 0x4u, rd32(m, r->a[2] + 0x4u) + r->d[1]);        /* 0x0246B8 add.l d1, $4(a2) */
    r->d[1] = rd32(m, r->a[2] + 0x38u);                                /* 0x0246BC move.l $38(a2), d1 */
    wr32(m, r->a[2] + 0x34u, rd32(m, r->a[2] + 0x34u) + r->d[1]);      /* 0x0246C0 add.l d1, $34(a2) */
    r->d[1] = rd32(m, r->a[2] + 0x3Cu);                                /* 0x0246C4 move.l $3c(a2), d1 */
    wr32(m, r->a[2] + 0x8u, rd32(m, r->a[2] + 0x8u) + r->d[1]);        /* 0x0246C8..0x0246CC add.l d1, $8(a2) ; bpl.b $246d2 */
    if ((int32_t)rd32(m, r->a[2] + 0x8u) >= 0) goto L_0246D2;
    wr32(m, r->a[2] + 0x8u, 0u);                                       /* 0x0246CE clr.l $8(a2) */
L_0246D2:
    r->d[1] = rd32(m, r->a[2] + 0x40u);                                /* 0x0246D2 move.l $40(a2), d1 */
    wr32(m, r->a[2] + 0x3Cu, rd32(m, r->a[2] + 0x3Cu) + r->d[1]);      /* 0x0246D6 add.l d1, $3c(a2) */
    if (rd16(m, r->a[2] + 0x14u) != 0x001Du) goto L_024720;            /* 0x0246DA..0x0246E0 cmpi.w #$1d, $14(a2) ; bne.b $24720 */
    if ((int16_t)rd16(m, r->a[2] + 0x58u) <= 3) goto L_024720;         /* 0x0246E2..0x0246E8 cmpi.w #$3, $58(a2) ; ble.b $24720 */
    if (rd8(m, r->a[2] + 0x1u) == 0u) goto L_024720;                   /* 0x0246EA..0x0246EE tst.b $1(a2) ; beq.b $24720 */
    wr16(m, r->a[2] + 0x4Au, rd16(m, r->a[2] + 0x48u));                /* 0x0246F0 move.w $48(a2), $4a(a2) */
    wr16(m, r->a[2] + 0x48u, rd16(m, r->a[2] + 0x46u));                /* 0x0246F6 move.w $46(a2), $48(a2) */
    wr16(m, r->a[2] + 0x46u, rd16(m, r->a[2] + 0x44u));                /* 0x0246FC move.w $44(a2), $46(a2) */
    wr16(m, r->a[2] + 0x44u, rd16(m, r->a[2] + 0x4u));                 /* 0x024702 move.w $4(a2), $44(a2) */
    wr16(m, r->a[2] + 0x2Au, rd16(m, r->a[2] + 0x28u));                /* 0x024708 move.w $28(a2), $2a(a2) */
    wr16(m, r->a[2] + 0x28u, rd16(m, r->a[2] + 0x26u));                /* 0x02470E move.w $26(a2), $28(a2) */
    wr16(m, r->a[2] + 0x26u, rd16(m, r->a[2] + 0x24u));                /* 0x024714 move.w $24(a2), $26(a2) */
    wr16(m, r->a[2] + 0x24u, rd16(m, r->a[2] + 0x8u));                 /* 0x02471A move.w $8(a2), $24(a2) */
L_024720:
    push_long(m, r, 0x00024724u);                                      /* 0x024720 jsr $24780(pc) */
    if (Kk_024780(m, r) < 0) return -1;
    if (rd32(m, r->a[4] + 0xCu) == 0u) goto L_024732;                  /* 0x024724..0x024728 tst.l $c(a4) ; beq.b $24732 */
    r->a[0] = r->a[4];                                                 /* 0x02472A movea.l a4, a0 */
    push_long(m, r, 0x00024732u);                                      /* 0x02472C jsr $3c5cc.l */
    if (Kk_03C5CC(m, r) < 0) return -1;
L_024732:
    if (rd32(m, r->a[4] + 0x8u) == 0u) goto L_024740;                  /* 0x024732..0x024736 tst.l $8(a4) ; beq.b $24740 */
    r->a[0] = r->a[4];                                                 /* 0x024738 movea.l a4, a0 */
    push_long(m, r, 0x00024740u);                                      /* 0x02473A jsr $3c546.l */
    if (Kk_03C546(m, r) < 0) return -1;
L_024740:
    push_word(m, r, 0x0001u);                                          /* 0x024740 move.w #$1, -(a7) */
    push_long(m, r, 0x00024748u);                                      /* 0x024744 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}

int Kk_023D8C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00023D8Cu: goto L_023D8C;
    case 0x00023D98u: goto L_023D98;
    case 0x00023E5Cu: goto L_023E5C;
    case 0x00023E7Au: goto L_023E7A;
    case 0x00023EDAu: goto L_023EDA;
    case 0x00023EF0u: goto L_023EF0;
    case 0x00023F22u: goto L_023F22;
    default: goto L_023D8C;
    }

L_023D8C:
    if ((int16_t)r->d[0] >= -3) { r->pc = 0x00023B3Au; return Kk_023A9E(m, r); }     /* 0x023D8C..0x023D90 cmpi.w #$fffd, d0 ; bge.w $23b3a */
    { r->pc = 0x00023C1Cu; return Kk_023A9E(m, r); }                                 /* 0x023D94 bra.w $23c1c */
L_023D98:
    wr8(m, r->a[2] + 0x1u, (uint8_t)(rd8(m, r->a[2] + 0x1u) | 0x80u)); /* 0x023D98 bset.b #$7, $1(a2) */
    if (rd16(m, r->a[3] + 0x14u) == 0x0006u) goto L_023DAC;            /* 0x023D9E..0x023DA4 cmpi.w #$6, $14(a3) ; beq.b $23dac */
    wr8(m, r->a[2] + 0x1u, (uint8_t)(rd8(m, r->a[2] + 0x1u) | 0x40u)); /* 0x023DA6 bset.b #$6, $1(a2) */
L_023DAC:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x58u));             /* 0x023DAC move.w $58(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x023DB0 subq.w #$1, d0 */
    wr32(m, r->a[2] + 0x34u, rd32(m, 0x00023EFAu + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u)); /* 0x023DB2 move.l $146(a16, d0.w * 8), $34(a2) */
    ;                                                                  /* 0x023DBA nop  */
    wr32(m, r->a[2] + 0x38u, rd32(m, 0x00023EFEu + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u)); /* 0x023DBC move.l $140(a16, d0.w * 8), $38(a2) */
    ;                                                                  /* 0x023DC4 nop  */
    wr32(m, r->a[2] + 0x3Cu, 0xFFFC0000u);                             /* 0x023DC6 move.l #$fffc0000, $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0x00002000u);                             /* 0x023DCE move.l #$2000, $40(a2) */
    wr32(m, r->a[2] + 0x4Cu, 0u);                                      /* 0x023DD6 clr.l $4c(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x023DDA clr.w $62(a2) */
    wr16(m, r->a[2] + 0x54u, 0u);                                      /* 0x023DDE clr.w $54(a2) */
    wr16(m, r->a[2] + 0xCu, rd16(m, r->a[3] + 0xCu));                  /* 0x023DE2 move.w $c(a3), $c(a2) */
    wr16(m, r->a[2] + 0x10u, 0x000Fu);                                 /* 0x023DE8 move.w #$f, $10(a2) */
    r->a[4] = 0x000248D6u;                                             /* 0x023DEE lea.l $248d6(pc), a4 */
    if ((int16_t)rd16(m, r->a[2] + 0x58u) <= 3) goto L_023E2E;         /* 0x023DF2..0x023DF8 cmpi.w #$3, $58(a2) ; ble.b $23e2e */
    r->a[4] = 0x00024944u;                                             /* 0x023DFA lea.l $24944(pc), a4 */
    wr16(m, r->a[2] + 0x44u, rd16(m, r->a[2] + 0x4u));                 /* 0x023DFE move.w $4(a2), $44(a2) */
    wr16(m, r->a[2] + 0x46u, rd16(m, r->a[2] + 0x4u));                 /* 0x023E04 move.w $4(a2), $46(a2) */
    wr16(m, r->a[2] + 0x48u, rd16(m, r->a[2] + 0x4u));                 /* 0x023E0A move.w $4(a2), $48(a2) */
    wr16(m, r->a[2] + 0x4Au, rd16(m, r->a[2] + 0x4u));                 /* 0x023E10 move.w $4(a2), $4a(a2) */
    wr16(m, r->a[2] + 0x24u, rd16(m, r->a[2] + 0x8u));                 /* 0x023E16 move.w $8(a2), $24(a2) */
    wr16(m, r->a[2] + 0x26u, rd16(m, r->a[2] + 0x8u));                 /* 0x023E1C move.w $8(a2), $26(a2) */
    wr16(m, r->a[2] + 0x28u, rd16(m, r->a[2] + 0x8u));                 /* 0x023E22 move.w $8(a2), $28(a2) */
    wr16(m, r->a[2] + 0x2Au, rd16(m, r->a[2] + 0x8u));                 /* 0x023E28 move.w $8(a2), $2a(a2) */
L_023E2E:
    if ((rd8(m, r->a[3] + 0xCu) & 0x1u) == 0u) goto L_023E3E;          /* 0x023E2E..0x023E34 btst.b #$0, $c(a3) ; beq.b $23e3e */
    wr32(m, r->a[2] + 0x34u, (uint32_t)(0u - rd32(m, r->a[2] + 0x34u))); /* 0x023E36 neg.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, (uint32_t)(0u - rd32(m, r->a[2] + 0x38u))); /* 0x023E3A neg.l $38(a2) */
L_023E3E:
    if (rd16(m, r->a[2] + 0x54u) != 0u) goto L_023E5E;                 /* 0x023E3E..0x023E42 tst.w $54(a2) ; bne.b $23e5e */
    if (rd32(m, r->a[2] + 0x34u) == 0u) goto L_023E86;                 /* 0x023E44..0x023E48 tst.l $34(a2) ; beq.b $23e86 */
    if ((int32_t)rd32(m, r->a[2] + 0x3Cu) < 0) goto L_023E54;          /* 0x023E4A..0x023E4E tst.l $3c(a2) ; bmi.b $23e54 */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x023E50 clr.l $40(a2) */
L_023E54:
    push_long(m, r, 0x00023E58u);                                      /* 0x023E54 jsr $24024(pc) */
    if (Kk_024024(m, r) < 0) return -1;
    push_long(m, r, 0x00023E5Cu);                                      /* 0x023E58 jsr $24688(pc) */
    if (sKk_024688(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_023E5C:
    goto L_023E3E;                                                     /* 0x023E5C bra.b $23e3e */
L_023E5E:
    push_long(m, r, r->a[2]);                                          /* 0x023E5E move.l a2, -(a7) */
    push_word(m, r, 0x0046u);                                          /* 0x023E60 move.w #$46, -(a7) */
    push_long(m, r, 0x00023E68u);                                      /* 0x023E64 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x023E68 addq.l #$6, a7 */
    push_long(m, r, r->a[2]);                                          /* 0x023E6A move.l a2, -(a7) */
    push_word(m, r, 0x0046u);                                          /* 0x023E6C move.w #$46, -(a7) */
    push_long(m, r, 0x00023E74u);                                      /* 0x023E70 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x023E74 addq.l #$6, a7 */
    push_long(m, r, 0x00023E7Au);                                      /* 0x023E76 jsr $24688(pc) */
    if (sKk_024688(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_023E7A:
    push_long(m, r, r->a[2]);                                          /* 0x023E7A move.l a2, -(a7) */
    push_word(m, r, 0x0046u);                                          /* 0x023E7C move.w #$46, -(a7) */
    push_long(m, r, 0x00023E84u);                                      /* 0x023E80 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x023E84 addq.l #$6, a7 */
L_023E86:
    wr8(m, r->a[2] + 0x1u, 0u);                                        /* 0x023E86 clr.b $1(a2) */
    r->a[4] = 0x000248A0u;                                             /* 0x023E8A lea.l $248a0(pc), a4 */
    wr16(m, r->a[2] + 0x8u, (uint16_t)(rd16(m, r->a[2] + 0x8u) & 0xFFFEu)); /* 0x023E8E andi.w #$fffe, $8(a2) */
    wr32(m, r->a[2] + 0x34u, 0x00030000u);                             /* 0x023E94 move.l #$30000, $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x023E9C clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x023EA0 clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x023EA4 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x023EA8 clr.w $62(a2) */
    wr16(m, r->a[2] + 0xCu, (uint16_t)(rd16(m, r->a[2] + 0xCu) ^ 0x0100u)); /* 0x023EAC eori.w #$100, $c(a2) */
    wr16(m, r->a[2] + 0x10u, 0x0008u);                                 /* 0x023EB2 move.w #$8, $10(a2) */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) == 0u) goto L_023EC6;          /* 0x023EB8..0x023EBE btst.b #$0, $c(a2) ; beq.b $23ec6 */
    wr32(m, r->a[2] + 0x34u, (uint32_t)(0u - rd32(m, r->a[2] + 0x34u))); /* 0x023EC0..0x023EC4 neg.l $34(a2) ; bmi.b $23edc */
    if ((int32_t)rd32(m, r->a[2] + 0x34u) < 0) goto L_023EDC;
L_023EC6:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x023EC6 move.w $4(a2), d0 */
    {                                                                  /* 0x023ECA..0x023ECE sub.w $4(a3), d0 ; bgt.w $23ef2 */
        const uint16_t s = rd16(m, r->a[3] + 0x4u), d = (uint16_t)r->d[0];
        r->d[0] = set_word(r->d[0], (uint16_t)(d - s));
        if ((int16_t)d > (int16_t)s) goto L_023EF2;
    }
    push_long(m, r, 0x00023ED6u);                                      /* 0x023ED2 jsr $23f8a(pc) */
    if (Kk_023F8A(m, r) < 0) return -1;
    push_long(m, r, 0x00023EDAu);                                      /* 0x023ED6 jsr $24688(pc) */
    if (sKk_024688(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_023EDA:
    goto L_023EC6;                                                     /* 0x023EDA bra.b $23ec6 */
L_023EDC:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x023EDC move.w $4(a2), d0 */
    {                                                                  /* 0x023EE0..0x023EE4 sub.w $4(a3), d0 ; blt.w $23ef2 */
        const uint16_t s = rd16(m, r->a[3] + 0x4u), d = (uint16_t)r->d[0];
        r->d[0] = set_word(r->d[0], (uint16_t)(d - s));
        if ((int16_t)d < (int16_t)s) goto L_023EF2;
    }
    push_long(m, r, 0x00023EECu);                                      /* 0x023EE8 jsr $23f8a(pc) */
    if (Kk_023F8A(m, r) < 0) return -1;
    push_long(m, r, 0x00023EF0u);                                      /* 0x023EEC jsr $24688(pc) */
    if (sKk_024688(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_023EF0:
    goto L_023EDC;                                                     /* 0x023EF0 bra.b $23edc */
L_023EF2:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x023EF2 clr.w $58(a2) */
    { r->pc = 0x00023B3Au; return Kk_023A9E(m, r); }                                 /* 0x023EF6 bra.w $23b3a */
    /* DATA 0x023EFA-0x023F21: 5 (x speed, x acceleration) long pairs by level, read at 0x023DB2/0x023DBC */
L_023F22:
    r->a[4] = 0x000249B2u;                                             /* 0x023F22 lea.l $249b2(pc), a4 */
    wr32(m, r->a[2] + 0x34u, 0u);                                      /* 0x023F26 clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x023F2A clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0xFFFC4000u);                             /* 0x023F2E move.l #$fffc4000, $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0x00001000u);                             /* 0x023F36 move.l #$1000, $40(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x023F3E clr.w $62(a2) */
    wr16(m, r->a[2] + 0x10u, 0x000Au);                                 /* 0x023F42 move.w #$a, $10(a2) */
    r->pc = 0x00023F48u;                                               /* falls into 0x023F48 */
    return 0;
}
