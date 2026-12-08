/* ROM 0x0542E4: init + fall/rise state of the bouncing "ball" object: seeds the
 * size/health words, the two 0x47DEA sprite-script records at A4+0xA0/0xB0,
 * then either drops (0x54476 path: free fall, 0x5450C draw) or, once the record
 * at A4+0x10 is above 0x6400, runs the scripted bounce at A4+0x7C.  Both paths
 * end in the 0x54752 damage/draw tail and the 0x548B0 off-screen exit. */
#include "gl_auto.h"

/* ROM 0x047DEA: build a sprite script record at (A3): the queue routine from the
 * long table 0x47ECC (index D1.w), the record at 0x47EEC (index D0.w) copied as
 * a long + a word, and A0 = the cursor just past that word. */
static void sub_47DEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a0;

    wr16(m, a3, 0xFFFFu);                                              /* 0x047DEA move.w #$ffff,(a3) */
    wr32(m, a3 + 0x0Cu,
         rd32(m, 0x00047ECCu + (uint32_t)(int32_t)(int16_t)r->d[1] * 4u)); /* 0x047DEE move.l $dc(a16,d1.w*4),$c(a3) */
    a0 = rd32(m, 0x00047EECu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u); /* 0x047DF6 movea.l $f4(a16,d0.w*4),a0 */
    r->a[0] = a0;
    wr32(m, a3 + 0x08u, rd32(m, a0));                                  /* 0x047DFC move.l (a0)+,$8(a3) */
    a0 += 4u;
    wr16(m, a3 + 0x02u, rd16(m, a0));                                  /* 0x047E00 move.w (a0)+,$2(a3) */
    a0 += 2u;
    wr32(m, a3 + 0x04u, a0);                                           /* 0x047E04 move.l a0,$4(a3) */
    r->a[0] = a0;
    r->a[7] += 4u;                                                     /* 0x047E08 rts */
}

/* ROM 0x047E10: preamble of the shared sprite emit (the 0x047E32 row fetch of
 * Gl_047E32 follows it directly, so it is called here). */
static int sub_47E10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] += rd32(m, a4 + 0x08u);                                    /* 0x047E10 add.l $8(a4),d0 */
    r->d[1] += rd32(m, a4 + 0x0Cu);                                    /* 0x047E14 add.l $c(a4),d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                                     /* 0x047E18 move.l $10(a4),d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);           /* 0x047E1C move.w $46(a4),d3 */
    return Gl_047E32(m, r);                                            /* falls into 0x047E32 */
}

