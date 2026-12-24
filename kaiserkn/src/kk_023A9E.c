/* ROM 0x023A9E: companion task of a fighter (A2 = companion, type 0x1D, popped from the task stack; A3 = its fighter): set-up,
 * then hover above the fighter, turn with it and catch up at 2, 2.75 or 3.25 px/frame. Leaves to 0x023D98 (thrown, +0x58 set),
 * 0x023D8C and 0x023F22 (round over). */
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

int Kk_023A9E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x023D52u: goto L_023D52;
    case 0x00023A9Eu: goto L_023A9E;
    case 0x00024688u: return sKk_024688(m, r) < 0 ? -1 : 0;           /* the shared animation step itself */
    case 0x00023ADCu: goto L_023ADC;
    case 0x00023B32u: goto L_023B32;
    case 0x00023B3Au: goto L_023B3A;
    case 0x00023C18u: goto L_023C18;
    case 0x00023C1Cu: goto L_023C1C;
    case 0x00023C86u: goto L_023C86;
    case 0x00023CD0u: goto L_023CD0;
    case 0x00023CDEu: goto L_023CDE;
    case 0x00023D44u: goto L_023D44;
    default: return -1;
    }

L_023A9E:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x023A9E movea.l (a7)+, a2 */
    r->a[7] += 4u;
    wr16(m, r->a[2] + 0x14u, 0x001Du);                                 /* 0x023AA0 move.w #$1d, $14(a2) */
    wr8(m, r->a[2] + 0x1u, 0u);                                        /* 0x023AA6 clr.b $1(a2) */
    r->a[3] = rd32(m, r->a[2] + 0x2Cu);                                /* 0x023AAA movea.l $2c(a2), a3 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));             /* 0x023AAE move.w $14(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0006u)); /* 0x023AB2 subq.w #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x023AB4 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x001Cu)); /* 0x023AB6 addi.w #$1c, d0 */
    wr16(m, r->a[2] + 0x12u, (uint16_t)r->d[0]);                       /* 0x023ABA move.w d0, $12(a2) */
    wr16(m, r->a[2] + 0x16u, 0x0241u);                                 /* 0x023ABE move.w #$241, $16(a2) */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x023AC4 clr.w $58(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x023AC8 clr.w $62(a2) */
    wr8(m, r->a[2] + 0x66u, 0u);                                       /* 0x023ACC sf.b $66(a2) */
    wr32(m, r->a[2] + 0x4Cu, 0u);                                      /* 0x023AD0 clr.l $4c(a2) */
    push_word(m, r, 0x0001u);                                          /* 0x023AD4 move.w #$1, -(a7) */
    push_long(m, r, 0x00023ADCu);                                      /* 0x023AD8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_023ADC:
    r->a[7] += 2u;                                                     /* 0x023ADC addq.l #$2, a7 */
    if (rd16(m, r->a[3] + 0x5Au) != 0x0014u) goto L_023B3A;            /* 0x023ADE..0x023AE4 cmpi.w #$14, $5a(a3) ; bne.b $23b3a */
    r->a[4] = 0x00024804u;                                             /* 0x023AE6 lea.l $24804(pc), a4 */
    wr16(m, r->a[2] + 0x4u, rd16(m, r->a[3] + 0x4u));                  /* 0x023AEA move.w $4(a3), $4(a2) */
    wr16(m, r->a[2] + 0x8u, rd16(m, r->a[3] + 0x8u));                  /* 0x023AF0 move.w $8(a3), $8(a2) */
    wr16(m, r->a[2] + 0x8u, (uint16_t)(rd16(m, r->a[2] + 0x8u) + 0x004Cu)); /* 0x023AF6 addi.w #$4c, $8(a2) */
    wr32(m, r->a[2] + 0x34u, 0u);                                      /* 0x023AFC clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x023B00 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x023B04 clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x023B08 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x023B0C clr.w $62(a2) */
    wr16(m, r->a[2] + 0x10u, 0x000Fu);                                 /* 0x023B10 move.w #$f, $10(a2) */
    wr16(m, r->a[2] + 0xCu, rd16(m, r->a[3] + 0xCu));                  /* 0x023B16 move.w $c(a3), $c(a2) */
    r->d[0] = set_word(r->d[0], 0x0008u);                              /* 0x023B1C move.w #$8, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) goto L_023B2A;          /* 0x023B20..0x023B26 btst.b #$0, $c(a2) ; bne.b $23b2a */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x023B28 neg.w d0 */
L_023B2A:
    wr16(m, r->a[2] + 0x4u, (uint16_t)(rd16(m, r->a[2] + 0x4u) + (uint16_t)r->d[0])); /* 0x023B2A add.w d0, $4(a2) */
L_023B2E:
    push_long(m, r, 0x00023B32u);                                      /* 0x023B2E jsr $24688(pc) */
    if (sKk_024688(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_023B32:
    if ((int16_t)rd16(m, r->a[3] + 0x62u) < 80) goto L_023B2E;         /* 0x023B32..0x023B38 cmpi.w #$50, $62(a3) ; blt.b $23b2e */
L_023B3A:
    r->a[4] = 0x0002483Au;                                             /* 0x023B3A lea.l $2483a(pc), a4 */
    wr16(m, r->a[2] + 0x4u, rd16(m, r->a[3] + 0x4u));                  /* 0x023B3E move.w $4(a3), $4(a2) */
    wr32(m, r->a[2] + 0x34u, 0u);                                      /* 0x023B44 clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x023B48 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x023B4C clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x023B50 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x10u, 0x0008u);                                 /* 0x023B54 move.w #$8, $10(a2) */
    wr16(m, r->a[2] + 0xCu, rd16(m, r->a[3] + 0xCu));                  /* 0x023B5A move.w $c(a3), $c(a2) */
L_023B60:
    if (rd8(m, a5 + 0x139Au) != 0x01u) goto L_023B80;                  /* 0x023B60..0x023B66 cmpi.b #$1, $139a(a5) ; bne.b $23b80 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x8u));              /* 0x023B68 move.w $8(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0070u)); /* 0x023B6C addi.w #$70, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 0x8u));              /* 0x023B70 move.w $8(a2), d1 */
    if ((int16_t)r->d[1] > (int16_t)r->d[0]) goto L_023B80;            /* 0x023B74..0x023B76 cmp.w d0, d1 ; bgt.b $23b80 */
    if ((int16_t)rd16(m, r->a[3] + 0x60u) < 0) { r->pc = 0x00023F22u; return 0; } /* 0x023B78..0x023B7C tst.w $60(a3) ; bmi.w $23f22 */
L_023B80:
    if (rd16(m, r->a[2] + 0x58u) != 0u) { r->pc = 0x00023D98u; return 0; } /* 0x023B80..0x023B84 tst.w $58(a2) ; bne.w $23d98 */
    if (rd32(m, r->a[3] + 0x34u) != 0u) goto L_023BB0;                 /* 0x023B88..0x023B8C tst.l $34(a3) ; bne.b $23bb0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x023B8E move.w $4(a2), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[3] + 0x4u));              /* 0x023B92 move.w $4(a3), d1 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) goto L_023BA0;          /* 0x023B96..0x023B9C btst.b #$0, $c(a2) ; bne.b $23ba0 */
    { const uint32_t t = r->d[0]; r->d[0] = r->d[1]; r->d[1] = t; }    /* 0x023B9E exg.l d0, d1 */
L_023BA0:
    {                                                                  /* 0x023BA0..0x023BA6 sub.w d1, d0 ; blt.w $23cde ; bgt.b $23c1c */
        const uint16_t s = (uint16_t)r->d[1], d = (uint16_t)r->d[0];
        r->d[0] = set_word(r->d[0], (uint16_t)(d - s));
        if ((int16_t)d < (int16_t)s) goto L_023CDE;
        if ((int16_t)d > (int16_t)s) goto L_023C1C;
    }
    wr16(m, r->a[2] + 0xCu, rd16(m, r->a[3] + 0xCu));                  /* 0x023BA8 move.w $c(a3), $c(a2) */
    goto L_023C10;                                                     /* 0x023BAE bra.b $23c10 */
L_023BB0:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x4u));              /* 0x023BB0 move.w $4(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, rd32(m, r->a[3] + 0x6Cu) + 0x4u))); /* 0x023BB4..0x023BBC sub.w ([$6c, a3], $4), d0 ; bmi.b $23be8 */
    if ((int16_t)r->d[0] < 0) goto L_023BE8;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x023BBE move.w $4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[3] + 0x4u))); /* 0x023BC2..0x023BC6 sub.w $4(a3), d0 ; bpl.b $23bda */
    if ((int16_t)r->d[0] >= 0) goto L_023BDA;
    wr8(m, r->a[2] + 0xCu, (uint8_t)(rd8(m, r->a[2] + 0xCu) | 0x1u));  /* 0x023BC8 bset.b #$0, $c(a2) */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x023BCE neg.w d0 */
    if ((int16_t)r->d[0] >= 32) goto L_023CDE;                         /* 0x023BD0..0x023BD4 cmpi.w #$20, d0 ; bge.w $23cde */
    goto L_023C10;                                                     /* 0x023BD8 bra.b $23c10 */
