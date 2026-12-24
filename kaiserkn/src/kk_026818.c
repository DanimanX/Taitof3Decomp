/* ROM 0x026818: run the attract intro zoom-in sequence. */
#include "kk_auto.h"

static int yield_frame(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x096D0A: play sound command unless muted/blocked by game flags. */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    /* 0x096D0A tst.b $1398(a5); 0x096D0E bmi.b $96d1a */
    if ((int8_t)rd8(m, a5 + 0x1398u) < 0)
        return Kk_096D1A(m, r);
    /* 0x096D10 btst.b #$6, $3156(a5); 0x096D16 bne.b $96d1a */
    if ((rd8(m, a5 + 0x3156u) & 0x40u) != 0u)
        return Kk_096D1A(m, r);
    /* 0x096D18 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_026818(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x026BB4u: goto L_026BB4;
    case 0x00026818u:
        goto L_026818;
    case 0x0002685Cu:
        goto L_02685C;
    case 0x00026962u:
        goto L_026962;
    case 0x00026B78u: goto L_026B78;
    case 0x00026BEAu: goto L_026BEA;
    case 0x00026C2Cu: goto L_026C2C;
    case 0x00026C7Au: goto L_026C7A;
    case 0x00026CC0u: goto L_026CC0;
    case 0x00026D10u: goto L_026D10;
    case 0x00026D34u: goto L_026D34;
    case 0x00026D4Au: goto L_026D4A;
    case 0x00026E32u: goto L_026E32;
    case 0x00026EECu: goto L_026EEC;
    case 0x00026F3Eu: goto L_026F3E;
    case 0x00027012u: goto L_027012;
    case 0x0002704Eu: goto L_02704E;
    case 0x0002708Eu: goto L_02708E;
    case 0x000270BAu: goto L_0270BA;
    case 0x000270D0u: goto L_0270D0;
    case 0x00027112u: goto L_027112;
    case 0x0002712Cu: goto L_02712C;
    case 0x00027140u: goto L_027140;
    case 0x000271A4u: goto L_0271A4;
    case 0x000271CCu: goto L_0271CC;
    case 0x0002724Au: goto L_02724A;
    case 0x00027280u: goto L_027280;
    case 0x000272C2u: goto L_0272C2;
    case 0x000272EEu: goto L_0272EE;
    case 0x0002731Cu: goto L_02731C;
    case 0x00027340u: goto L_027340;
    case 0x0002736Au: goto L_02736A;
    default:
        return -1;
    }

L_026818:
    /* 0x026818 link.w a6, #$ffd0 */
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];
    r->a[7] -= 0x30u;
    /* 0x02681C move.w #$5008, $40ea(a5) */
    wr16(m, a5 + 0x40EAu, 0x5008u);
    /* 0x026822 move.l #$ff100000, d0 */
    r->d[0] = 0xFF100000u;
    /* 0x026828 move.l d0, -$7eec(a5) */
    wr32(m, a5 - 0x7EECu, r->d[0]);
    /* 0x02682C move.l d0, $40f0(a5) */
    wr32(m, a5 + 0x40F0u, r->d[0]);
    /* 0x026830 move.l d0, $40f4(a5) */
    wr32(m, a5 + 0x40F4u, r->d[0]);
    /* 0x026834..0x026842 move.l #$27fb2,-(a7); move.w #$3a,-(a7); jsr $c56.w; addq.l #$6,a7 */
    push_long(m, r, 0x00027FB2u);
    push_word(m, r, 0x003Au);
    push_long(m, r, 0x00026842u);
    if (Kk_000C56(m, r) < 0)
        return -1;
    r->a[7] += 6u;
    /* 0x026844..0x026852 move.l #$28058,-(a7); move.w #$3a,-(a7); jsr $c56.w; addq.l #$6,a7 */
    push_long(m, r, 0x00028058u);
    push_word(m, r, 0x003Au);
    push_long(m, r, 0x00026852u);
    if (Kk_000C56(m, r) < 0)
        return -1;
    r->a[7] += 6u;
    /* 0x026854..0x026858 move.w #$1, -(a7); jsr $a86.w */
    return yield_frame(m, r, 1u, 0x0002685Cu);

L_02685C:
    /* 0x02685C addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x02685E clr.l -$30(a6) */
    wr32(m, r->a[6] - 0x30u, 0u);
    /* 0x026862 move.l #$2000000, -$2c(a6) */
    wr32(m, r->a[6] - 0x2Cu, 0x02000000u);
    /* 0x02686A clr.l -$28(a6) */
    wr32(m, r->a[6] - 0x28u, 0u);
    /* 0x02686E move.l #$788000, -$24(a6) */
    wr32(m, r->a[6] - 0x24u, 0x00788000u);
    /* 0x026876 clr.l -$20(a6) */
    wr32(m, r->a[6] - 0x20u, 0u);
    /* 0x02687A moveq #$0, d6 */
    r->d[6] = 0u;
    /* 0x02687C moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x02687E moveq #$1d, d7 */
    r->d[7] = 0x1Du;

L_026880:
    /* 0x026880 move.l #$2080000, d1 */
    r->d[1] = 0x02080000u;
    /* 0x026886 sub.l d6, d1 */
    r->d[1] -= r->d[6];
    /* 0x026888 cmpi.l #$1800000, d1; 0x02688E bgt.b $268ba */
    if ((int32_t)r->d[1] > (int32_t)0x01800000u)
        goto L_0268BA;
    /* 0x026890 asr.l #$5, d1 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 5);
    /* 0x026892 cmp.l d5, d1; 0x026894 bgt.b $268ba */
    if ((int32_t)r->d[1] > (int32_t)r->d[5])
        goto L_0268BA;
    /* 0x026896 cmpi.l #$4000, d1; 0x02689C bge.b $268a4 */
    if ((int32_t)r->d[1] < (int32_t)0x00004000u) {
        /* 0x02689E move.l #$4000, d1 */
        r->d[1] = 0x00004000u;
    }
    /* 0x0268A4 move.l d1, d5 */
    r->d[5] = r->d[1];
    /* 0x0268A6 add.l d5, d6 */
    r->d[6] += r->d[5];
    /* 0x0268A8 cmpi.l #$2000000, d6; 0x0268AE ble.b $268c8 */
    if ((int32_t)r->d[6] > (int32_t)0x02000000u) {
        /* 0x0268B0 move.l #$2000000, d6 */
        r->d[6] = 0x02000000u;
        /* 0x0268B6 subq.w #$1, d7; 0x0268B8 bra.b $268c8 */
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));
    }
    goto L_0268C8;

L_0268BA:
    /* 0x0268BA move.l #$c0000, d0 */
    r->d[0] = 0x000C0000u;
    /* 0x0268C0 sub.l d5, d0 */
    r->d[0] -= r->d[5];
    /* 0x0268C2 asr.l #$6, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
    /* 0x0268C4 add.l d0, d5 */
    r->d[5] += r->d[0];
    /* 0x0268C6 add.l d5, d6 */
    r->d[6] += r->d[5];

L_0268C8:
    /* 0x0268C8 move.l d6, d0; 0x0268CA swap d0; 0x0268CC subi.w #$f0, d0 */
    r->d[0] = (r->d[6] >> 16) | (r->d[6] << 16);
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x00F0u));
    /* 0x0268D0 move.l $40f0(a5), $40f4(a5) */
    wr32(m, a5 + 0x40F4u, rd32(m, a5 + 0x40F0u));
    /* 0x0268D6 move.l -$7eec(a5), $40f0(a5) */
    wr32(m, a5 + 0x40F0u, rd32(m, a5 - 0x7EECu));
    /* 0x0268DC move.w d0, -$7eec(a5) */
    wr16(m, a5 - 0x7EECu, (uint16_t)r->d[0]);
    /* 0x0268E0 move.l d5, d0; 0x0268E2 asr.l #$3, d0; 0x0268E4 neg.l d0; 0x0268E6 add.l d5, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[5] >> 3);
    r->d[0] = 0u - r->d[0];
    r->d[0] += r->d[5];
    /* 0x0268E8 add.l d0, -$7edc(a5) */
    wr32(m, a5 - 0x7EDCu, rd32(m, a5 - 0x7EDCu) + r->d[0]);
    /* 0x0268EC cmpi.w #$e0, -$7edc(a5); 0x0268F2 ble.b $268fa */
    if ((int16_t)rd16(m, a5 - 0x7EDCu) > (int16_t)0x00E0u) {
        /* 0x0268F4 move.w #$e0, -$7edc(a5) */
        wr16(m, a5 - 0x7EDCu, 0x00E0u);
    }
    /* 0x0268FA movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    /* 0x0268FE move.l #$2000000, d3; 0x026904 sub.l d6, d3 */
    r->d[3] = 0x02000000u - r->d[6];
    /* 0x026906 move.l d3, d0; 0x026908 asr.l #$2, d0; 0x02690A sub.l d0, d3 */
    r->d[0] = (uint32_t)((int32_t)r->d[3] >> 2);
    r->d[3] -= r->d[0];
    /* 0x02690C swap d3; 0x02690E add.w -$24(a6), d3; 0x026912 addi.w #$10, d3 */
    r->d[3] = (r->d[3] >> 16) | (r->d[3] << 16);
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + rd16(m, r->a[6] - 0x24u)));
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + 0x0010u));
    /* 0x026916 move.l -$30(a6), d0; 0x02691A addi.l #$4800, d0 */
    r->d[0] = rd32(m, r->a[6] - 0x30u) + 0x00004800u;
    /* 0x026920 cmpi.l #$20000, d0; 0x026926 bcs.b $2692e */
    if (r->d[0] >= 0x00020000u) {
        /* 0x026928 subi.l #$20000, d0 */
        r->d[0] -= 0x00020000u;
    }
    /* 0x02692E move.l d0, -$30(a6) */
    wr32(m, r->a[6] - 0x30u, r->d[0]);
    /* 0x026932 swap d0; 0x026934 addi.w #$14ad, d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x14ADu));
    /* 0x026938 move.w #$a0, d2 */
    r->d[2] = set_word(r->d[2], 0x00A0u);
    /* 0x02693C move.w #$ab, d4; 0x026940 move.w d4, d7; 0x026942 lsl.w #$8, d4 */
    r->d[4] = set_word(r->d[4], 0x00ABu);
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[4]);
    r->d[4] = set_word(r->d[4], (uint16_t)((r->d[4] & 0xFFFFu) << 8));
    /* 0x026944 move.b d7, d4; 0x026946 swap d4; 0x026948 move.w #$200, d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (r->d[7] & 0xFFu);
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);
    r->d[4] = set_word(r->d[4], 0x0200u);
    /* 0x02694C move.w #$320, d5 */
    r->d[5] = set_word(r->d[5], 0x0320u);
    /* 0x026950 jsr $3e3c.l */
    push_long(m, r, 0x00026956u);
    if (Kk_003E3C(m, r) < 0)
        return -1;
    /* 0x026956 movem.l (a7)+, d5-d7 */
    r->d[5] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x02695A..0x02695E move.w #$1, -(a7); jsr $a86.w */
    return yield_frame(m, r, 1u, 0x00026962u);