int Gl_0542E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t w;

    wr16(m, a4 + 0x46u, 0x0028u);                                      /* 0x0542E4 move.w #$28,$46(a4) */
    wr16(m, a4 + 0x36u, 0x003Cu);                                      /* 0x0542EA move.w #$3c,$36(a4) */
    r->d[0] = 0x00001000u;                                             /* 0x0542F0 move.l #$1000,d0 */
    wr32(m, a4 + 0x28u, r->d[0]);                                      /* 0x0542F6 move.l d0,$28(a4) */
    wr32(m, a4 + 0x2Cu, r->d[0]);                                      /* 0x0542FA move.l d0,$2c(a4) */
    r->d[0] = 0u;                                                      /* 0x0542FE moveq #$0,d0 */
    wr32(m, a4 + 0x18u, r->d[0]);                                      /* 0x054300 move.l d0,$18(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a5 - 0x294Cu));                        /* 0x054304 move.l -$294c(a5),$1c(a4) */
    wr32(m, a4 + 0x20u, r->d[0]);                                      /* 0x05430A move.l d0,$20(a4) */
    wr8(m, a4 + 0x64u, (uint8_t)r->d[0]);                              /* 0x05430E move.b d0,$64(a4) */
    wr8(m, a4 + 0x65u, (uint8_t)r->d[0]);                              /* 0x054312 move.b d0,$65(a4) */
    wr16(m, a4 + 0x66u, 0x4000u);                                      /* 0x054316 move.w #$4000,$66(a4) */
    wr32(m, a4 + 0x04u, 0x00054330u);                                  /* 0x05431C move.l #$54330,$4(a4) */
    r->d[0] = 0u;                                                      /* 0x054324 moveq #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x42u);            /* 0x054326 move.b $42(a4),d0 */
    r->d[0] = r->d[0] << 8;                                            /* 0x05432A lsl.l #$8,d0 */
    wr32(m, a4 + 0x74u, r->d[0]);                                      /* 0x05432C move.l d0,$74(a4) */

    /* 0x054330 move.l $c(a4),d0 ; 0x054334 cmp.l $74(a4),d0 ; 0x054338 ble.b $5435c */
    if ((int32_t)rd32(m, a4 + 0x0Cu) > (int32_t)rd32(m, a4 + 0x74u)) {
        if (rd8(m, a4 + 0x3Cu) == 0u && rd8(m, a4 + 0x3Eu) == 0u) {    /* 0x05433A/0x054340 ; 0x054346 */
            r->d[0] = rd32(m, a4 + 0x1Cu);                             /* 0x054346 move.l $1c(a4),d0 */
            wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);        /* 0x05434A add.l d0,$c(a4) */
            goto l_54752;                                              /* 0x05434E bra.w $54752 */
        }
        wr8(m, a4 + 0x65u, 0xFFu);                                     /* 0x054352 st.b $65(a4) */
        wr8(m, a4 + 0x41u,
            (uint8_t)(rd8(m, a4 + 0x41u) | 0x01u));                    /* 0x054356 bset.b #$0,$41(a4) */
    }

    /* 0x05435C */
    wr32(m, a4 + 0x04u, 0x000543BCu);                                  /* 0x05435C move.l #$543bc,$4(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4000u;                       /* 0x054364 move.w #$4000,d0 */
    if ((rd8(m, a4 + 0x41u) & 0x01u) != 0u)                            /* 0x054368 btst.b #$0,$41(a4) ; 0x05436E beq */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xC000u;                   /* 0x054370 move.w #$c000,d0 */
    wr16(m, a4 + 0x38u, (uint16_t)r->d[0]);                            /* 0x054374 move.w d0,$38(a4) */
    wr16(m, a4 + 0x6Au, (uint16_t)r->d[0]);                            /* 0x054378 move.w d0,$6a(a4) */
    wr32(m, a4 + 0x70u, 0x00000000u);                                  /* 0x05437C clr.l $70(a4) */
    wr32(m, a4 + 0x20u, 0xFFFFFE00u);                                  /* 0x054380 move.l #$fffffe00,$20(a4) */
    wr32(m, a4 + 0x78u, 0xFFFFFB80u);                                  /* 0x054388 move.l #$fffffb80,$78(a4) */
    r->d[0] = rd32(m, a5 - 0x294Cu);                                   /* 0x054390 move.l -$294c(a5),d0 */
    wr32(m, a4 + 0x1Cu, r->d[0]);                                      /* 0x054394 move.l d0,$1c(a4) */
    wr32(m, a4 + 0x74u, r->d[0]);                                      /* 0x054398 move.l d0,$74(a4) */
    wr8(m, a4 + 0x64u, 0xFFu);                                         /* 0x05439C st.b $64(a4) */
    r->d[0] = 4u;                                                      /* 0x0543A0 moveq #$4,d0 */
    r->d[1] = 6u;                                                      /* 0x0543A2 moveq #$6,d1 */
    r->a[3] = a4 + 0x00A0u;                                            /* 0x0543A4 lea.l $a0(a4),a3 */
    push_long(m, r, 0x0543AEu);                                        /* 0x0543A8 jsr $47dea.l */
    sub_47DEA(m, r);
    r->d[0] = 4u;                                                      /* 0x0543AE moveq #$4,d0 */
    r->d[1] = 6u;                                                      /* 0x0543B0 moveq #$6,d1 */
    r->a[3] = a4 + 0x00B0u;                                            /* 0x0543B2 lea.l $b0(a4),a3 */
    push_long(m, r, 0x0543BCu);                                        /* 0x0543B6 jsr $47dea.l */
    sub_47DEA(m, r);

    /* 0x0543BC cmpi.l #$6400,$10(a4) ; 0x0543C4 bgt.b $54422 */
    if ((int32_t)rd32(m, a4 + 0x10u) > 0x00006400) {
        goto l_54422;
    }
    wr32(m, a4 + 0x04u, 0x000543D2u);                                  /* 0x0543C6 move.l #$543d2,$4(a4) */
    wr16(m, a4 + 0x60u, 0x0000u);                                      /* 0x0543CE clr.w $60(a4) */

    /* 0x0543D2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | 0x0004u;                       /* 0x0543D2 moveq #$4,d2 */
    if ((rd8(m, a4 + 0x41u) & 0x01u) != 0u)                            /* 0x0543D4 btst.b #$0,$41(a4) ; 0x0543DA beq */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | 0x007Cu;                   /* 0x0543DC move.b #$7c,d2 */
    if ((uint8_t)rd8(m, a4 + 0x66u) != (uint8_t)r->d[2]) {             /* 0x0543E0 cmp.b $66(a4),d2 ; 0x0543E4 beq */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x66u);       /* 0x0543E6 move.w $66(a4),d0 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0200u;                   /* 0x0543EA move.w #$200,d1 */
        push_long(m, r, 0x0543F4u);                                    /* 0x0543EE jsr $3a982.l */
        if (Gl_03A982(m, r) < 0)
            return -1;
        wr16(m, a4 + 0x66u, (uint16_t)r->d[0]);                        /* 0x0543F4 move.w d0,$66(a4) */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x66u);        /* 0x0543F8 move.b $66(a4),d0 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0280u;                   /* 0x0543FC move.w #$280,d1 */
        push_long(m, r, 0x054406u);                                    /* 0x054400 jsr $4b638.l */
        if (Gl_04B638(m, r) < 0)
            return -1;
        r->d[1] = (uint32_t)(-(int32_t)r->d[1]);                       /* 0x054406 neg.l d1 */
        wr32(m, a4 + 0x78u, r->d[1]);                                  /* 0x054408 move.l d1,$78(a4) */
        wr32(m, a4 + 0x74u, r->d[0]);                                  /* 0x05440C move.l d0,$74(a4) */
        goto l_54422;                                                  /* 0x054410 bra.b $54422 */
    }
    wr32(m, a4 + 0x04u, 0x0005441Au);                                  /* 0x054412 move.l #$5441a,$4(a4) */
    if (rd32(m, a4 + 0x10u) == 0u)                                     /* 0x05441A tst.l $10(a4) ; 0x05441E beq.w $54476 */
        goto l_54476;