L_023BDA:
    wr8(m, r->a[2] + 0xCu, (uint8_t)(rd8(m, r->a[2] + 0xCu) | 0x1u));  /* 0x023BDA bset.b #$0, $c(a2) */
    if ((int16_t)r->d[0] >= 32) goto L_023C1C;                         /* 0x023BE0..0x023BE4 cmpi.w #$20, d0 ; bge.b $23c1c */
    goto L_023C10;                                                     /* 0x023BE6 bra.b $23c10 */
L_023BE8:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x4u));              /* 0x023BE8 move.w $4(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[2] + 0x4u))); /* 0x023BEC..0x023BF0 sub.w $4(a2), d0 ; bpl.b $23c04 */
    if ((int16_t)r->d[0] >= 0) goto L_023C04;
    wr8(m, r->a[2] + 0xCu, (uint8_t)(rd8(m, r->a[2] + 0xCu) & ~0x1u)); /* 0x023BF2 bclr.b #$0, $c(a2) */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x023BF8 neg.w d0 */
    if ((int16_t)r->d[0] >= 32) goto L_023CDE;                         /* 0x023BFA..0x023BFE cmpi.w #$20, d0 ; bge.w $23cde */
    goto L_023C10;                                                     /* 0x023C02 bra.b $23c10 */