L_026962:
    /* 0x026962 addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x026964 tst.w d7; 0x026966 bpl.w $26880 */
    if ((int16_t)r->d[7] >= 0)
        goto L_026880;
    /* 0x02696A bra.b $2698c */
    /* DATA 0x02696C-0x02698B: 16 (dx,dy) byte pairs, read at 0x026AF8/0x026AFE */
    wr8(m, a5 + 0x40EDu, 0x01u);                                       /* 0x02698C move.b #$1, $40ed(a5) */
    r->a[0] = 0x00620800u;                                             /* 0x026992 lea.l $620800.l, a0 */
    r->d[0] = set_word(r->d[0], 0x000Fu);                              /* 0x026998 move.w #$f, d0 */
    push_long(m, r, 0x000269A2u);                                      /* 0x02699C jsr $29da8.l */
    if (Kk_029DA8(m, r) < 0) return -1;
    wr8(m, a5 + 0x40D8u, 0x0Fu);                                       /* 0x0269A2 move.b #$f, $40d8(a5) */
    r->a[0] = 0x0062A600u;                                             /* 0x0269A8 lea.l $62a600.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);      /* 0x0269AE adda.w -$7ef8(a5), a0 */
    r->d[1] = set_word(r->d[1], 0x00DFu);                              /* 0x0269B2 move.w #$df, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                              /* 0x0269B6 move.w #$3f, d0 */
L_0269BA:
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x0269BA move.w d0, (a0)+ */
    r->a[0] += 2u;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));             /* 0x0269BC dbra d1, $269ba */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_0269BA;
    wr16(m, a5 + 0x40E4u, 0x7002u);                                    /* 0x0269C0 move.w #$7002, $40e4(a5) */
    wr16(m, a5 + 0x40E6u, 0x5004u);                                    /* 0x0269C6 move.w #$5004, $40e6(a5) */
    wr16(m, a5 + 0x40E8u, 0x5006u);                                    /* 0x0269CC move.w #$5006, $40e8(a5) */
    wr16(m, a5 + 0x40EAu, 0x5008u);                                    /* 0x0269D2 move.w #$5008, $40ea(a5) */
    wr16(m, a5 + 0x40E2u, 0x9099u);                                    /* 0x0269D8 move.w #$9099, $40e2(a5) */
    push_long(m, r, 0x00028290u);                                      /* 0x0269DE move.l #$28290, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x0269E4 move.w #$3, -(a7) */
    push_long(m, r, 0x000269ECu);                                      /* 0x0269E8 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x0269EC addq.l #$6, a7 */
    r->d[0] = 0x0E20001Fu;                                             /* 0x0269EE move.l #$e20001f, d0 */
    r->a[0] = 0x00028DC2u;                                             /* 0x0269F4 lea.l $28dc2(pc), a0 */
    push_long(m, r, 0x000269FCu);                                      /* 0x0269F8 jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) return -1;
    r->d[0] = 0x0E40001Fu;                                             /* 0x0269FC move.l #$e40001f, d0 */
    r->a[0] = 0x00028E02u;                                             /* 0x026A02 lea.l $28e02(pc), a0 */
    push_long(m, r, 0x00026A0Au);                                      /* 0x026A06 jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) return -1;
    r->d[0] = 0x1B00001Fu;                                             /* 0x026A0A move.l #$1b00001f, d0 */
    r->a[0] = 0x00028DC2u;                                             /* 0x026A10 lea.l $28dc2(pc), a0 */
    push_long(m, r, 0x00026A18u);                                      /* 0x026A14 jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) return -1;
    wr8(m, r->a[6] - 0xCu, 0u);                                        /* 0x026A18 sf.b -$c(a6) */
    wr32(m, r->a[6] - 0x10u, 0x00400000u);                             /* 0x026A1C move.l #$400000, -$10(a6) */
    push_long(m, r, 0x00026A28u);                                      /* 0x026A24 jsr $260ea(pc) */
    if (Kk_0260EA(m, r) < 0) return -1;
    push_long(m, r, 0x00026A2Cu);                                      /* 0x026A28 jsr $26106(pc) */
    if (Kk_026106(m, r) < 0) return -1;
    wr16(m, a5 - 0x7EEAu, 0x8000u);                                    /* 0x026A2C move.w #$8000, -$7eea(a5) */
    r->a[4] = 0x00026B7Eu;                                             /* 0x026A32 lea.l $26b7e(pc), a4 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4]));                     /* 0x026A36 move.w (a4)+, d6 */
    r->a[4] += 2u;
    r->d[7] = 0u;                                                      /* 0x026A38 moveq #$0, d7 */
L_026A3A:
    push_long(m, r, r->a[4]);                                          /* 0x026A3A movem.l d6-d7/a4, -(a7) */
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[6]);
    r->d[0] = rd32(m, r->a[6] - 0x20u);                                /* 0x026A3E move.l -$20(a6), d0 */
    r->d[0] -= 0x0000000Bu;                                            /* 0x026A42 subi.l #$b, d0 */
    wr32(m, r->a[6] - 0x20u, r->d[0]);                                 /* 0x026A48 move.l d0, -$20(a6) */
    wr32(m, r->a[6] - 0x24u, rd32(m, r->a[6] - 0x24u) + r->d[0]);      /* 0x026A4C add.l d0, -$24(a6) */
    r->d[1] = r->d[0];                                                 /* 0x026A50 move.l d0, d1 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 1);                       /* 0x026A52 asr.l #$1, d1 */
    r->d[0] += r->d[1];                                                /* 0x026A54 add.l d1, d0 */
    wr32(m, a5 - 0x7EECu, rd32(m, a5 - 0x7EECu) + r->d[0]);            /* 0x026A56 add.l d0, -$7eec(a5) */
    r->d[0] = rd32(m, r->a[6] - 0x28u);                                /* 0x026A5A move.l -$28(a6), d0 */
    r->d[0] -= 0x00000138u;                                            /* 0x026A5E subi.l #$138, d0 */
    r->d[1] = 0xFFFC0000u;                                             /* 0x026A64 move.l #$fffc0000, d1 */
    if ((int32_t)r->d[0] >= (int32_t)r->d[1]) goto L_026A70;           /* 0x026A6A..0x026A6C cmp.l d1, d0 ; bge.b $26a70 */
    r->d[0] = r->d[1];                                                 /* 0x026A6E move.l d1, d0 */
L_026A70:
    wr32(m, r->a[6] - 0x28u, r->d[0]);                                 /* 0x026A70 move.l d0, -$28(a6) */
    wr32(m, r->a[6] - 0x2Cu, rd32(m, r->a[6] - 0x2Cu) + r->d[0]);      /* 0x026A74..0x026A78 add.l d0, -$2c(a6) ; bpl.b $26a7e */
    if ((int32_t)rd32(m, r->a[6] - 0x2Cu) >= 0) goto L_026A7E;
    wr32(m, r->a[6] - 0x2Cu, 0u);                                      /* 0x026A7A clr.l -$2c(a6) */
L_026A7E:
    r->d[0] = rd32(m, r->a[6] - 0x30u);                                /* 0x026A7E move.l -$30(a6), d0 */
    r->d[0] += 0x00004800u;                                            /* 0x026A82 addi.l #$4800, d0 */
    if (r->d[0] < 0x00020000u) goto L_026A96;                          /* 0x026A88..0x026A8E cmpi.l #$20000, d0 ; bcs.b $26a96 */
    r->d[0] -= 0x00020000u;                                            /* 0x026A90 subi.l #$20000, d0 */