l_54422:
    r->d[0] = rd32(m, a4 + 0x74u);                                     /* 0x054422 movem.l $74(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x78u);
    r->d[0] -= rd32(m, a4 + 0x1Cu);                                    /* 0x054428 sub.l $1c(a4),d0 */
    r->d[1] -= rd32(m, a4 + 0x20u);                                    /* 0x05442C sub.l $20(a4),d1 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                       /* 0x054430 asr.l #$4,d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 4);                       /* 0x054432 asr.l #$4,d1 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]);                /* 0x054434 add.l d0,$1c(a4) */
    wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + r->d[1]);                /* 0x054438 add.l d1,$20(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);                                     /* 0x05443C movem.l $1c(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x20u);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);                /* 0x054442 add.l d0,$c(a4) */
    r->d[1] = rd32(m, a4 + 0x10u) + r->d[1];                           /* 0x054446 add.l d1,$10(a4) */
    wr32(m, a4 + 0x10u, r->d[1]);
    if ((int32_t)r->d[1] < 0) {                                        /* 0x05444A bpl.b $54458 */
        wr32(m, a4 + 0x10u, 0u);                                       /* 0x05444C clr.l $10(a4) */
        wr32(m, a4 + 0x20u, 0u);                                       /* 0x054450 clr.l $20(a4) */
        goto l_54752;                                                  /* 0x054454 bra.w $54752 */
    }
    if (rd8(m, a4 + 0x65u) != 0u)                                      /* 0x054458 tst.b $65(a4) ; 0x05445C bne.w $54752 */
        goto l_54752;
    if (rd8(m, a4 + 0x3Cu) == 0u && rd8(m, a4 + 0x3Eu) == 0u)          /* 0x054460/0x054466 */
        goto l_54752;                                                  /* 0x05446A beq.w $54752 */
    wr8(m, a4 + 0x65u, 0xFFu);                                         /* 0x05446E st.b $65(a4) */
    goto l_54752;                                                      /* 0x054472 bra.w $54752 */