L_023C04:
    wr8(m, r->a[2] + 0xCu, (uint8_t)(rd8(m, r->a[2] + 0xCu) & ~0x1u)); /* 0x023C04 bclr.b #$0, $c(a2) */
    if ((int16_t)r->d[0] >= 32) goto L_023C1C;                         /* 0x023C0A..0x023C0E cmpi.w #$20, d0 ; bge.b $23c1c */
L_023C10:
    push_long(m, r, 0x00023C14u);                                      /* 0x023C10 jsr $23f8a(pc) */
    if (Kk_023F8A(m, r) < 0) return -1;
    push_long(m, r, 0x00023C18u);                                      /* 0x023C14 jsr $24688(pc) */
    if (sKk_024688(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_023C18:
    goto L_023B60;                                                     /* 0x023C18 bra.w $23b60 */
L_023C1C:
    r->a[4] = 0x0002483Au;                                             /* 0x023C1C lea.l $2483a(pc), a4 */
    wr32(m, r->a[2] + 0x34u, 0x00020000u);                             /* 0x023C20 move.l #$20000, $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x023C28 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x023C2C clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x023C30 clr.l $40(a2) */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) == 0u) goto L_023C40;          /* 0x023C34..0x023C3A btst.b #$0, $c(a2) ; beq.b $23c40 */
    wr32(m, r->a[2] + 0x34u, (uint32_t)(0u - rd32(m, r->a[2] + 0x34u))); /* 0x023C3C neg.l $34(a2) */
L_023C40:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x023C40 move.w $4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[3] + 0x4u))); /* 0x023C44..0x023C48 sub.w $4(a3), d0 ; bmi.b $23c94 */
    if ((int16_t)r->d[0] < 0) goto L_023C94;