L_026A96:
    wr32(m, r->a[6] - 0x30u, r->d[0]);                                 /* 0x026A96 move.l d0, -$30(a6) */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x026A9A swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x14ADu)); /* 0x026A9C addi.w #$14ad, d0 */
    r->d[2] = set_word(r->d[2], 0x00A0u);                              /* 0x026AA0 move.w #$a0, d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[6] - 0x24u));             /* 0x026AA4 move.w -$24(a6), d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0010u)); /* 0x026AA8 addi.w #$10, d3 */
    r->d[4] = 0x00010000u;                                             /* 0x026AAC move.l #$10000, d4 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[6] - 0x2Cu));             /* 0x026AB2 move.w -$2c(a6), d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0100u)); /* 0x026AB6 addi.w #$100, d7 */
    {                                                                  /* 0x026ABA divs.w d7, d4 */
        const int32_t n = (int32_t)r->d[4], q = n / (int16_t)r->d[7];
        if (q == (int16_t)q) r->d[4] = ((uint32_t)(n % (int16_t)r->d[7]) << 16) | (uint16_t)q;
    }
    r->d[4] = set_word(r->d[4], (uint16_t)(0u - (uint16_t)r->d[4]));   /* 0x026ABC neg.w d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + 0x0100u)); /* 0x026ABE addi.w #$100, d4 */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[4]);                    /* 0x026AC2 move.w d4, d7 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] << 8));   /* 0x026AC4 lsl.w #$8, d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)r->d[7];              /* 0x026AC6 move.b d7, d4 */
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                       /* 0x026AC8 swap d4 */
    r->d[4] = set_word(r->d[4], 0x0200u);                              /* 0x026ACA move.w #$200, d4 */
    r->d[5] = set_word(r->d[5], 0x0320u);                              /* 0x026ACE move.w #$320, d5 */
    push_long(m, r, 0x00026AD8u);                                      /* 0x026AD2 jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) return -1;
    wr16(m, a5 - 0x7ECCu, (uint16_t)(rd16(m, a5 - 0x7ECCu) - 0x000Bu)); /* 0x026AD8 subi.w #$b, -$7ecc(a5) */
    if ((int8_t)rd8(m, r->a[6] - 0xCu) >= 0) goto L_026AEC;            /* 0x026ADE..0x026AE2 tst.b -$c(a6) ; bpl.b $26aec */
    wr32(m, r->a[6] - 0x10u, rd32(m, r->a[6] - 0x10u) - 0x00002C00u);  /* 0x026AE4 subi.l #$2c00, -$10(a6) */
L_026AEC:
    r->d[0] = set_word(r->d[0], 0x14B2u);                              /* 0x026AEC move.w #$14b2, d0 */
    r->d[7] = rd32(m, r->a[7] + 0x4u);                                 /* 0x026AF0 move.l $4(a7), d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] & 0x000Fu)); /* 0x026AF4 andi.w #$f, d7 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, 0x0002696Cu + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u); /* 0x026AF8 move.b $fe72(a16, d7.w * 2), d2 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | rd8(m, 0x0002696Du + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u); /* 0x026AFE move.b $fe6d(a16, d7.w * 2), d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)(int16_t)(int8_t)r->d[2]);   /* 0x026B04 ext.w d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)(int16_t)(int8_t)r->d[3]);   /* 0x026B06 ext.w d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x00F0u)); /* 0x026B08 addi.w #$f0, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, r->a[6] - 0x10u))); /* 0x026B0C add.w -$10(a6), d3 */
    r->d[4] = 0x0000FF00u;                                             /* 0x026B10 move.l #$ff00, d4 */
    r->d[5] = set_word(r->d[5], 0x03B0u);                              /* 0x026B16 move.w #$3b0, d5 */
    push_long(m, r, 0x00026B20u);                                      /* 0x026B1A jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) return -1;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x026B20 movem.l (a7)+, d6-d7/a4 */
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[4] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0001u)); /* 0x026B24 addq.w #$1, d7 */
    if ((uint16_t)r->d[7] < (uint16_t)r->d[6]) goto L_026B70;          /* 0x026B26..0x026B28 cmp.w d6, d7 ; bcs.b $26b70 */
    r->d[7] = set_word(r->d[7], 0u);                                   /* 0x026B2A clr.w d7 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4]));                     /* 0x026B2C..0x026B2E move.w (a4)+, d6 ; bmi.w $26bb2 */
    r->a[4] += 2u;
    if ((int16_t)r->d[6] < 0) goto L_026BB2;
    r->d[0] = 0x1Fu;                                                   /* 0x026B32 moveq #$1f, d0 */
    r->d[7] = (uint32_t)(r->d[7] ^ (1u << (r->d[0] & 31u)));           /* 0x026B34 bchg.b d0, d7 */
    if ((int32_t)r->d[7] >= 0) goto L_026B58;                          /* 0x026B36..0x026B38 tst.l d7 ; bpl.b $26b58 */
    wr16(m, a5 + 0x40E4u, 0x5002u);                                    /* 0x026B3A move.w #$5002, $40e4(a5) */
    wr16(m, a5 + 0x40E8u, 0x7006u);                                    /* 0x026B40 move.w #$7006, $40e8(a5) */
    wr16(m, a5 + 0x40EAu, 0x7008u);                                    /* 0x026B46 move.w #$7008, $40ea(a5) */
    wr16(m, a5 + 0x40E2u, 0x9990u);                                    /* 0x026B4C move.w #$9990, $40e2(a5) */
    wr8(m, r->a[6] - 0xCu, 0xFFu);                                     /* 0x026B52 st.b -$c(a6) */
    goto L_026B70;                                                     /* 0x026B56 bra.b $26b70 */
L_026B58:
    wr16(m, a5 + 0x40E4u, 0x7002u);                                    /* 0x026B58 move.w #$7002, $40e4(a5) */
    wr16(m, a5 + 0x40E8u, 0x5006u);                                    /* 0x026B5E move.w #$5006, $40e8(a5) */
    wr16(m, a5 + 0x40EAu, 0x5008u);                                    /* 0x026B64 move.w #$5008, $40ea(a5) */
    wr16(m, a5 + 0x40E2u, 0x9099u);                                    /* 0x026B6A move.w #$9099, $40e2(a5) */
L_026B70:
    push_word(m, r, 0x0001u);                                          /* 0x026B70 move.w #$1, -(a7) */
    push_long(m, r, 0x00026B78u);                                      /* 0x026B74 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_026B78:
    r->a[7] += 2u;                                                     /* 0x026B78 addq.l #$2, a7 */
    goto L_026A3A;                                                     /* 0x026B7A bra.w $26a3a */
L_026BB2:
    /* DATA 0x026B7E-0x026BB1: step lengths in frames, FFFF-terminated, read at 0x026A36/0x026B2C */
    r->a[7] = r->a[6];                                                 /* 0x026BB2 unlk a6 */
    r->a[6] = rd32(m, r->a[7]); r->a[7] += 4u;
L_026BB4:
    wr16(m, a5 + 0x40E4u, 0x5002u);                                    /* 0x026BB4 move.w #$5002, $40e4(a5) */
    wr16(m, a5 + 0x40E6u, 0x5005u);                                    /* 0x026BBA move.w #$5005, $40e6(a5) */
    wr16(m, a5 + 0x40E8u, 0x5008u);                                    /* 0x026BC0 move.w #$5008, $40e8(a5) */
    wr16(m, a5 + 0x40EAu, 0x5006u);                                    /* 0x026BC6 move.w #$5006, $40ea(a5) */
    wr16(m, a5 + 0x40E2u, 0x0000u);                                    /* 0x026BCC move.w #$0, $40e2(a5) */
    push_long(m, r, 0x00026BD6u);                                      /* 0x026BD2 jsr $260aa(pc) */
    if (Kk_0260AA(m, r) < 0) return -1;
    push_long(m, r, 0x00026BDAu);                                      /* 0x026BD6 jsr $260c6(pc) */
    if (Kk_0260C6(m, r) < 0) return -1;
    push_long(m, r, 0x00026BDEu);                                      /* 0x026BDA jsr $260ea(pc) */
    if (Kk_0260EA(m, r) < 0) return -1;
    push_long(m, r, 0x00026BE2u);                                      /* 0x026BDE jsr $26106(pc) */
    if (Kk_026106(m, r) < 0) return -1;
    push_word(m, r, 0x0002u);                                          /* 0x026BE2 move.w #$2, -(a7) */
    push_long(m, r, 0x00026BEAu);                                      /* 0x026BE6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_026BEA:
    r->a[7] += 2u;                                                     /* 0x026BEA addq.l #$2, a7 */
    r->d[0] = 0xC4E60001u;                                             /* 0x026BEC move.l #$c4e60001, d0 */
    r->a[0] = 0x00611080u;                                             /* 0x026BF2 lea.l $611080.l, a0 */
    r->d[1] = set_word(r->d[1], 0x01BFu);                              /* 0x026BF8 move.w #$1bf, d1 */