l_54476:
    wr16(m, a4 + 0x46u, 0x0022u);                                      /* 0x054476 move.w #$22,$46(a4) */
    wr16(m, a4 + 0x68u, 0x02C0u);                                      /* 0x05447C move.w #$2c0,$68(a4) */
    if (rd8(m, a4 + 0x65u) != 0u)                                      /* 0x054482 tst.b $65(a4) ; 0x054486 bne.w $546fc */
        goto l_546FC;
    wr32(m, a4 + 0x04u, 0x000544E2u);                                  /* 0x05448A move.l #$544e2,$4(a4) */
    wr8(m, a4 + 0x64u, 0x00u);                                         /* 0x054492 sf.b $64(a4) */
    wr16(m, a4 + 0x60u, 0x0000u);                                      /* 0x054496 clr.w $60(a4) */
    r->d[0] = 0u;                                                      /* 0x05449A moveq #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x41u);            /* 0x05449C move.b $41(a4),d0 */
    a0 = 0x00054598u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u;       /* 0x0544A0 move.l $f6(a16,d0.w*4) */
    wr32(m, a4 + 0x7Cu, rd32(m, a0));
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x7F0Au);         /* 0x0544A8 move.w -$7f0a(a5),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x0544AC ext.l d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 1);                       /* 0x0544AE asr.l #$1,d0 */
    r->d[0] += rd32(m, a4 + 0x08u);                                    /* 0x0544B0 add.l $8(a4),d0 */
    wr32(m, a4 + 0x80u, r->d[0]);                                      /* 0x0544B4 move.l d0,$80(a4) */
    r->d[0] = 0x00008000u;                                             /* 0x0544B8 move.l #$8000,d0 */
    if ((rd8(m, a4 + 0x41u) & 0x01u) == 0u)                            /* 0x0544BE btst.b #$0,$41(a4) ; 0x0544C4 bne */
        r->d[0] = (uint32_t)(-(int32_t)r->d[0]);                       /* 0x0544C6 neg.l d0 */
    r->d[0] += rd32(m, a4 + 0x0Cu);                                    /* 0x0544C8 add.l $c(a4),d0 */
    wr32(m, a4 + 0x84u, r->d[0]);                                      /* 0x0544CC move.l d0,$84(a4) */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0260u;                       /* 0x0544D0 move.w #$260,d1 */
    if ((rd8(m, a4 + 0x41u) & 0x02u) == 0u)                            /* 0x0544D4 btst.b #$1,$41(a4) ; 0x0544DA bne */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(-(int16_t)0x0260); /* 0x0544DC neg.w d1 */
    wr16(m, a4 + 0x6Cu, (uint16_t)r->d[1]);                            /* 0x0544DE move.w d1,$6c(a4) */

    /* 0x0544E2 */
    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) - 1u));
    if ((int16_t)rd16(m, a4 + 0x60u) >= 0) {                            /* 0x0544E6 bpl.b $5450c */
        goto l_5450C;
    }
    a0 = rd32(m, a4 + 0x7Cu);                                          /* 0x0544E8 movea.l $7c(a4),a0 */
    w = rd16(m, a0);                                                   /* 0x0544EC move.w (a0)+,$60(a4) */
    a0 += 2u;
    wr16(m, a4 + 0x60u, w);
    if ((int16_t)w >= 0) {                                             /* 0x0544F0 bpl.b $54504 */
        w = rd16(m, a0);                                               /* 0x054504 move.w (a0)+,$38(a4) */
        a0 += 2u;
        wr16(m, a4 + 0x38u, w);
        wr32(m, a4 + 0x7Cu, a0);                                       /* 0x054508 move.l a0,$7c(a4) */
    } else {
        if ((rd8(m, a5 - 0x7F0Au) & 0x01u) == 0u)                      /* 0x0544F2 btst.b #$0,-$7f0a(a5) ; 0x0544F8 beq.w */
            goto l_54648;
        w = rd16(m, a0);                                               /* 0x0544FC move.w (a0)+,$38(a4) */
        a0 += 2u;
        wr16(m, a4 + 0x38u, w);
        goto l_54648;                                                  /* 0x054500 bra.w $54648 */
    }

