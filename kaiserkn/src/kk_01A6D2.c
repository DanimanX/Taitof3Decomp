/* ROM 0x01A6D2: attempt close-range throw via 0x007A58 (to 0x01AE40) or execute move 0x25/0x1B via 0x005B6E. */
#include "kk_auto.h"

/* ROM 0x005B7C: initialize fighter attack/move state A2 with D7.w AI-check limit and loop until cancelled/done, exiting via jmp ($78(A2)). */
static int sKk_005B7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w;

    push_long(m, r, 0x00005B80u);                                  /* 0x005B7C jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x00005B84u);                                  /* 0x005B80 jsr $76f0(pc) */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x005B84 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x005B88 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x005B8C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x005B90 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x005B94 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x005B98 move.w #$b,$10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x005B9E clr.w $54(a2) */

    for (;;) {
        d0w = rd16(m, a2 + 0x62u);                                 /* 0x005BA2 move.w $62(a2),d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w < (int16_t)(uint16_t)r->d[7]) {           /* 0x005BA6..0x005BA8 cmp.w d7,d0 ; bge.b $5bb6 */
            push_long(m, r, r->d[7]);                              /* 0x005BAA movem.l d7,-(a7) */
            push_long(m, r, 0x00005BB2u);                          /* 0x005BAE jsr $6a32(pc) */
            if (Kk_006A32(m, r) < 0) {
                /* 0x01AF94 (no capture reaches it yet, not counted) */
            return -1;
            }
            r->d[7] = rd32(m, r->a[7]);                            /* 0x005BB2 movem.l (a7)+,d7 */
            r->a[7] += 4u;
        }

        if ((rd8(m, a2 + 1u) & 0x20u) != 0u ||                     /* 0x005BB6..0x005BBC btst.b #$5,$1(a2) ; bne.b $5bc4 */
            rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x005BBE..0x005BC2 tst.w $5e(a2) ; beq.b $5bea */
            wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));  /* 0x005BC4 bclr.b #$5,$1(a2) */
            wr16(m, a2 + 0x5Cu, 0u);                               /* 0x005BCA clr.w $5c(a2) */
            wr16(m, a2 + 0x5Eu, 0u);                               /* 0x005BCE clr.w $5e(a2) */
            wr16(m, a2 + 0x9Au, 0u);                               /* 0x005BD2 clr.w $9a(a2) */
            if ((rd8(m, a2) & 0x40u) != 0u) {                      /* 0x005BD6..0x005BDC btst.b #$6,$0(a2) ; beq.b $5be4 */
                wr16(m, a2 + 0x9Au, 0x0032u);                      /* 0x005BDE move.w #$32,$9a(a2) */
            }
            r->a[0] = rd32(m, a2 + 0x78u);                         /* 0x005BE4 movea.l $78(a2),a0 */
            { r->pc = r->a[0]; return 0; }                                              /* 0x005BE8 jmp (a0) (stack untouched) */
        }

        /* 0x005BEA (no capture reaches it yet, not counted) */
        push_long(m, r, 0x00005BEEu);                              /* 0x005BEA jsr $66de(pc) */
        if (Kk_0066DE(m, r) < 0) {
            /* 0x01AF94 (no capture reaches it yet, not counted) */
            return -1;
        }
    }
}