L_026BFC:
    wr32(m, r->a[0], r->d[0]);                                         /* 0x026BFC move.l d0, (a0)+ */
    r->a[0] += 4u;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));             /* 0x026BFE dbra d1, $26bfc */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_026BFC;
    r->d[0] = 0x0E60001Fu;                                             /* 0x026C02 move.l #$e60001f, d0 */
    r->a[0] = 0x000288E0u;                                             /* 0x026C08 lea.l $288e0(pc), a0 */
    push_long(m, r, 0x00026C10u);                                      /* 0x026C0C jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) return -1;
    r->d[0] = 0x0E40001Fu;                                             /* 0x026C10 move.l #$e40001f, d0 */
    r->a[0] = 0x000288E0u;                                             /* 0x026C16 lea.l $288e0(pc), a0 */
    push_long(m, r, 0x00026C1Eu);                                      /* 0x026C1A jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) return -1;
    wr16(m, a5 + 0x40E6u, 0x7004u);                                    /* 0x026C1E move.w #$7004, $40e6(a5) */
    push_word(m, r, 0x0002u);                                          /* 0x026C24 move.w #$2, -(a7) */
    push_long(m, r, 0x00026C2Cu);                                      /* 0x026C28 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_026C2C:
    r->a[7] += 2u;                                                     /* 0x026C2C addq.l #$2, a7 */
    r->d[0] = 0x8E60001Fu;                                             /* 0x026C2E move.l #$8e60001f, d0 */
    r->d[1] = 0x10100010u;                                             /* 0x026C34 move.l #$10100010, d1 */
    push_long(m, r, 0x00026C3Eu);                                      /* 0x026C3A jsr $28aa.w */
    if (Kk_0028AA(m, r) < 0) return -1;
    r->d[0] = 0x0E40001Fu;                                             /* 0x026C3E move.l #$e40001f, d0 */
    r->d[1] = 0x180B0010u;                                             /* 0x026C44 move.l #$180b0010, d1 */
    r->a[0] = 0x00028A82u;                                             /* 0x026C4A lea.l $28a82(pc), a0 */
    push_long(m, r, 0x00026C52u);                                      /* 0x026C4E jsr $28aa.w */
    if (Kk_0028AA(m, r) < 0) return -1;
    r->a[0] = 0x00612000u;                                             /* 0x026C52 lea.l $612000.l, a0 */
    r->d[1] = 0x00001000u;                                             /* 0x026C58 move.l #$1000, d1 */
    push_long(m, r, 0x00026C62u);                                      /* 0x026C5E jsr $1fc4.w */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x00613000u;                                             /* 0x026C62 lea.l $613000.l, a0 */
    r->d[1] = 0x00001000u;                                             /* 0x026C68 move.l #$1000, d1 */
    push_long(m, r, 0x00026C72u);                                      /* 0x026C6E jsr $1fc4.w */
    if (Kk_001FC4(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x026C72 move.w #$1, -(a7) */
    push_long(m, r, 0x00026C7Au);                                      /* 0x026C76 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_026C7A:
    r->a[7] += 2u;                                                     /* 0x026C7A addq.l #$2, a7 */
    r->d[0] = 0x1200001Fu;                                             /* 0x026C7C move.l #$1200001f, d0 */
    r->a[0] = 0x00028A82u;                                             /* 0x026C82 lea.l $28a82(pc), a0 */
    push_long(m, r, 0x00026C8Au);                                      /* 0x026C86 jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) return -1;
    r->d[0] = 0x1220001Fu;                                             /* 0x026C8A move.l #$1220001f, d0 */
    r->a[0] = 0x00029042u;                                             /* 0x026C90 lea.l $29042(pc), a0 */
    push_long(m, r, 0x00026C98u);                                      /* 0x026C94 jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) return -1;
    if (rd16(m, 0x001FFFFEu) == 0x0002u) goto L_026CC0;                /* 0x026C98..0x026CA0 cmpi.w #$2, $1ffffe.l ; beq.w $26cc0 */
    push_word(m, r, 0xC4E4u);                                          /* 0x026CA4 move.w #$c4e4, -(a7) */
    push_long(m, r, 0x006125B4u);                                      /* 0x026CA8 pea.l $6125b4.l */
    push_long(m, r, 0x0010ACCAu);                                      /* 0x026CAE pea.l $10acca.l */
    push_long(m, r, 0x00026CB8u);                                      /* 0x026CB4 jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) return -1;
    r->a[7] += 0xAu;                                                   /* 0x026CB8 adda.l #$a, a7 */
    goto L_026CDA;                                                     /* 0x026CBE bra.b $26cda */
L_026CC0:
    push_word(m, r, 0xC4E4u);                                          /* 0x026CC0 move.w #$c4e4, -(a7) */
    push_long(m, r, 0x00612530u);                                      /* 0x026CC4 pea.l $612530.l */
    push_long(m, r, 0x0010AF1Au);                                      /* 0x026CCA pea.l $10af1a.l */
    push_long(m, r, 0x00026CD4u);                                      /* 0x026CD0 jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) return -1;
    r->a[7] += 0xAu;                                                   /* 0x026CD4 adda.l #$a, a7 */
L_026CDA:
    push_long(m, r, r->a[6]);                                          /* 0x026CDA link.w a6, #$ffe0 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x20u;
    r->d[0] = 0u;                                                      /* 0x026CDE moveq #$0, d0 */
    wr32(m, r->a[6] - 0x1Cu, r->d[0]);                                 /* 0x026CE0 move.l d0, -$1c(a6) */
    wr32(m, r->a[6] - 0x18u, r->d[0]);                                 /* 0x026CE4 move.l d0, -$18(a6) */
    wr32(m, r->a[6] - 0x20u, 0x00FF0000u);                             /* 0x026CE8 move.l #$ff0000, -$20(a6) */
    r->d[2] = 2u;                                                      /* 0x026CF0 moveq #$2, d2 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x026CF2 swap d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[6] - 0x20u));             /* 0x026CF4 move.w -$20(a6), d2 */
    r->d[0] = set_word(r->d[0], 0x00A0u);                              /* 0x026CF8 move.w #$a0, d0 */
    r->d[1] = set_word(r->d[1], 0x0070u);                              /* 0x026CFC move.w #$70, d1 */
    push_long(m, r, 0x00026D06u);                                      /* 0x026D00 jsr $29e20.l */
    if (Kk_029E20(m, r) < 0) return -1;
    if (rd16(m, 0x001FFFFEu) != 0x0002u) goto L_026D1C;                /* 0x026D06..0x026D0E cmpi.w #$2, $1ffffe.l ; bne.b $26d1c */
L_026D10:
    r->d[0] += 0x00080000u;                                            /* 0x026D10 addi.l #$80000, d0 */
    r->d[1] += 0x00080000u;                                            /* 0x026D16 addi.l #$80000, d1 */
L_026D1C:
    wr32(m, a5 - 0x7EC4u, r->d[0]);                                    /* 0x026D1C move.l d0, -$7ec4(a5) */
    wr32(m, a5 - 0x7ECCu, r->d[1]);                                    /* 0x026D20 move.l d1, -$7ecc(a5) */
    wr8(m, a5 + 0x40CCu, (uint8_t)r->d[2]);                            /* 0x026D24 move.b d2, $40cc(a5) */
    wr8(m, a5 + 0x40CDu, (uint8_t)r->d[3]);                            /* 0x026D28 move.b d3, $40cd(a5) */
    push_word(m, r, 0x0001u);                                          /* 0x026D2C move.w #$1, -(a7) */
    push_long(m, r, 0x00026D34u);                                      /* 0x026D30 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_026D34:
    r->a[7] += 2u;                                                     /* 0x026D34 addq.l #$2, a7 */
    wr16(m, a5 + 0x40E8u, 0x7008u);                                    /* 0x026D36 move.w #$7008, $40e8(a5) */
    wr16(m, a5 + 0x40E2u, 0x7777u);                                    /* 0x026D3C move.w #$7777, $40e2(a5) */
    push_word(m, r, 0x0001u);                                          /* 0x026D42 move.w #$1, -(a7) */
    push_long(m, r, 0x00026D4Au);                                      /* 0x026D46 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_026D4A:
    r->a[7] += 2u;                                                     /* 0x026D4A addq.l #$2, a7 */
    if (rd16(m, 0x001FFFFEu) == 0x0002u) goto L_026EEC;                /* 0x026D4C..0x026D54 cmpi.w #$2, $1ffffe.l ; beq.w $26eec */
    wr16(m, r->a[6] - 0xCu, 0u);                                       /* 0x026D58 clr.w -$c(a6) */
    wr32(m, r->a[6] - 0x14u, 0u);                                      /* 0x026D5C clr.l -$14(a6) */
    wr32(m, r->a[6] - 0x10u, 0x00010000u);                             /* 0x026D60 move.l #$10000, -$10(a6) */
L_026D68:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0xCu));              /* 0x026D68..0x026D6C move.w -$c(a6), d0 ; beq.b $26d80 */
    if ((uint16_t)r->d[0] == 0u) goto L_026D80;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x026D6E addq.w #$1, d0 */
    if ((uint16_t)r->d[0] > 0x0030u) goto L_026FE8;                    /* 0x026D70..0x026D74 cmpi.w #$30, d0 ; bhi.w $26fe8 */
    wr16(m, r->a[6] - 0xCu, (uint16_t)r->d[0]);                        /* 0x026D78 move.w d0, -$c(a6) */
    goto L_026DDC;                                                     /* 0x026D7C bra.w $26ddc */