l_5450C:
    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x05450C movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x80u);                                     /* 0x054512 movem.l $80(a4),d2-d3 */
    r->d[3] = rd32(m, a4 + 0x84u);
    push_long(m, r, 0x05451Eu);                                        /* 0x054518 jsr $afa4.l */
    if (Gl_00AFA4(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0x80u); /* 0x05451E addi.b #$80,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0020u;                       /* 0x054522 moveq #$20,d1 */
    if ((rd8(m, a4 + 0x41u) & 0x02u) == 0u)                            /* 0x054524 btst.b #$1,$41(a4) ; 0x05452A bne */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(-(int16_t)0x0020); /* 0x05452C neg.w d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + (uint8_t)r->d[1]); /* 0x05452E add.b d1,d0 */
    r->d[1] = 0x00000050u;                                             /* 0x054530 moveq #$50,d1 */
    push_long(m, r, 0x054538u);                                        /* 0x054532 jsr $4b65c.l */
    if (Gl_04B65C(m, r) < 0)
        return -1;
    r->d[0] += rd32(m, a4 + 0x80u);                                    /* 0x054538 add.l $80(a4),d0 */
    r->d[1] += rd32(m, a4 + 0x84u);                                    /* 0x05453C add.l $84(a4),d1 */
    r->d[2] = rd32(m, a4 + 0x08u);                                     /* 0x054540 movem.l $8(a4),d2-d3 */
    r->d[3] = rd32(m, a4 + 0x0Cu);
    push_long(m, r, 0x05454Cu);                                        /* 0x054546 jsr $afa4.l */
    if (Gl_00AFA4(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0x80u); /* 0x05454C addi.b #$80,d0 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);             /* 0x054550 move.b d0,d2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x6Au);           /* 0x054552 move.w $6a(a4),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x6Cu);           /* 0x054556 move.w $6c(a4),d1 */
    push_long(m, r, 0x054560u);                                        /* 0x05455A jsr $4b6ea.l */
    if (Gl_04B6EA(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x6Au, (uint16_t)r->d[0]);                            /* 0x054560 move.w d0,$6a(a4) */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x68u);           /* 0x054564 move.w $68(a4),d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x6Au);            /* 0x054568 move.b $6a(a4),d0 */
    push_long(m, r, 0x054572u);                                        /* 0x05456C jsr $4b638.l */
    if (Gl_04B638(m, r) < 0)
        return -1;
    r->d[0] -= rd32(m, a4 + 0x18u);                                    /* 0x054572 sub.l $18(a4),d0 */
    r->d[1] -= rd32(m, a4 + 0x1Cu);                                    /* 0x054576 sub.l $1c(a4),d1 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);                       /* 0x05457A asr.l #$5,d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 5);                       /* 0x05457C asr.l #$5,d1 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);                /* 0x05457E add.l d0,$18(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[1]);                /* 0x054582 add.l d1,$1c(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);                                     /* 0x054586 movem.l $18(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);                /* 0x05458C add.l d0,$8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);                /* 0x054590 add.l d1,$c(a4) */
    goto l_54752;                                                      /* 0x054594 bra.w $54752 */

l_54648:
    wr32(m, a4 + 0x04u, 0x0005466Eu);                                  /* 0x054648 move.l #$5466e,$4(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x5CF0u);         /* 0x054650 move.w -$5cf0(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 3u); /* 0x054654 addq.w #$3,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] >> 3); /* 0x054656 lsr.w #$3,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 1u); /* 0x054658 addq.w #$1,d0 */
    wr16(m, a4 + 0x62u, (uint16_t)r->d[0]);                            /* 0x05465A move.w d0,$62(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x5CF0u);         /* 0x05465E move.w -$5cf0(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] >> 1); /* 0x054662 lsr.w #$1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(-(int16_t)(uint16_t)r->d[0]); /* 0x054664 neg.w d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x000Eu); /* 0x054666 addi.w #$e,d0 */
    wr16(m, a4 + 0x60u, (uint16_t)r->d[0]);                            /* 0x05466A move.w d0,$60(a4) */

    wr16(m, a4 + 0x68u, (uint16_t)(rd16(m, a4 + 0x68u) - 0x000Cu));    /* 0x05466E subi.w #$c,$68(a4) */
    if ((int16_t)rd16(m, a4 + 0x68u) < 0x00E0)                          /* 0x054674 cmpi.w #$e0,$68(a4) ; 0x05467A bge */
        wr16(m, a4 + 0x68u, 0x00E0u);                                  /* 0x05467C move.w #$e0,$68(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x6Cu);           /* 0x054682 move.w $6c(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((int16_t)(uint16_t)r->d[0] >> 1);             /* 0x054686 asr.w #$1,d0 */
    wr16(m, a4 + 0x6Au, (uint16_t)(rd16(m, a4 + 0x6Au) + (uint16_t)r->d[0])); /* 0x054688 add.w d0,$6a(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x6Au);            /* 0x05468C move.b $6a(a4),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x68u);           /* 0x054690 move.w $68(a4),d1 */
    push_long(m, r, 0x05469Au);                                        /* 0x054694 jsr $4b638.l */
    if (Gl_04B638(m, r) < 0)
        return -1;
    r->d[0] -= rd32(m, a4 + 0x18u);                                    /* 0x05469A sub.l $18(a4),d0 */
    r->d[1] -= rd32(m, a4 + 0x1Cu);                                    /* 0x05469E sub.l $1c(a4),d1 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);                       /* 0x0546A2 asr.l #$5,d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 5);                       /* 0x0546A4 asr.l #$5,d1 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);                /* 0x0546A6 add.l d0,$18(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[1]);                /* 0x0546AA add.l d1,$1c(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);                                     /* 0x0546AE movem.l $18(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);                /* 0x0546B4 add.l d0,$8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);                /* 0x0546B8 add.l d1,$c(a4) */

    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) - 1u));         /* 0x0546BC subq.w #$1,$60(a4) */
    if ((int16_t)rd16(m, a4 + 0x60u) >= 0)                             /* 0x0546C0 bpl.w $54752 */
        goto l_54752;
    wr16(m, a4 + 0x62u, (uint16_t)(rd16(m, a4 + 0x62u) - 1u));         /* 0x0546C4 subq.w #$1,$62(a4) */
    if ((int16_t)rd16(m, a4 + 0x62u) < 0)                              /* 0x0546C8 bmi.b $546fc */
        goto l_546FC;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x5CF0u);         /* 0x0546CA move.w -$5cf0(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] >> 2); /* 0x0546CE lsr.w #$2,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(-(int16_t)(uint16_t)r->d[0]); /* 0x0546D0 neg.w d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 7u); /* 0x0546D2 addq.w #$7,d0 */
    if (rd16(m, a4 + 0x62u) == 0u)                                     /* 0x0546D4 tst.w $62(a4) ; 0x0546D8 bne */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 4u); /* 0x0546DA addi.w #$4,d0 */
    wr16(m, a4 + 0x60u, (uint16_t)r->d[0]);                            /* 0x0546DE move.w d0,$60(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x0546E2 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[4] = 0x00050002u;                                             /* 0x0546E8 move.l #$50002,d4 */
    r->a[0] = a4 + 0x0008u;                                            /* 0x0546EE lea.l $8(a4),a0 */
    push_long(m, r, 0x0546F8u);                                        /* 0x0546F2 jsr $3c6b8.l */
    if (Gl_03C6B8(m, r) < 0)
        return -1;
    goto l_54752;                                                      /* 0x0546F8 bra.w $54752 */