L_023C4A:
    if (rd16(m, r->a[2] + 0x58u) != 0u) { r->pc = 0x00023D98u; return 0; } /* 0x023C4A..0x023C4E tst.w $58(a2) ; bne.w $23d98 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x023C52 move.w $4(a2), d0 */
    {                                                                  /* 0x023C56..0x023C5A sub.w $4(a3), d0 ; blt.b $23c88 */
        const uint16_t s = rd16(m, r->a[3] + 0x4u), d = (uint16_t)r->d[0];
        r->d[0] = set_word(r->d[0], (uint16_t)(d - s));
        if ((int16_t)d < (int16_t)s) goto L_023C88;
    }
    if ((int16_t)r->d[0] < 64) goto L_023C7E;                          /* 0x023C5C..0x023C60 cmpi.w #$40, d0 ; blt.b $23c7e */
    r->a[4] = 0x000248A0u;                                             /* 0x023C62 lea.l $248a0(pc), a4 */
    if ((int16_t)rd16(m, r->a[2] + 0x34u) < 0) goto L_023C76;          /* 0x023C66..0x023C6A tst.w $34(a2) ; bmi.b $23c76 */
    wr32(m, r->a[2] + 0x34u, 0x00034000u);                             /* 0x023C6C move.l #$34000, $34(a2) */
    goto L_023C7E;                                                     /* 0x023C74 bra.b $23c7e */
L_023C76:
    wr32(m, r->a[2] + 0x34u, 0xFFFCC000u);                             /* 0x023C76 move.l #$fffcc000, $34(a2) */
L_023C7E:
    push_long(m, r, 0x00023C82u);                                      /* 0x023C7E jsr $23f8a(pc) */
    if (Kk_023F8A(m, r) < 0) return -1;
    push_long(m, r, 0x00023C86u);                                      /* 0x023C82 jsr $24688(pc) */
    if (sKk_024688(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_023C86:
    goto L_023C4A;                                                     /* 0x023C86 bra.b $23c4a */
L_023C88:
    if ((int16_t)r->d[0] >= -4) goto L_023B3A;                         /* 0x023C88..0x023C8C cmpi.w #$fffc, d0 ; bge.w $23b3a */
    goto L_023CDE;                                                     /* 0x023C90 bra.w $23cde */
L_023C94:
    if (rd16(m, r->a[2] + 0x58u) != 0u) { r->pc = 0x00023D98u; return 0; } /* 0x023C94..0x023C98 tst.w $58(a2) ; bne.w $23d98 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x023C9C move.w $4(a2), d0 */
    {                                                                  /* 0x023CA0..0x023CA4 sub.w $4(a3), d0 ; bgt.b $23cd2 */
        const uint16_t s = rd16(m, r->a[3] + 0x4u), d = (uint16_t)r->d[0];
        r->d[0] = set_word(r->d[0], (uint16_t)(d - s));
        if ((int16_t)d > (int16_t)s) goto L_023CD2;
    }
    if ((int16_t)r->d[0] > -64) goto L_023CC8;                         /* 0x023CA6..0x023CAA cmpi.w #$ffc0, d0 ; bgt.b $23cc8 */
    r->a[4] = 0x000248A0u;                                             /* 0x023CAC lea.l $248a0(pc), a4 */
    if ((int16_t)rd16(m, r->a[2] + 0x34u) < 0) goto L_023CC0;          /* 0x023CB0..0x023CB4 tst.w $34(a2) ; bmi.b $23cc0 */
    wr32(m, r->a[2] + 0x34u, 0x00034000u);                             /* 0x023CB6 move.l #$34000, $34(a2) */
    goto L_023CC8;                                                     /* 0x023CBE bra.b $23cc8 */
L_023CC0:
    wr32(m, r->a[2] + 0x34u, 0xFFFCC000u);                             /* 0x023CC0 move.l #$fffcc000, $34(a2) */
L_023CC8:
    push_long(m, r, 0x00023CCCu);                                      /* 0x023CC8 jsr $23f8a(pc) */
    if (Kk_023F8A(m, r) < 0) return -1;
    push_long(m, r, 0x00023CD0u);                                      /* 0x023CCC jsr $24688(pc) */
    if (sKk_024688(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_023CD0:
    goto L_023C94;                                                     /* 0x023CD0 bra.b $23c94 */
L_023CD2:
    if ((int16_t)r->d[0] <= 4) goto L_023B3A;                          /* 0x023CD2..0x023CD6 cmpi.w #$4, d0 ; ble.w $23b3a */
    goto L_023CDE;                                                     /* 0x023CDA bra.w $23cde */
L_023CDE:
    r->a[4] = 0x0002483Au;                                             /* 0x023CDE lea.l $2483a(pc), a4 */
    wr32(m, r->a[2] + 0x34u, 0x00020000u);                             /* 0x023CE2 move.l #$20000, $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x023CEA clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x023CEE clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x023CF2 clr.l $40(a2) */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) goto L_023D02;          /* 0x023CF6..0x023CFC btst.b #$0, $c(a2) ; bne.b $23d02 */
    wr32(m, r->a[2] + 0x34u, (uint32_t)(0u - rd32(m, r->a[2] + 0x34u))); /* 0x023CFE neg.l $34(a2) */
L_023D02:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x023D02 move.w $4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[3] + 0x4u))); /* 0x023D06..0x023D0A sub.w $4(a3), d0 ; bpl.b $23d52 */
    if ((int16_t)r->d[0] >= 0) goto L_023D52;