L_026D80:
    if (rd32(m, r->a[6] - 0x20u) != 0u) goto L_026DB6;                 /* 0x026D80..0x026D84 tst.l -$20(a6) ; bne.b $26db6 */
    if (rd32(m, r->a[6] - 0x10u) != 0x00004000u) goto L_026D9C;        /* 0x026D86..0x026D8E cmpi.l #$4000, -$10(a6) ; bne.b $26d9c */
    if (rd16(m, r->a[6] - 0x14u) != 0u) goto L_026D9C;                 /* 0x026D90..0x026D94 tst.w -$14(a6) ; bne.b $26d9c */
    wr16(m, r->a[6] - 0xCu, 0x0001u);                                  /* 0x026D96 move.w #$1, -$c(a6) */
L_026D9C:
    r->d[0] = rd32(m, r->a[6] - 0x10u);                                /* 0x026D9C move.l -$10(a6), d0 */
    r->d[0] -= 0x000000F0u;                                            /* 0x026DA0 subi.l #$f0, d0 */
    if ((int32_t)r->d[0] >= 16384) goto L_026DCE;                      /* 0x026DA6..0x026DAC cmpi.l #$4000, d0 ; bge.b $26dce */
    r->d[0] = 0x00004000u;                                             /* 0x026DAE move.l #$4000, d0 */
    goto L_026DCE;                                                     /* 0x026DB4 bra.b $26dce */
L_026DB6:
    r->d[0] = rd32(m, r->a[6] - 0x10u);                                /* 0x026DB6 move.l -$10(a6), d0 */
    r->d[0] -= 0x00000380u;                                            /* 0x026DBA subi.l #$380, d0 */
    if ((int32_t)r->d[0] >= 32768) goto L_026DCE;                      /* 0x026DC0..0x026DC6 cmpi.l #$8000, d0 ; bge.b $26dce */
    r->d[0] = 0x00008000u;                                             /* 0x026DC8 move.l #$8000, d0 */
L_026DCE:
    wr32(m, r->a[6] - 0x10u, r->d[0]);                                 /* 0x026DCE move.l d0, -$10(a6) */
    wr32(m, r->a[6] - 0x14u, rd32(m, r->a[6] - 0x14u) + r->d[0]);      /* 0x026DD2 add.l d0, -$14(a6) */
    wr16(m, r->a[6] - 0x14u, (uint16_t)(rd16(m, r->a[6] - 0x14u) & 0x000Fu)); /* 0x026DD6 andi.w #$f, -$14(a6) */
L_026DDC:
    push_word(m, r, 0xC4E4u);                                          /* 0x026DDC move.w #$c4e4, -(a7) */
    push_long(m, r, 0x006125B4u);                                      /* 0x026DE0 pea.l $6125b4.l */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x14u));             /* 0x026DE6 move.w -$14(a6), d0 */
    push_long(m, r, rd32(m, 0x00026EACu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u)); /* 0x026DEA move.l $c0(a16, d0.w * 4), -(a7) */
    ;                                                                  /* 0x026DF0 nop  */
    push_long(m, r, 0x00026DF6u);                                      /* 0x026DF2 jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) return -1;
    r->a[7] += 0xAu;                                                   /* 0x026DF6 adda.l #$a, a7 */
    r->d[2] = 2u;                                                      /* 0x026DFC moveq #$2, d2 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x026DFE swap d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[6] - 0x20u));             /* 0x026E00 move.w -$20(a6), d2 */
    r->d[0] = set_word(r->d[0], 0x00A0u);                              /* 0x026E04 move.w #$a0, d0 */
    r->d[1] = set_word(r->d[1], 0x0070u);                              /* 0x026E08 move.w #$70, d1 */
    push_long(m, r, 0x00026E12u);                                      /* 0x026E0C jsr $29e20.l */
    if (Kk_029E20(m, r) < 0) return -1;
    r->d[0] += rd32(m, r->a[6] - 0x1Cu);                               /* 0x026E12 add.l -$1c(a6), d0 */
    r->d[1] += rd32(m, r->a[6] - 0x18u);                               /* 0x026E16 add.l -$18(a6), d1 */
    wr32(m, a5 - 0x7EC4u, r->d[0]);                                    /* 0x026E1A move.l d0, -$7ec4(a5) */
    wr32(m, a5 - 0x7ECCu, r->d[1]);                                    /* 0x026E1E move.l d1, -$7ecc(a5) */
    wr8(m, a5 + 0x40CCu, (uint8_t)r->d[2]);                            /* 0x026E22 move.b d2, $40cc(a5) */
    wr8(m, a5 + 0x40CDu, (uint8_t)r->d[3]);                            /* 0x026E26 move.b d3, $40cd(a5) */
    push_word(m, r, 0x0001u);                                          /* 0x026E2A move.w #$1, -(a7) */
    push_long(m, r, 0x00026E32u);                                      /* 0x026E2E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_026E32:
    r->a[7] += 2u;                                                     /* 0x026E32 addq.l #$2, a7 */
    r->d[0] = 0xFFEC0000u;                                             /* 0x026E34 move.l #$ffec0000, d0 */
    r->d[0] -= rd32(m, r->a[6] - 0x20u);                               /* 0x026E3A sub.l -$20(a6), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);                       /* 0x026E3E asr.l #$5, d0 */
    if ((int32_t)r->d[0] < -327680) goto L_026E62;                     /* 0x026E40..0x026E46 cmpi.l #$fffb0000, d0 ; blt.b $26e62 */
    if ((int32_t)r->d[0] <= -40960) goto L_026E56;                     /* 0x026E48..0x026E4E cmpi.l #$ffff6000, d0 ; ble.b $26e56 */
    r->d[0] = 0xFFFF6000u;                                             /* 0x026E50 move.l #$ffff6000, d0 */
L_026E56:
    wr32(m, r->a[6] - 0x20u, rd32(m, r->a[6] - 0x20u) + r->d[0]);      /* 0x026E56..0x026E5A add.l d0, -$20(a6) ; bpl.b $26e6a */
    if ((int32_t)rd32(m, r->a[6] - 0x20u) >= 0) goto L_026E6A;
    wr32(m, r->a[6] - 0x20u, 0u);                                      /* 0x026E5C clr.l -$20(a6) */
    goto L_026E6A;                                                     /* 0x026E60 bra.b $26e6a */
L_026E62:
    wr32(m, r->a[6] - 0x20u, rd32(m, r->a[6] - 0x20u) - 0x00050000u);  /* 0x026E62 subi.l #$50000, -$20(a6) */
L_026E6A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x20u));             /* 0x026E6A move.w -$20(a6), d0 */
    if ((uint16_t)r->d[0] >= 0x00CCu) goto L_026EA8;                   /* 0x026E6E..0x026E72 cmpi.w #$cc, d0 ; bcc.b $26ea8 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                    /* 0x026E74 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 2));   /* 0x026E76 lsr.w #$2, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x026E78 add.w d1, d0 */
    push_long(m, r, 0x00026E80u);                                      /* 0x026E7A jsr $2a182.l */
    if (Kk_02A182(m, r) < 0) return -1;
    r->d[0] = (uint32_t)((int32_t)448 * (int32_t)(int16_t)r->d[0]);    /* 0x026E80 muls.w #$1c0, d0 */
    r->d[0] = (uint32_t)(0u - r->d[0]);                                /* 0x026E84 neg.l d0 */
    r->d[0] += 0x00700000u;                                            /* 0x026E86 addi.l #$700000, d0 */
    r->d[0] = (uint32_t)(0u - r->d[0]);                                /* 0x026E8C neg.l d0 */
    wr32(m, r->a[6] - 0x1Cu, r->d[0]);                                 /* 0x026E8E move.l d0, -$1c(a6) */
    wr32(m, r->a[6] - 0x1Cu, rd32(m, r->a[6] - 0x1Cu) - 0x00008000u);  /* 0x026E92 subi.l #$8000, -$1c(a6) */
    r->d[0] += r->d[0];                                                /* 0x026E9A add.l d0, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] / 7);                        /* 0x026E9C divs.l #$7, d0 */
    wr32(m, r->a[6] - 0x18u, r->d[0]);                                 /* 0x026EA4 move.l d0, -$18(a6) */
L_026EA8:
    goto L_026D68;                                                     /* 0x026EA8 bra.w $26d68 */
L_026EEC:
    /* DATA 0x026EAC-0x026EEB: 16 string pointers, read at 0x026DEA */
    wr16(m, r->a[6] - 0xCu, 0u);                                       /* 0x026EEC clr.w -$c(a6) */
    wr32(m, r->a[6] - 0x14u, 0u);                                      /* 0x026EF0 clr.l -$14(a6) */
    wr32(m, r->a[6] - 0x10u, 0x00010000u);                             /* 0x026EF4 move.l #$10000, -$10(a6) */