l_546FC:
    wr32(m, a4 + 0x04u, 0x00054704u);                                  /* 0x0546FC move.l #$54704,$4(a4) */
    wr16(m, a4 + 0x68u, (uint16_t)(rd16(m, a4 + 0x68u) + 0x0040u));    /* 0x054704 addi.w #$40,$68(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x05C0u;                       /* 0x05470A move.w #$5c0,d0 */
    if (rd8(m, a4 + 0x65u) != 0u)                                      /* 0x05470E tst.b $65(a4) ; 0x054712 beq */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0400u;                   /* 0x054714 move.w #$400,d0 */
    if ((uint16_t)r->d[0] < rd16(m, a4 + 0x68u))                       /* 0x054718 cmp.w $68(a4),d0 ; 0x05471C bcc */
        wr16(m, a4 + 0x68u, (uint16_t)r->d[0]);                        /* 0x05471E move.w d0,$68(a4) */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x68u);           /* 0x054722 move.w $68(a4),d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);            /* 0x054726 move.b $38(a4),d0 */
    push_long(m, r, 0x054730u);                                        /* 0x05472A jsr $4b638.l */
    if (Gl_04B638(m, r) < 0)
        return -1;
    r->d[0] -= rd32(m, a4 + 0x18u);                                    /* 0x054730 sub.l $18(a4),d0 */
    r->d[1] -= rd32(m, a4 + 0x1Cu);                                    /* 0x054734 sub.l $1c(a4),d1 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                       /* 0x054738 asr.l #$4,d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 4);                       /* 0x05473A asr.l #$4,d1 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);                /* 0x05473C add.l d0,$18(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[1]);                /* 0x054740 add.l d1,$1c(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);                                     /* 0x054744 movem.l $18(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);                /* 0x05474A add.l d0,$8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);                /* 0x05474E add.l d1,$c(a4) */