/* ROM 0x007A58: check throw eligibility against opponent A3 = A2+0x6C and return 0+ (with table ptr in A1) or -1. */
static int sKk_007A58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = rd32(m, a2 + 0x6Cu);                             /* 0x007A58 movea.l $6c(a2),a3 */
    uint8_t d1b;
    uint16_t d0w;
    uint32_t a1;

    r->a[3] = a3;
    if ((rd8(m, a3 + 0u) & 0x80u) != 0u) {                         /* 0x007A5C..0x007A62 */
        /* 0x007A54 (no capture reaches it yet, not counted) */
        r->d[0] = 0xFFFFFFFFu;
        r->a[7] += 4u;
        return 0;
    }
    if ((rd8(m, a3 + 0u) & 0x10u) != 0u && rd16(m, a3 + 0x1Au) != 0u) { /* 0x007A64..0x007A70 */
        /* 0x007A54 (no capture reaches it yet, not counted) */
        r->d[0] = 0xFFFFFFFFu;
        r->a[7] += 4u;
        return 0;
    }
    if ((uint16_t)r->d[1] != 3u && (rd8(m, a3 + 1u) & 0x04u) != 0u) { /* 0x007A72..0x007A7E */
        /* 0x007A54 (no capture reaches it yet, not counted) */
        r->d[0] = 0xFFFFFFFFu;
        r->a[7] += 4u;
        return 0;
    }
    if ((rd8(m, a3 + 0u) & 0x04u) != 0u || rd16(m, a3 + 0xA6u) != 0u) { /* 0x007A80..0x007A8C */
        /* 0x007A54 (no capture reaches it yet, not counted) */
        r->d[0] = 0xFFFFFFFFu;
        r->a[7] += 4u;
        return 0;
    }
    if ((uint16_t)r->d[1] != 0u) {                                 /* 0x007A8E..0x007A90 */
        /* 0x007AC8 (no capture reaches it yet, not counted) */
        return -1;
    }

    d1b = (uint8_t)((~rd8(m, a2 + 0x67u)) & 0x0Fu);                /* 0x007A92..0x007A98 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    if (d1b == 4u) {                                               /* 0x007A9C..0x007AA0 */
        wr8(m, a2 + 0x0Cu, (uint8_t)(rd8(m, a2 + 0x0Cu) & ~0x01u));/* 0x007AB8 bclr.b #$0,$c(a2) */
        wr8(m, a3 + 0x84u, (uint8_t)(rd8(m, a3 + 0x84u) | 0x01u)); /* 0x007ABE bset.b #$0,$84(a3) */
    } else if (d1b == 8u) {                                        /* 0x007AA2..0x007AA6 */
        /* 0x007AA8 (no capture reaches it yet, not counted) */
        wr8(m, a2 + 0x0Cu, (uint8_t)(rd8(m, a2 + 0x0Cu) | 0x01u));
        wr8(m, a3 + 0x84u, (uint8_t)(rd8(m, a3 + 0x84u) & ~0x01u));
    } else {
        r->d[0] = 0xFFFFFFFFu;                                     /* 0x007A54 moveq #-1,d0 */
        r->a[7] += 4u;                                             /* 0x007A56 rts */
        return 0;
    }

    push_word(m, r, rd16(m, a3 + 0x14u));                          /* 0x007B4A move.w $14(a3),-(a7) */
    push_long(m, r, 0x00007B52u);                                  /* 0x007B4E jsr $b98.w */
    if (Kk_000B98(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x007B52 addq.l #$2,a7 */

    push_word(m, r, 0x0010u);                                      /* 0x007B54 move.w #$10,-(a7) */
    push_long(m, r, 0x00007B5Cu);                                  /* 0x007B58 jsr $b56.w */
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x007B5C addq.l #$2,a7 */

    wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) & ~0x10u));          /* 0x007B5E bclr.b #$4,$2(a2) */
    wr16(m, a3 + 0x12u, 0x0010u);                                  /* 0x007B64 move.w #$10,$12(a3) */
    if (rd16(m, a3 + 0x14u) != 6u) {                               /* 0x007B6A..0x007B70 */
        /* 0x007B72 (no capture reaches it yet, not counted) */
        wr16(m, a3 + 0x12u, (uint16_t)(rd16(m, a3 + 0x12u) + 2u));
    }

    a1 = rd32(m, 0x0008B250u + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 4)); /* 0x007B76..0x007B7C */
    d0w = rd16(m, a3 + 0x56u);                                     /* 0x007B80 move.w $56(a3),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    a1 = rd32(m, a1 + (uint32_t)((int32_t)(int16_t)d0w * 4));      /* 0x007B84 movea.l (a1,d0.w*4),a1 */
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x007B88 rts */
    return 0;
}