L_026EFC:
    r->d[2] = 2u;                                                      /* 0x026EFC moveq #$2, d2 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x026EFE swap d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[6] - 0x20u));             /* 0x026F00 move.w -$20(a6), d2 */
    r->d[0] = set_word(r->d[0], 0x00A0u);                              /* 0x026F04 move.w #$a0, d0 */
    r->d[1] = set_word(r->d[1], 0x0070u);                              /* 0x026F08 move.w #$70, d1 */
    push_long(m, r, 0x00026F12u);                                      /* 0x026F0C jsr $29e20.l */
    if (Kk_029E20(m, r) < 0) return -1;
    r->d[0] += rd32(m, r->a[6] - 0x1Cu);                               /* 0x026F12 add.l -$1c(a6), d0 */
    r->d[1] += rd32(m, r->a[6] - 0x18u);                               /* 0x026F16 add.l -$18(a6), d1 */
    r->d[0] += 0x00080000u;                                            /* 0x026F1A addi.l #$80000, d0 */
    r->d[1] += 0x00080000u;                                            /* 0x026F20 addi.l #$80000, d1 */
    wr32(m, a5 - 0x7EC4u, r->d[0]);                                    /* 0x026F26 move.l d0, -$7ec4(a5) */
    wr32(m, a5 - 0x7ECCu, r->d[1]);                                    /* 0x026F2A move.l d1, -$7ecc(a5) */
    wr8(m, a5 + 0x40CCu, (uint8_t)r->d[2]);                            /* 0x026F2E move.b d2, $40cc(a5) */
    wr8(m, a5 + 0x40CDu, (uint8_t)r->d[3]);                            /* 0x026F32 move.b d3, $40cd(a5) */
    push_word(m, r, 0x0001u);                                          /* 0x026F36 move.w #$1, -(a7) */
    push_long(m, r, 0x00026F3Eu);                                      /* 0x026F3A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_026F3E:
    r->a[7] += 2u;                                                     /* 0x026F3E addq.l #$2, a7 */
    r->d[4] = 0xFFFA0000u;                                             /* 0x026F40 move.l #$fffa0000, d4 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x30C0u);          /* 0x026F46 move.b $30c0(a5), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x03u); /* 0x026F4A..0x026F4E andi.b #$3, d0 ; bne.b $26f56 */
    if ((uint8_t)r->d[0] != 0u) goto L_026F56;
    r->d[4] = 0xFFFC0000u;                                             /* 0x026F50 move.l #$fffc0000, d4 */
L_026F56:
    r->d[0] = 0xFFEC0000u;                                             /* 0x026F56 move.l #$ffec0000, d0 */
    r->d[0] -= rd32(m, r->a[6] - 0x20u);                               /* 0x026F5C sub.l -$20(a6), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);                       /* 0x026F60 asr.l #$5, d0 */
    if ((int32_t)r->d[0] < (int32_t)r->d[4]) goto L_026FA4;            /* 0x026F62..0x026F64 cmp.l d4, d0 ; blt.b $26fa4 */
    if ((int32_t)r->d[0] <= -40960) goto L_026F74;                     /* 0x026F66..0x026F6C cmpi.l #$ffff6000, d0 ; ble.b $26f74 */
    r->d[0] = 0xFFFF6000u;                                             /* 0x026F6E move.l #$ffff6000, d0 */
L_026F74:
    wr32(m, r->a[6] - 0x20u, rd32(m, r->a[6] - 0x20u) + r->d[0]);      /* 0x026F74..0x026F78 add.l d0, -$20(a6) ; bpl.b $26fa8 */
    if ((int32_t)rd32(m, r->a[6] - 0x20u) >= 0) goto L_026FA8;
    wr32(m, r->a[6] - 0x20u, 0u);                                      /* 0x026F7A clr.l -$20(a6) */
    wr16(m, r->a[6] - 0xCu, (uint16_t)(rd16(m, r->a[6] - 0xCu) + 0x0001u)); /* 0x026F7E addq.w #$1, -$c(a6) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x30C0u);          /* 0x026F82 move.b $30c0(a5), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x03u); /* 0x026F86..0x026F8A andi.b #$3, d0 ; bne.b $26f98 */
    if ((uint8_t)r->d[0] != 0u) goto L_026F98;
    if (rd16(m, r->a[6] - 0xCu) > 0x0068u) goto L_026FE8;              /* 0x026F8C..0x026F92 cmpi.w #$68, -$c(a6) ; bhi.w $26fe8 */
    goto L_026FA8;                                                     /* 0x026F96 bra.b $26fa8 */
L_026F98:
    if (rd16(m, r->a[6] - 0xCu) > 0x0014u) goto L_026FE8;              /* 0x026F98..0x026F9E cmpi.w #$14, -$c(a6) ; bhi.w $26fe8 */
    goto L_026FA8;                                                     /* 0x026FA2 bra.b $26fa8 */
L_026FA4:
    wr32(m, r->a[6] - 0x20u, rd32(m, r->a[6] - 0x20u) + r->d[4]);      /* 0x026FA4 add.l d4, -$20(a6) */
L_026FA8:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x20u));             /* 0x026FA8 move.w -$20(a6), d0 */
    if ((uint16_t)r->d[0] >= 0x00CCu) goto L_026FE4;                   /* 0x026FAC..0x026FB0 cmpi.w #$cc, d0 ; bcc.b $26fe4 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                    /* 0x026FB2 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 2));   /* 0x026FB4 lsr.w #$2, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x026FB6 add.w d1, d0 */
    push_long(m, r, 0x00026FBEu);                                      /* 0x026FB8 jsr $2a182.l */
    if (Kk_02A182(m, r) < 0) return -1;
    r->d[0] = (uint32_t)((int32_t)544 * (int32_t)(int16_t)r->d[0]);    /* 0x026FBE muls.w #$220, d0 */
    r->d[0] = (uint32_t)(0u - r->d[0]);                                /* 0x026FC2 neg.l d0 */
    r->d[0] += 0x00880000u;                                            /* 0x026FC4 addi.l #$880000, d0 */
    r->d[0] = (uint32_t)(0u - r->d[0]);                                /* 0x026FCA neg.l d0 */
    wr32(m, r->a[6] - 0x1Cu, r->d[0]);                                 /* 0x026FCC move.l d0, -$1c(a6) */
    wr32(m, r->a[6] - 0x1Cu, rd32(m, r->a[6] - 0x1Cu) - 0x00008000u);  /* 0x026FD0 subi.l #$8000, -$1c(a6) */
    r->d[0] = (uint32_t)((int32_t)r->d[0] / 3);                        /* 0x026FD8 divs.l #$3, d0 */
    wr32(m, r->a[6] - 0x18u, r->d[0]);                                 /* 0x026FE0 move.l d0, -$18(a6) */
L_026FE4:
    goto L_026EFC;                                                     /* 0x026FE4 bra.w $26efc */