l_54752:
    wr8(m, a4 + 0x3Bu, 0x00u);                                         /* 0x054752 sf.b $3b(a4) */
    if (rd32(m, a4 + 0x10u) == 0u) {                                   /* 0x054756 tst.l $10(a4) ; 0x05475A bne */
        push_long(m, r, 0x054762u);                                    /* 0x05475C jsr $25632.l */
        if (Gl_025632(m, r) < 0)
            return -1;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);       /* 0x054762 move.w d1,d0 */
        if ((r->d[1] & 0xFFFFu) != 0u) {                               /* 0x054764 beq.b $54776 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x3FFFu); /* 0x054766 andi.w #$3fff,d0 */
            wr16(m, a4 + 0x36u, (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0])); /* 0x05476A sub.w d0,$36(a4) */
            if ((int16_t)rd16(m, a4 + 0x36u) < 0)                      /* 0x05476E bmi.w $548f6 */
                return -1;                /* 0x0548F6 death path: 0x030880 not translated */
            wr8(m, a4 + 0x3Bu, 0xFFu);                                 /* 0x054772 st.b $3b(a4) */
        }
    }
    push_long(m, r, 0x05477Cu);                                        /* 0x054776 jsr $30798.l */
    if (Gl_030798(m, r) < 0)
        return -1;
    if ((r->d[1] & 0xFFFFu) != 0u) {                                   /* 0x05477C beq.b $5478a */
        wr16(m, a4 + 0x36u, (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1])); /* 0x05477E sub.w d1,$36(a4) */
        if ((int16_t)rd16(m, a4 + 0x36u) < 0)                          /* 0x054782 bmi.w $54914 */
            return -1;                    /* 0x054914 death path: 0x0308B8 not translated */
        wr8(m, a4 + 0x3Bu, 0xFFu);                                     /* 0x054786 st.b $3b(a4) */
    }

    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);           /* 0x05478A move.w $46(a4),d3 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              ((rd8(m, a4 + 0x3Au) == 0u) ? 0x00FFu : 0x0000u);        /* 0x05478E tst.b $3a(a4) ; 0x054792 seq.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & rd8(m, a4 + 0x3Bu)); /* 0x054794 and.b $3b(a4),d0 */
    w = ((uint8_t)r->d[0] != 0u) ? 0x00FFu : 0x0000u;                  /* 0x054798 sne.b $3a(a4) */
    wr8(m, a4 + 0x3Au, (uint8_t)w);
    if (w != 0u)                                                       /* 0x05479C beq.b $547a0 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0002u;                   /* 0x05479E moveq #$2,d3 */

    /* 0x0547A0 */
    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x0547A0 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    if (r->d[2] != 0u) {                                               /* 0x0547A6 tst.l d2 ; 0x0547A8 bne.b $547ce */
        /* 0x0547CE */
        r->d[5] = 0u;                                                  /* 0x0547CE moveq #$0,d5 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x66u);        /* 0x0547D0 move.b $66(a4),d5 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] + 8u); /* 0x0547D4 addi.b #$8,d5 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] >> 4); /* 0x0547D8 lsr.b #$4,d5 */
        r->a[0] = 0x000C1C68u;                                         /* 0x0547DA lea.l $c1c68.l,a0 */
        push_long(m, r, 0x0547E6u);                                    /* 0x0547E0 jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0)
            return -1;
        wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                        /* 0x0547E6 movem.w d0-d1,$24(a4) */
        wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
        wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);                          /* 0x0547EC move.b d4,$44(a4) */
        if (rd8(m, a4 + 0x64u) == 0u)                                  /* 0x0547F0 tst.b $64(a4) ; 0x0547F4 beq.w $548b0 */
            goto l_548B0;
        /* two sprite strips: the second table row of the 0x54844/0x5487A pair */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (r->d[5] & 0xFFFFu);       /* 0x0547F8 move.w d5,d7 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[5] & 0xFFFFu);       /* 0x0547FA move.w d5,d0 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[5]); /* 0x0547FC add.w d5,d5 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[0]); /* 0x0547FE add.w d0,d5 */
        a0 = 0x00054844u + (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)r->d[5] * 2u); /* 0x054800 lea.l $54844(pc,d5.w*2),a0 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a0);               /* 0x054806 move.w (a0)+,d5 */
        a0 += 2u;
        r->d[0] = 0u;                                                  /* 0x054808 moveq #$0,d0 */
        r->d[1] = rd32(m, a0);                                         /* 0x05480A move.l (a0),d1 */
        r->a[3] = a4 + 0x00A0u;                                        /* 0x05480C lea.l $a0(a4),a3 */
        push_long(m, r, 0x054816u);                                    /* 0x054810 jsr $47e10.l */
        if (sub_47E10(m, r) < 0)
            return -1;
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[7] & 0xFFFFu);       /* 0x054816 move.w d7,d5 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[5] & 0xFFFFu);       /* 0x054818 move.w d5,d0 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[5]); /* 0x05481A add.w d5,d5 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[0]); /* 0x05481C add.w d0,d5 */
        a0 = 0x0005487Au + (uint32_t)((uint32_t)(int32_t)(int16_t)(uint16_t)r->d[5] * 2u); /* 0x05481E lea.l $5487a(pc,d5.w*2),a0 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a0);               /* 0x054824 move.w (a0)+,d5 */
        a0 += 2u;
        r->d[0] = rd32(m, a4 + 0x08u);                                 /* 0x054826 movem.l $8(a4),d0-d2 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a4 + 0x10u);
        r->d[1] += rd32(m, a0);                                        /* 0x05482C add.l (a0),d1 */
        r->d[2] += 0x00000100u;                                        /* 0x05482E addi.l #$100,d2 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);       /* 0x054834 move.w $46(a4),d3 */
        r->a[3] = a4 + 0x00B0u;                                        /* 0x054838 lea.l $b0(a4),a3 */
        push_long(m, r, 0x054842u);                                    /* 0x05483C jsr $47e32.l */
        if (Gl_047E32(m, r) < 0)
            return -1;
        goto l_548B0;                                                  /* 0x054842 bra.b $548b0 */
    }

    /* 0x0547AA */
    r->d[5] = 0u;                                                      /* 0x0547AA moveq #$0,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);            /* 0x0547AC move.b $38(a4),d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] + 8u); /* 0x0547B0 addq.b #$8,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[5] >> 4); /* 0x0547B2 lsr.w #$4,d5 */
    r->a[0] = 0x000C1C08u;                                             /* 0x0547B4 lea.l $c1c08.l,a0 */
    push_long(m, r, 0x0547C0u);                                        /* 0x0547BA jsr $2db44.l */
    if (Gl_02DB44(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                            /* 0x0547C0 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, 0x00u);                                         /* 0x0547C6 clr.b $44(a4) */
    goto l_548B0;                                                      /* 0x0547CA bra.w $548b0 */

l_548B0:
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u);         /* 0x0548B0 movem.w $24(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x00C0u); /* 0x0548B6 addi.w #$c0,d0 */
    if ((uint16_t)r->d[0] > 0x0180u) {                                 /* 0x0548BA cmpi.w #$180,d0 ; 0x0548BE bhi.b $548ca */
        push_long(m, r, 0x0548D0u);                                    /* 0x0548CA jsr $30880.l */
        return -1;                          /* 0x030880 not translated */
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + 0x00E0u); /* 0x0548C0 addi.w #$e0,d1 */
    if ((uint16_t)r->d[1] > 0x01C0u) {                                 /* 0x0548C4 cmpi.w #$1c0,d1 ; 0x0548C8 bls.b $548d4 */
        push_long(m, r, 0x0548D0u);
        return -1;                          /* 0x030880 not translated */
    }
    /* 0x0548D4 */
    if ((int16_t)rd16(m, a4 + 0x36u) < 0) {                            /* 0x0548D4 tst.w $36(a4) ; 0x0548D8 bmi.b $548f4 */
        r->a[7] += 4u;                                                 /* 0x0548F4 rts */
        return 0;
    }
    if (rd32(m, a4 + 0x10u) == 0u)                                     /* 0x0548DA tst.l $10(a4) ; 0x0548DE bne.b $548e6 */
        return Gl_030738(m, r);                                        /* 0x0548E0 jmp $30738.l */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0004u;                       /* 0x0548E6 move.w #$4,d2 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u);            /* 0x0548EA move.b $44(a4),d4 */
    return Gl_03058A(m, r);                                            /* 0x0548EE jmp $3058a.l */
}