int Kk_01A6D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w;

    push_long(m, r, 0x0001A6D6u);                                  /* 0x01A6D2 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }
    d0w = (uint16_t)r->d[0];
    if ((int16_t)d0w <= 0x003E) {                                  /* 0x01A6D6..0x01A6DA cmpi.w #$3e,d0 ; bgt.b $1a6ea */
        r->d[0] = 0x00000019u;                                     /* 0x01A6DC moveq #$19,d0 */
        r->d[1] = 0u;                                              /* 0x01A6DE moveq #$0,d1 */
        push_long(m, r, 0x0001A6E4u);                              /* 0x01A6E0 jsr $7a58.w */
        if (sKk_007A58(m, r) < 0) {
            /* 0x01AF94 (no capture reaches it yet, not counted) */
            return -1;
        }
        if ((int16_t)(uint16_t)r->d[0] >= 0) {                     /* 0x01A6E4..0x01A6E6 tst.w d0 ; bpl.w $1ae40 */
            uint32_t a3 = r->a[3];
            wr16(m, a3 + 0x0Cu, rd16(m, a2 + 0x0Cu));              /* 0x01AE40 move.w $c(a2),$c(a3) */
            wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u)); /* 0x01AE46 eori.w #$100,$c(a2) */
            wr16(m, a3 + 0x1Au, 0x0028u);                          /* 0x01AE4C move.w #$28,$1a(a3) */
            wr16(m, a2 + 0x5Au, 0x004Au);                          /* 0x01AE52 move.w #$4a,$5a(a2) */
            wr16(m, a3 + 0x5Au, 0u);                               /* 0x01AE58 clr.w $5a(a3) */
            wr16(m, a2 + 0x10u, 0x000Bu);                          /* 0x01AE5C move.w #$b,$10(a2) */
            wr16(m, a3 + 0x10u, 0x000Au);                          /* 0x01AE62 move.w #$a,$10(a3) */
            wr16(m, a2 + 0xB0u, 0xFFF4u);                          /* 0x01AE68 move.w #$fff4,$b0(a2) */
            wr16(m, a2 + 0xB2u, 0x000Cu);                          /* 0x01AE6E move.w #$c,$b2(a2) */
            wr32(m, a2 + 0xB8u, 0u);                               /* 0x01AE74 clr.l $b8(a2) */
            wr16(m, a3 + 0x1Eu, 0u);                               /* 0x01AE78 clr.w $1e(a3) */
            push_long(m, r, 0u);                                   /* 0x01AE7C move.l #$0,-(a7) */
            wr32(m, a2 + 0xB8u, 0u);                               /* 0x01AE82 clr.l $b8(a2) */

            push_long(m, r, 0x0001AF2Au);                          /* 0x01AE86..0x01AF26 bra.w $1af26 ; jsr $66d0.w */
            if (Kk_0066D0(m, r) < 0) {
                /* 0x01AF94 (no capture reaches it yet, not counted) */
            return -1;
            }
            push_long(m, r, r->d[0]);                              /* 0x01AF2A movem.l d0,-(a7) */
            r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x14u));      /* 0x01AF2E move.w $14(a3),d0 */
            push_long(m, r, 0x0001AF38u);                          /* 0x01AF32 jsr $7c2e.l */
            if (Kk_007C2E(m, r) < 0) {
                /* 0x01AF94 (no capture reaches it yet, not counted) */
            return -1;
            }
            r->d[0] = rd32(m, r->a[7]);                            /* 0x01AF38 movem.l (a7)+,d0 */
            r->a[7] += 4u;
            wr8(m, a3 + 0u, (uint8_t)(rd8(m, a3 + 0u) | 0x04u));   /* 0x01AF3C bset.b #$2,$0(a3) */
            wr8(m, a3 + 0u, (uint8_t)(rd8(m, a3 + 0u) | 0x01u));   /* 0x01AF42 bset.b #$0,$0(a3) */
            wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) | 0x04u));   /* 0x01AF48 bset.b #$2,$2(a2) */
            wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x01u));  /* 0x01AF4E bclr.b #$0,$3(a2) */
            wr32(m, a3 + 4u, rd32(m, a2 + 4u));                    /* 0x01AF54 move.l $4(a2),$4(a3) */
            wr32(m, a2 + 0x34u, 0u);                               /* 0x01AF5A clr.l $34(a2) */
            wr32(m, a2 + 0x38u, 0u);                               /* 0x01AF5E clr.l $38(a2) */
            wr32(m, a2 + 0x3Cu, 0u);                               /* 0x01AF62 clr.l $3c(a2) */
            wr32(m, a2 + 0x40u, 0u);                               /* 0x01AF66 clr.l $40(a2) */
            wr16(m, a2 + 0x62u, 0u);                               /* 0x01AF6A clr.w $62(a2) */
            wr16(m, a2 + 0xA8u, 0x0030u);                          /* 0x01AF6E move.w #$30,$a8(a2) */
            r->d[5] = 0u;                                          /* 0x01AF74 moveq #$0,d5 */
            wr16(m, a2 + 0x1Eu, 0u);                               /* 0x01AF76 clr.w $1e(a2) */
            r->d[7] = 0u;                                          /* 0x01AF7A moveq #$0,d7 */
            if (rd16(m, a2 + 0x5Eu) != 0u) {                       /* 0x01AF7C..0x01AF80 tst.w $5e(a2) ; beq.b $1af94 */
                wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x01u)); /* 0x01AF82 bclr.b #$0,$3(a2) */
                wr16(m, a2 + 0x5Eu, 0u);                           /* 0x01AF88 clr.w $5e(a2) */
                wr16(m, a2 + 0xA8u, 0u);                           /* 0x01AF8C clr.w $a8(a2) */
                return 0;                                          /* 0x01AF90 bra.w $1a0ea (exits to dispatcher) */
            }
            /* 0x01AF94 (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    push_long(m, r, r->d[0]);                                      /* 0x01A6EA movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00B0u);                          /* 0x01A6EE move.w #$b0,d0 */
    push_long(m, r, 0x0001A6F8u);                                  /* 0x01A6F2 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01A6F8 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x0001A700u);                                  /* 0x01A6FC jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x0001A704u);                                  /* 0x01A700 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    if ((int16_t)(uint16_t)r->d[0] > 0x0048) {                     /* 0x01A704..0x01A708 cmpi.w #$48,d0 ; ble.b $1a714 */
        wr16(m, a2 + 0x5Au, 0x0025u);                              /* 0x01A70A move.w #$25,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x001Bu);                              /* 0x01A714 move.w #$1b,$5a(a2) */
    }

    r->d[7] = 4u;                                                  /* 0x01A710 / 0x01A71A jmp $5b6e.w -> 0x005B6E moveq #$4,d7 */
    return sKk_005B7C(m, r);
}