L_026FE8:
    r->a[7] = r->a[6];                                                 /* 0x026FE8 unlk a6 */
    r->a[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    wr16(m, a5 + 0x40E6u, 0x5004u);                                    /* 0x026FEA move.w #$5004, $40e6(a5) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x30C0u);          /* 0x026FF0 move.b $30c0(a5), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x03u); /* 0x026FF4..0x026FF8 andi.b #$3, d0 ; bne.b $27006 */
    if ((uint8_t)r->d[0] != 0u) goto L_027006;
    push_word(m, r, 0x00F0u);                                          /* 0x026FFA move.w #$f0, -(a7) */
    push_long(m, r, 0x00027004u);                                      /* 0x026FFE jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x027004 addq.l #$2, a7 */
L_027006:
    r->d[7] = 0xBu;                                                    /* 0x027006 moveq #$b, d7 */
    if (rd16(m, 0x001FFFFEu) != 0x0002u) goto L_027014;                /* 0x027008..0x027010 cmpi.w #$2, $1ffffe.l ; bne.b $27014 */
L_027012:
    r->d[7] = 0xCu;                                                    /* 0x027012 moveq #$c, d7 */
L_027014:
    r->d[0] = r->d[7];                                                 /* 0x027014 move.l d7, d0 */
    r->d[0] &= 0x000000FFu;                                            /* 0x027016 andi.l #$ff, d0 */
    r->d[0] = (uint32_t)((r->d[0] >> 8) | (r->d[0] << 24));            /* 0x02701C ror.l #$8, d0 */
    r->d[0] += 0x000283BCu;                                            /* 0x02701E addi.l #$283bc, d0 */
    push_long(m, r, r->d[0]);                                          /* 0x027024 move.l d0, -(a7) */
    push_word(m, r, 0x003Au);                                          /* 0x027026 move.w #$3a, -(a7) */
    push_long(m, r, 0x0002702Eu);                                      /* 0x02702A jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x02702E addq.l #$6, a7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x027030 dbra d7, $27014 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_027014;
    if (rd16(m, 0x001FFFFEu) == 0x0002u) goto L_02704E;                /* 0x027034..0x02703C cmpi.w #$2, $1ffffe.l ; beq.b $2704e */
    wr32(m, a5 - 0x7EB4u, 0u);                                         /* 0x02703E clr.l -$7eb4(a5) */
    wr16(m, a5 - 0x7EBCu, 0x0011u);                                    /* 0x027042 move.w #$11, -$7ebc(a5) */
    wr16(m, a5 - 0x7EBAu, 0u);                                         /* 0x027048 clr.w -$7eba(a5) */
    goto L_027062;                                                     /* 0x02704C bra.b $27062 */
L_02704E:
    wr16(m, a5 - 0x7EB4u, 0xFFF4u);                                    /* 0x02704E move.w #$fff4, -$7eb4(a5) */
    wr16(m, a5 - 0x7EBCu, 0x0006u);                                    /* 0x027054 move.w #$6, -$7ebc(a5) */
    wr16(m, a5 - 0x7EB2u, 0u);                                         /* 0x02705A clr.w -$7eb2(a5) */
    wr16(m, a5 - 0x7EBAu, 0u);                                         /* 0x02705E clr.w -$7eba(a5) */
L_027062:
    r->d[0] = 0x0EA0001Fu;                                             /* 0x027062 move.l #$ea0001f, d0 */
    push_long(m, r, 0x0002706Cu);                                      /* 0x027068 jsr $2812.w */
    if (Kk_002812(m, r) < 0) return -1;
    push_word(m, r, 0xC4EAu);                                          /* 0x02706C move.w #$c4ea, -(a7) */
    push_long(m, r, 0x00613750u);                                      /* 0x027070 pea.l $613750.l */
    push_long(m, r, 0x0010AF22u);                                      /* 0x027076 pea.l $10af22.l */
    push_long(m, r, 0x00027080u);                                      /* 0x02707C jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) return -1;
    r->a[7] += 0xAu;                                                   /* 0x027080 adda.l #$a, a7 */
    push_word(m, r, 0x0001u);                                          /* 0x027086 move.w #$1, -(a7) */
    push_long(m, r, 0x0002708Eu);                                      /* 0x02708A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_02708E:
    r->a[7] += 2u;                                                     /* 0x02708E addq.l #$2, a7 */
    wr16(m, a5 + 0x40EAu, 0x3006u);                                    /* 0x027090 move.w #$3006, $40ea(a5) */
    push_long(m, r, r->a[6]);                                          /* 0x027096 link.w a6, #$ff80 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x80u;
    r->d[7] = 0x10u;                                                   /* 0x02709A moveq #$10, d7 */
L_02709C:
    push_long(m, r, 0x000270A0u);                                      /* 0x02709C jsr $27476(pc) */
    if (Kk_027476(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x3A80u);                              /* 0x0270A0 move.w #$3a80, d0 */
    r->a[0] = 0x00028D82u;                                             /* 0x0270A4 lea.l $28d82(pc), a0 */
    r->d[1] = 0x1Fu;                                                   /* 0x0270A8 moveq #$1f, d1 */
    r->a[1] = r->a[6] - 0x80u;                                         /* 0x0270AA lea.l -$80(a6), a1 */
    push_long(m, r, 0x000270B2u);                                      /* 0x0270AE jsr $29fee(pc) */
    if (Kk_029FEE(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x0270B2 move.w #$1, -(a7) */
    push_long(m, r, 0x000270BAu);                                      /* 0x0270B6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0270BA:
    r->a[7] += 2u;                                                     /* 0x0270BA addq.l #$2, a7 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0010u)); /* 0x0270BC addi.w #$10, d7 */
    if ((uint16_t)r->d[7] <= 0x0100u) goto L_02709C;                   /* 0x0270C0..0x0270C4 cmpi.w #$100, d7 ; bls.b $2709c */
    r->a[7] = r->a[6];                                                 /* 0x0270C6 unlk a6 */
    r->a[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    push_word(m, r, 0x0001u);                                          /* 0x0270C8 move.w #$1, -(a7) */
    push_long(m, r, 0x000270D0u);                                      /* 0x0270CC jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0270D0:
    r->a[7] += 2u;                                                     /* 0x0270D0 addq.l #$2, a7 */
    push_long(m, r, 0x000270E4u);                                      /* 0x0270D2 move.l #$270e4, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x0270D8 move.w #$3, -(a7) */
    push_long(m, r, 0x000270E0u);                                      /* 0x0270DC jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x0270E0 addq.l #$6, a7 */
    goto L_02710A;                                                     /* 0x0270E2 bra.b $2710a */
L_02710A:
    push_word(m, r, 0x0014u);                                          /* 0x02710A move.w #$14, -(a7) */
    push_long(m, r, 0x00027112u);                                      /* 0x02710E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_027112:
    r->a[7] += 2u;                                                     /* 0x027112 addq.l #$2, a7 */
    r->a[0] = 0x00620000u;                                             /* 0x027114 lea.l $620000.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0000u);                              /* 0x02711A move.w #$0, d0 */
    push_long(m, r, 0x00027124u);                                      /* 0x02711E jsr $29da8.l */
    if (Kk_029DA8(m, r) < 0) return -1;
    push_word(m, r, 0x0014u);                                          /* 0x027124 move.w #$14, -(a7) */
    push_long(m, r, 0x0002712Cu);                                      /* 0x027128 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_02712C:
    r->a[7] += 2u;                                                     /* 0x02712C addq.l #$2, a7 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x30C0u);          /* 0x02712E move.b $30c0(a5), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x03u); /* 0x027132..0x027136 andi.b #$3, d0 ; bne.b $27142 */
    if ((uint8_t)r->d[0] != 0u) goto L_027142;
    push_word(m, r, 0x0018u);                                          /* 0x027138 move.w #$18, -(a7) */
    push_long(m, r, 0x00027140u);                                      /* 0x02713C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_027140:
    r->a[7] += 2u;                                                     /* 0x027140 addq.l #$2, a7 */
L_027142:
    r->a[0] = 0x00611000u;                                             /* 0x027142 lea.l $611000.l, a0 */
    r->d[1] = 0x00001000u;                                             /* 0x027148 move.l #$1000, d1 */
    push_long(m, r, 0x00027152u);                                      /* 0x02714E jsr $1fc4.w */
    if (Kk_001FC4(m, r) < 0) return -1;
    if (rd16(m, 0x001FFFFEu) == 0x0002u) goto L_027174;                /* 0x027152..0x02715A cmpi.w #$2, $1ffffe.l ; beq.b $27174 */
    wr32(m, a5 - 0x7ED4u, 0x00080000u);                                /* 0x02715C move.l #$80000, -$7ed4(a5) */
    wr32(m, a5 - 0x7ED0u, 0x00080000u);                                /* 0x027164 move.l #$80000, -$7ed0(a5) */
    wr32(m, a5 - 0x7EDCu, 0x00050000u);                                /* 0x02716C move.l #$50000, -$7edc(a5) */
L_027174:
    r->d[0] = 0x0E00001Fu;                                             /* 0x027174 move.l #$e00001f, d0 */
    push_long(m, r, 0x0002717Eu);                                      /* 0x02717A jsr $2812.w */
    if (Kk_002812(m, r) < 0) return -1;
    r->d[0] = 0x0E80001Fu;                                             /* 0x02717E move.l #$e80001f, d0 */
    push_long(m, r, 0x00027188u);                                      /* 0x027184 jsr $2812.w */
    if (Kk_002812(m, r) < 0) return -1;
    r->d[0] = 0x0E20000Fu;                                             /* 0x027188 move.l #$e20000f, d0 */
    push_long(m, r, 0x00027192u);                                      /* 0x02718E jsr $2812.w */
    if (Kk_002812(m, r) < 0) return -1;
    r->d[0] = 0x0110000Fu;                                             /* 0x027192 move.l #$110000f, d0 */
    push_long(m, r, 0x0002719Cu);                                      /* 0x027198 jsr $2812.w */
    if (Kk_002812(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x02719C move.w #$1, -(a7) */
    push_long(m, r, 0x000271A4u);                                      /* 0x0271A0 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0271A4:
    r->a[7] += 2u;                                                     /* 0x0271A4 addq.l #$2, a7 */
    if (rd16(m, 0x001FFFFEu) == 0x0002u) goto L_0271CC;                /* 0x0271A6..0x0271AE cmpi.w #$2, $1ffffe.l ; beq.b $271cc */
    push_word(m, r, 0xC4E0u);                                          /* 0x0271B0 move.w #$c4e0, -(a7) */
    push_long(m, r, 0x00610750u);                                      /* 0x0271B4 pea.l $610750.l */
    push_long(m, r, 0x0010A472u);                                      /* 0x0271BA pea.l $10a472.l */
    push_long(m, r, 0x000271C4u);                                      /* 0x0271C0 jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) return -1;
    r->a[7] += 0xAu;                                                   /* 0x0271C4 adda.l #$a, a7 */
    goto L_027214;                                                     /* 0x0271CA bra.b $27214 */
L_0271CC:
    push_word(m, r, 0xC4E0u);                                          /* 0x0271CC move.w #$c4e0, -(a7) */
    push_long(m, r, 0x006107A8u);                                      /* 0x0271D0 pea.l $6107a8.l */
    push_long(m, r, 0x0010685Eu);                                      /* 0x0271D6 pea.l $10685e.l */
    push_long(m, r, 0x000271E0u);                                      /* 0x0271DC jsr $3f94.w */
    if (Kk_003F94(m, r) < 0) return -1;
    r->a[7] += 0xAu;                                                   /* 0x0271E0 lea.l $a(a7), a7 */
    push_word(m, r, 0xC4E0u);                                          /* 0x0271E4 move.w #$c4e0, -(a7) */
    push_long(m, r, 0x006107D0u);                                      /* 0x0271E8 pea.l $6107d0.l */
    push_long(m, r, 0x0010685Eu);                                      /* 0x0271EE pea.l $10685e.l */
    push_long(m, r, 0x000271F8u);                                      /* 0x0271F4 jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) return -1;
    r->a[7] += 0xAu;                                                   /* 0x0271F8 lea.l $a(a7), a7 */
    push_word(m, r, 0xC4E8u);                                          /* 0x0271FC move.w #$c4e8, -(a7) */
    push_long(m, r, 0x006117C0u);                                      /* 0x027200 pea.l $6117c0.l */
    push_long(m, r, 0x0010686Au);                                      /* 0x027206 pea.l $10686a.l */
    push_long(m, r, 0x00027210u);                                      /* 0x02720C jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) return -1;
    r->a[7] += 0xAu;                                                   /* 0x027210 lea.l $a(a7), a7 */
L_027214:
    wr16(m, a5 + 0x40E4u, 0x7002u);                                    /* 0x027214 move.w #$7002, $40e4(a5) */
    wr16(m, a5 + 0x40E6u, 0x7005u);                                    /* 0x02721A move.w #$7005, $40e6(a5) */
    push_long(m, r, 0x00027224u);                                      /* 0x027220 jsr $296c2(pc) */
    if (Kk_0296C2(m, r) < 0) return -1;
    if (rd16(m, 0x001FFFFEu) == 0x0002u) goto L_02724A;                /* 0x027224..0x02722C cmpi.w #$2, $1ffffe.l ; beq.b $2724a */
    push_word(m, r, 0xC4E2u);                                          /* 0x02722E move.w #$c4e2, -(a7) */
    push_long(m, r, 0x006112B8u);                                      /* 0x027232 pea.l $6112b8.l */
    push_long(m, r, 0x0010D382u);                                      /* 0x027238 pea.l $10d382.l */
    push_long(m, r, 0x00027242u);                                      /* 0x02723E jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) return -1;
    r->a[7] += 0xAu;                                                   /* 0x027242 adda.l #$a, a7 */
    goto L_02729A;                                                     /* 0x027248 bra.b $2729a */
L_02724A:
    push_word(m, r, 0xC4E2u);                                          /* 0x02724A move.w #$c4e2, -(a7) */
    push_long(m, r, 0x006121B8u);                                      /* 0x02724E pea.l $6121b8.l */
    push_long(m, r, 0x0010D382u);                                      /* 0x027254 pea.l $10d382.l */
    push_long(m, r, 0x0002725Eu);                                      /* 0x02725A jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) return -1;
    r->a[7] += 0xAu;                                                   /* 0x02725E adda.l #$a, a7 */
    r->a[0] = 0x0062A450u;                                             /* 0x027264 lea.l $62a450.l, a0 */
    r->a[1] = 0x00624450u;                                             /* 0x02726A lea.l $624450.l, a1 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);      /* 0x027270 adda.w -$7ef8(a5), a0 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);      /* 0x027274 adda.w -$7ef8(a5), a1 */
    r->d[2] = 0x37u;                                                   /* 0x027278 moveq #$37, d2 */
    r->d[0] = set_word(r->d[0], 0x2200u);                              /* 0x02727A move.w #$2200, d0 */
    r->d[1] = 8u;                                                      /* 0x02727E moveq #$8, d1 */
L_027280:
    if (rd8(m, a5 - 0x7EFAu) == 0u) goto L_02728A;                     /* 0x027280..0x027284 tst.b -$7efa(a5) ; beq.b $2728a */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x027286 neg.w d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1]));   /* 0x027288 neg.w d1 */
L_02728A:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | 0x003Fu)); /* 0x02728A ori.w #$3f, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x01FFu)); /* 0x02728E andi.w #$1ff, d1 */
L_027292:
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x027292 move.w d0, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[1], (uint16_t)r->d[1]);                               /* 0x027294 move.w d1, (a1)+ */
    r->a[1] += 2u;
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));             /* 0x027296 dbra d2, $27292 */
    if ((uint16_t)r->d[2] != 0xFFFFu) goto L_027292;