L_023D0C:
    if (rd16(m, r->a[2] + 0x58u) != 0u) { r->pc = 0x00023D98u; return 0; } /* 0x023D0C..0x023D10 tst.w $58(a2) ; bne.w $23d98 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x023D14 move.w $4(a2), d0 */
    {                                                                  /* 0x023D18..0x023D1C sub.w $4(a3), d0 ; bgt.b $23d46 */
        const uint16_t s = rd16(m, r->a[3] + 0x4u), d = (uint16_t)r->d[0];
        r->d[0] = set_word(r->d[0], (uint16_t)(d - s));
        if ((int16_t)d > (int16_t)s) goto L_023D46;
    }
    if ((int16_t)r->d[0] > -64) goto L_023D3C;                         /* 0x023D1E..0x023D22 cmpi.w #$ffc0, d0 ; bgt.b $23d3c */
    if ((int16_t)rd16(m, r->a[2] + 0x34u) < 0) goto L_023D34;          /* 0x023D24..0x023D28 tst.w $34(a2) ; bmi.b $23d34 */
    wr32(m, r->a[2] + 0x34u, 0x0002C000u);                             /* 0x023D2A move.l #$2c000, $34(a2) */
    goto L_023D3C;                                                     /* 0x023D32 bra.b $23d3c */
L_023D34:
    wr32(m, r->a[2] + 0x34u, 0xFFFD4000u);                             /* 0x023D34 move.l #$fffd4000, $34(a2) */
L_023D3C:
    push_long(m, r, 0x00023D40u);                                      /* 0x023D3C jsr $23f8a(pc) */
    if (Kk_023F8A(m, r) < 0) return -1;
    push_long(m, r, 0x00023D44u);                                      /* 0x023D40 jsr $24688(pc) */
    if (sKk_024688(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_023D44:
    goto L_023D0C;                                                     /* 0x023D44 bra.b $23d0c */
L_023D46:
    if ((int16_t)r->d[0] <= 3) goto L_023B3A;                          /* 0x023D46..0x023D4A cmpi.w #$3, d0 ; ble.w $23b3a */
    goto L_023C1C;                                                     /* 0x023D4E bra.w $23c1c */
L_023D52:
    if (rd16(m, r->a[2] + 0x58u) != 0u) { r->pc = 0x00023D98u; return 0; } /* 0x023D52..0x023D56 tst.w $58(a2) ; bne.w $23d98 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x023D5A move.w $4(a2), d0 */
    {                                                                  /* 0x023D5E..0x023D62 sub.w $4(a3), d0 ; blt.b $23d8c */
        const uint16_t s = rd16(m, r->a[3] + 0x4u), d = (uint16_t)r->d[0];
        r->d[0] = set_word(r->d[0], (uint16_t)(d - s));
        if ((int16_t)d < (int16_t)s) { r->pc = 0x00023D8Cu; return 0; }
    }
    r->pc = 0x00023D64u;                                               /* falls into 0x023D64 */
    return Kk_023D64(m, r);
}