L_02729A:
    push_long(m, r, r->a[6]);                                          /* 0x02729A link.w a6, #$ff00 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x100u;
    r->d[7] = 0u;                                                      /* 0x02729E moveq #$0, d7 */
L_0272A0:
    push_long(m, r, 0x000272A4u);                                      /* 0x0272A0 jsr $27476(pc) */
    if (Kk_027476(m, r) < 0) return -1;
    if (rd16(m, 0x001FFFFEu) == 0x0002u) goto L_0272C2;                /* 0x0272A4..0x0272AC cmpi.w #$2, $1ffffe.l ; beq.b $272c2 */
    r->d[0] = set_word(r->d[0], 0x3800u);                              /* 0x0272AE move.w #$3800, d0 */
    r->a[0] = 0x00028C82u;                                             /* 0x0272B2 lea.l $28c82(pc), a0 */
    r->d[1] = 0x1Fu;                                                   /* 0x0272B6 moveq #$1f, d1 */
    r->a[1] = r->a[6] - 0x80u;                                         /* 0x0272B8 lea.l -$80(a6), a1 */
    push_long(m, r, 0x000272C0u);                                      /* 0x0272BC jsr $29fee(pc) */
    if (Kk_029FEE(m, r) < 0) return -1;
    goto L_0272E6;                                                     /* 0x0272C0 bra.b $272e6 */
L_0272C2:
    r->d[0] = set_word(r->d[0], 0x3800u);                              /* 0x0272C2 move.w #$3800, d0 */
    r->a[0] = 0x00028CC2u;                                             /* 0x0272C6 lea.l $28cc2(pc), a0 */
    r->d[1] = 0x1Fu;                                                   /* 0x0272CA moveq #$1f, d1 */
    r->a[1] = r->a[6] - 0x100u;                                        /* 0x0272CC lea.l -$100(a6), a1 */
    push_long(m, r, 0x000272D4u);                                      /* 0x0272D0 jsr $29fee(pc) */
    if (Kk_029FEE(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x3A00u);                              /* 0x0272D4 move.w #$3a00, d0 */
    r->a[0] = 0x00028D02u;                                             /* 0x0272D8 lea.l $28d02(pc), a0 */
    r->d[1] = 0x1Fu;                                                   /* 0x0272DC moveq #$1f, d1 */
    r->a[1] = r->a[6] - 0x80u;                                         /* 0x0272DE lea.l -$80(a6), a1 */
    push_long(m, r, 0x000272E6u);                                      /* 0x0272E2 jsr $29fee(pc) */
    if (Kk_029FEE(m, r) < 0) return -1;
L_0272E6:
    push_word(m, r, 0x0001u);                                          /* 0x0272E6 move.w #$1, -(a7) */
    push_long(m, r, 0x000272EEu);                                      /* 0x0272EA jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0272EE:
    r->a[7] += 2u;                                                     /* 0x0272EE addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0x3880u);                              /* 0x0272F0 move.w #$3880, d0 */
    r->a[0] = 0x00028A42u;                                             /* 0x0272F4 lea.l $28a42(pc), a0 */
    r->d[1] = 0xFu;                                                    /* 0x0272F8 moveq #$f, d1 */
    r->a[1] = r->a[6] - 0x80u;                                         /* 0x0272FA lea.l -$80(a6), a1 */
    push_long(m, r, 0x00027302u);                                      /* 0x0272FE jsr $29fee(pc) */
    if (Kk_029FEE(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x0440u);                              /* 0x027302 move.w #$440, d0 */
    r->a[0] = 0x000289A0u;                                             /* 0x027306 lea.l $289a0(pc), a0 */
    r->d[1] = 0xFu;                                                    /* 0x02730A moveq #$f, d1 */
    r->a[1] = r->a[6] - 0x40u;                                         /* 0x02730C lea.l -$40(a6), a1 */
    push_long(m, r, 0x00027314u);                                      /* 0x027310 jsr $29fee(pc) */
    if (Kk_029FEE(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x027314 move.w #$1, -(a7) */
    push_long(m, r, 0x0002731Cu);                                      /* 0x027318 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_02731C:
    r->a[7] += 2u;                                                     /* 0x02731C addq.l #$2, a7 */
    if ((uint16_t)r->d[7] == 0x0100u) goto L_027336;                   /* 0x02731E..0x027322 cmpi.w #$100, d7 ; beq.b $27336 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0006u)); /* 0x027324 addq.w #$6, d7 */
    if ((uint16_t)r->d[7] < 0x0100u) goto L_0272A0;                    /* 0x027326..0x02732A cmpi.w #$100, d7 ; bcs.w $272a0 */
    r->d[7] = set_word(r->d[7], 0x0100u);                              /* 0x02732E move.w #$100, d7 */
    goto L_0272A0;                                                     /* 0x027332 bra.w $272a0 */
L_027336:
    r->a[7] = r->a[6];                                                 /* 0x027336 unlk a6 */
    r->a[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    push_word(m, r, 0x009Cu);                                          /* 0x027338 move.w #$9c, -(a7) */
    push_long(m, r, 0x00027340u);                                      /* 0x02733C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_027340:
    r->a[7] += 2u;                                                     /* 0x027340 addq.l #$2, a7 */
    push_long(m, r, 0x00027370u);                                      /* 0x027342 move.l #$27370, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x027348 move.w #$3, -(a7) */
    push_long(m, r, 0x00027350u);                                      /* 0x02734C jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x027350 addq.l #$6, a7 */
    push_long(m, r, 0x0002740Eu);                                      /* 0x027352 move.l #$2740e, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x027358 move.w #$3, -(a7) */
    push_long(m, r, 0x00027360u);                                      /* 0x02735C jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x027360 addq.l #$6, a7 */
    push_word(m, r, 0x0018u);                                          /* 0x027362 move.w #$18, -(a7) */
    push_long(m, r, 0x0002736Au);                                      /* 0x027366 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_02736A:
    r->a[7] += 2u;                                                     /* 0x02736A addq.l #$2, a7 */
    { r->pc = 0x00027494u; return Kk_027494(m, r); }                   /* 0x02736C bra.w $27494 */
}
