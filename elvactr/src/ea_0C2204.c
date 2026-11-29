/* ROM 0x0C2204: (re)initialise the animation/pose block of the object at A4.
 * Entry variant of 0x0C2216: it picks the pose record A4+0x4E out of the
 * 3-long table at 0x0C21F8, caches it in A4+0x72 and A4+0xAE, copies the
 * current script/pose fields (A4+0x6A, A4+0x9C) into the "from" pair
 * (A4+0xA8/0xAA), zeroes the counters at A4+0x7C/0x7A/0x834, and when the
 * partner A3 is grabbing (A3+0x2 < 0 and the long at [A3+0xAE]+0xC has bit 14)
 * takes the pose from A3+0x82. It then samples the pose twice through
 * 0x0BFA46 to get the X/Y of the two frames, accumulates the deltas into
 * A4+0xA0/0xA4, and rebuilds the interpolation windows through 0x0BFA96,
 * 0x0C019E and 0x0C04A2. Body shared with 0x0C2216.
 *
 *   0C2204  movem.l d0-d5/a0/a3,-(a7)
 *   0C2208  move.w $4E(a4),d0
 *   0C220C  movea.l $0C21F8(pc,d0.w*4),a0
 *   0C2210  move.l a0,$72(a4)
 *   0C2214  bra.b $0C2226
 */
#include "ea_auto.h"

/* 0x0BFA46: read one frame slot of a pose record. Args at SP+4 (long record),
 * SP+8 (word index), SP+0xA (word flip). Writes back SP+4 = X, SP+6 = Y.
 * Every register is preserved. */
static void s_bfa46(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t e = r->a[7];
    uint32_t a0, d0, d1, d2;

    r->a[7] = e - 16u;                              /* 0x0BFA46 movem.l d0-d2/a0 */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);

    a0 = rd32(m, r->a[7] + 0x14u);                  /* 0x0BFA4A movea.l $14(a7),a0 */
    d0 = 0u;                                        /* 0x0BFA4E moveq #0,d0 */
    d1 = 0u;                                        /* 0x0BFA50 moveq #0,d1 */
    d2 = set_word(r->d[2], rd16(m, r->a[7] + 0x18u)); /* 0x0BFA52 move.w $18(a7),d2 */
    if ((int16_t)(uint16_t)d2 >= 0) {               /* 0x0BFA56 bmi */
        if ((uint16_t)d2 <= 3u &&                    /* 0x0BFA58 cmpi.w #$3/bhi */
            rd16(m, r->a[7] + 0x1Au) != 0u)          /* 0x0BFA5E tst.w/beq */
            d2 = set_word(d2, (uint16_t)((uint16_t)d2 ^ 1u)); /* 0x0BFA64 eori.w */
        d1 = set_word(d1, rd16(m, a0 + 0x0Au
                + 2u * (uint32_t)(int32_t)(int16_t)(uint16_t)d2)); /* 0x0BFA68 */
        d0 = (uint32_t)(int32_t)(int8_t)((d1 >> 8) & 0xFFu); /* 0x0BFA6C bfexts */
        d1 = set_word(d1, (uint16_t)(int16_t)(int8_t)(uint8_t)d1); /* 0x0BFA70 ext.w */
    }
    if (rd16(m, r->a[7] + 0x1Au) != 0u) {            /* 0x0BFA72 tst.w/beq */
        d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0)); /* 0x0BFA78 neg.w */
        d2 = set_word(d2, rd16(m, rd32(m, a0) + 2u)); /* 0x0BFA7A move.w ([a0],$2) */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 1u)); /* 0x0BFA80 */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 4)); /* 0x0BFA82 */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 1u)); /* 0x0BFA84 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d2)); /* 0x0BFA86 */
    }
    wr16(m, r->a[7] + 0x14u, (uint16_t)d0);          /* 0x0BFA88 */
    wr16(m, r->a[7] + 0x16u, (uint16_t)d1);          /* 0x0BFA8C */

    r->d[0] = rd32(m, r->a[7] + 0u);                 /* 0x0BFA90 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] = e + 4u;                                /* 0x0BFA94 rts */
}

/* Push the three 0x0BFA46 arguments, call it and pop its two word results. */
static void s_call_bfa46(const f3mem_t *m, f3regs_t *r, uint32_t ret,
                         uint32_t rec, uint16_t idx, uint16_t flip,
                         uint16_t *po0, uint16_t *po1)
{
    push_word(m, r, flip);
    push_word(m, r, idx);
    push_long(m, r, rec);
    push_long(m, r, ret);
    s_bfa46(m, r);                                   /* leaves a[7] at the long slot */
    *po0 = rd16(m, r->a[7]);                         /* move.w (a7)+,dN */
    r->a[7] += 2u;
    *po1 = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->a[7] += 4u;                                   /* addq.w #$4,a7 */
}

/* One half-step towards a target word: D0 = target - [A4+dst]; the positive
 * case adds -((-D0) >> 1), the negative case adds D0 >> 1. */
static void s_approach(const f3mem_t *m, uint32_t a4, uint16_t target, uint32_t dst)
{
    uint16_t y = rd16(m, a4 + dst);
    uint16_t d = (uint16_t)(target - y);

    if (d == 0u)
        return;
    if ((int16_t)d < 0) {
        y = (uint16_t)(y + (uint16_t)((int16_t)d >> 1));
    } else {
        uint16_t n = (uint16_t)(0u - d);
        n = (uint16_t)((int16_t)n >> 1);
        y = (uint16_t)(y - n);
    }
    wr16(m, a4 + dst, y);
}

/* 0x0BFA96: sample the five frame slots of the pose record A4+0x9C into the
 * X/Y pairs at A4+0xD2..0xE4. D3/D4 are scratch for the caller. */
static void s_bfa96(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    const uint32_t a4 = r->a[4];
    uint32_t d3, d4;
    uint16_t x, y;

    if (rd16(m, a4 + 0x0080u) == 0u) {               /* 0x0BFA96 tst.w/beq */
        r->a[7] = sp + 4u;                           /* 0x0BFB1E rts */
        return;
    }

    d3 = rd32(m, a4 + 0x009Cu);                      /* 0x0BFA9E */
    d4 = set_word(r->d[4], rd16(m, a4 + 0x006Au));   /* 0x0BFAA2 */
    r->d[4] = d4;

    s_call_bfa46(m, r, 0x000BFAB4u, d3, 0u, (uint16_t)d4, &x, &y); /* 0x0BFAAE */
    wr16(m, a4 + 0x00D2u, x);                        /* 0x0BFAB4 */
    wr16(m, a4 + 0x00D4u, y);                        /* 0x0BFAB8 */

    s_call_bfa46(m, r, 0x000BFACCU, d3, 1u, (uint16_t)d4, &x, &y); /* 0x0BFAC6 */
    wr16(m, a4 + 0x00D6u, x);                        /* 0x0BFACC */
    wr16(m, a4 + 0x00D8u, y);                        /* 0x0BFAD0 */

    s_call_bfa46(m, r, 0x000BFAE4u, d3, 2u, (uint16_t)d4, &x, &y); /* 0x0BFADE */
    wr16(m, a4 + 0x00DAu, x);                        /* 0x0BFAE4 */
    wr16(m, a4 + 0x00DCu, y);                        /* 0x0BFAE8 */

    s_call_bfa46(m, r, 0x000BFAFCu, d3, 3u, (uint16_t)d4, &x, &y); /* 0x0BFAF6 */
    wr16(m, a4 + 0x00DEu, x);                        /* 0x0BFAFC */
    wr16(m, a4 + 0x00E0u, y);                        /* 0x0BFB00 */

    s_call_bfa46(m, r, 0x000BFB14u, d3, 4u, (uint16_t)d4, &x, &y); /* 0x0BFB0E */
    wr16(m, a4 + 0x00E2u, x);                        /* 0x0BFB14 */
    wr16(m, a4 + 0x00E4u, y);                        /* 0x0BFB18 */

    r->a[7] = sp + 4u;                               /* 0x0BFB1E rts */
}

/* 0x0C019E: build the four interpolation windows A4+0xE6..0xF4 from the byte
 * pairs at [A4+0x9C]+0x18 and the two "to" corners A4+0xF6..0x102, then ease
 * the mirror coordinates A4+0x83E..0x844 towards them. */
static void s_c019e(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    const uint32_t a4 = r->a[4];
    uint32_t a0, d0, d1, d2, d3, d4;

    if (rd16(m, a4 + 0x0080u) == 0u)                 /* 0x0C019E tst.w/beq */
        goto L_C023A;

    a0 = rd32(m, a4 + 0x009Cu) + 0x18u;              /* 0x0C01A6 lea.l ([$9c,a4],$18) */
    d0 = ((uint32_t)(uint16_t)(int16_t)(int8_t)rd8(m, a0) << 16);
    a0 += 1u;                                        /* 0x0C01AE move.b (a0)+,d0 */
    d0 |= (uint16_t)(int16_t)(int8_t)rd8(m, a0);
    a0 += 1u;                                        /* 0x0C01B4 move.b (a0)+,d0 */
    d1 = ((uint32_t)(uint16_t)(int16_t)(int8_t)rd8(m, a0) << 16);
    a0 += 1u;                                        /* 0x0C01B8 */
    d1 |= (uint16_t)(int16_t)(int8_t)rd8(m, a0);
    a0 += 1u;                                        /* 0x0C01BE */
    d2 = ((uint32_t)(uint16_t)(int16_t)(int8_t)rd8(m, a0) << 16);
    a0 += 1u;                                        /* 0x0C01C2 */
    d2 |= (uint16_t)(int16_t)(int8_t)rd8(m, a0);
    a0 += 1u;                                        /* 0x0C01C8 */
    d3 = ((uint32_t)(uint16_t)(int16_t)(int8_t)rd8(m, a0) << 16);
    a0 += 1u;                                        /* 0x0C01CC */
    d3 |= (uint16_t)(int16_t)(int8_t)rd8(m, a0);     /* 0x0C01D2 */

    if (rd16(m, a4 + 0x006Au) != 0u) {               /* 0x0C01D6 tst.w/beq */
        /* memory-indirect preindexed EA: the long at A4+0x9C is a POINTER to
         * the pose record's descriptor (0x0EA1B4 -> 0x04FAE2), and its word
         * +2 is the cell width. */
        a0 = rd32(m, rd32(m, a4 + 0x009Cu));         /* 0x0C01DC movea.l ([$9c,a4]),a0 */
        d4 = set_word(0u, rd16(m, a0 + 0x0002u));    /* 0x0C01E2 */
        d4 = set_word(d4, (uint16_t)((uint16_t)d4 + 1u)); /* 0x0C01E6 */
        d4 = set_word(d4, (uint16_t)((uint16_t)d4 << 4)); /* 0x0C01E8 */
        d4 = set_word(d4, (uint16_t)((uint16_t)d4 - 1u)); /* 0x0C01EA */
        d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0)); /* 0x0C01EC */
        d2 = set_word(d2, (uint16_t)(0u - (uint16_t)d2)); /* 0x0C01EE */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d4)); /* 0x0C01F0 */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d4)); /* 0x0C01F2 */
        d0 = (d0 << 16) | (d0 >> 16);                /* 0x0C01F4 swap d0 */
        d2 = (d2 << 16) | (d2 >> 16);                /* 0x0C01F6 swap d2 */
        d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0)); /* 0x0C01F8 */
        d2 = set_word(d2, (uint16_t)(0u - (uint16_t)d2)); /* 0x0C01FA */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d4)); /* 0x0C01FC */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d4)); /* 0x0C01FE */
        r->d[4] = d4;
    }

    wr32(m, a4 + 0x00E6u, d0);                       /* 0x0C0200 */
    wr32(m, a4 + 0x00EAu, d1);                       /* 0x0C0204 */
    wr32(m, a4 + 0x00EEu, d2);                       /* 0x0C0208 */
    wr32(m, a4 + 0x00F2u, d3);                       /* 0x0C020C */

    d0 = set_word(0u, rd16(m, a4 + 0x00E2u));        /* 0x0C0210 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 3u)); /* 0x0C0214 */
    d0 = (d0 << 16) | (d0 >> 16);                    /* 0x0C0216 swap */
    d0 = set_word(d0, rd16(m, a4 + 0x00E2u));        /* 0x0C0218 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 3u)); /* 0x0C021C */

    d1 = set_word(0u, rd16(m, a4 + 0x00E4u));        /* 0x0C021E */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 6u)); /* 0x0C0222 */
    d1 = (d1 << 16) | (d1 >> 16);                    /* 0x0C0224 swap */
    d1 = set_word(d1, rd16(m, a4 + 0x00E4u));        /* 0x0C0226 */

    wr32(m, a4 + 0x00F6u, d0);                       /* 0x0C022A */
    wr32(m, a4 + 0x00FAu, d1);                       /* 0x0C022E */
    wr32(m, a4 + 0x00FEu, d0);                       /* 0x0C0232 */
    wr32(m, a4 + 0x0102u, d1);                       /* 0x0C0236 */

L_C023A:
    s_approach(m, a4, rd16(m, a4 + 0x00E6u), 0x00F6u); /* 0x0C023A */
    s_approach(m, a4, rd16(m, a4 + 0x00E8u), 0x00F8u); /* 0x0C025A */
    s_approach(m, a4, rd16(m, a4 + 0x00EAu), 0x00FAu); /* 0x0C027A */
    s_approach(m, a4, rd16(m, a4 + 0x00ECu), 0x00FCu); /* 0x0C029A */
    s_approach(m, a4, rd16(m, a4 + 0x00EEu), 0x00FEu); /* 0x0C02BA */
    s_approach(m, a4, rd16(m, a4 + 0x00F0u), 0x0100u); /* 0x0C02DA */
    s_approach(m, a4, rd16(m, a4 + 0x00F2u), 0x0102u); /* 0x0C02FA */
    s_approach(m, a4, rd16(m, a4 + 0x00F4u), 0x0104u); /* 0x0C031A */
    s_approach(m, a4, (uint16_t)(rd16(m, a4 + 0x00E6u)
                                 + rd16(m, a4 + 0x00A0u)), 0x083Eu); /* 0x0C033A */
    s_approach(m, a4, (uint16_t)(rd16(m, a4 + 0x00E8u)
                                 + rd16(m, a4 + 0x00A0u)), 0x0840u); /* 0x0C035E */
    s_approach(m, a4, (uint16_t)(rd16(m, a4 + 0x00EEu)
                                 + rd16(m, a4 + 0x00A0u)), 0x0842u); /* 0x0C0382 */
    s_approach(m, a4, (uint16_t)(rd16(m, a4 + 0x00F0u)
                                 + rd16(m, a4 + 0x00A0u)), 0x0844u); /* 0x0C03A6 */
    r->a[7] = sp + 4u;                               /* 0x0C03CA rts */
}

/* 0x0C04A2: refresh the sprite corner words A4+0x8E..0x94 for the current
 * pose, either from the byte pair at [A4+0x9C]+0x1C or, when that is empty,
 * from the 0x0BFA46 sample clamped to the A4+0xE6/0xEE and A4+0xE8/0xF0 box. */
static void s_c04a2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    const uint32_t a4 = r->a[4];
    uint32_t a0;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint16_t x, y;

    if (rd16(m, rd32(m, a4 + 0x0072u) + 0x000Cu) != 0u) { /* 0x0C04A2 tst.w/beq */
        a0 = rd32(m, a4 + 0x009Cu) + 0x1Cu;          /* 0x0C04AC lea.l */
        d0 = (uint16_t)(int16_t)(int8_t)rd8(m, a0);  /* 0x0C04B4 move.b (a0)+,d0 */
        a0 += 1u;
        d1 = (uint16_t)(int16_t)(int8_t)rd8(m, a0);  /* 0x0C04B6 */
        a0 += 1u;
        d2 = set_word(0u, rd16(m, a0));              /* 0x0C04B8 move.w (a0)+,d2 */
        a0 += 2u;
        d2 = set_word(d2, (uint16_t)(int16_t)(int8_t)(uint8_t)d2); /* 0x0C04BE ext.w d2 */

        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d1)); /* 0x0C04C0 */
        d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 1)); /* 0x0C04C2 asr.w */
        if (rd16(m, a4 + 0x006Au) != 0u) {           /* 0x0C04C4 tst.w/beq */
            a0 = rd32(m, rd32(m, a4 + 0x009Cu));     /* 0x0C04CA movea.l ([$9c,a4]),a0 */
            d1 = set_word(d1, rd16(m, a0 + 0x0002u)); /* 0x0C04D0 */
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x0C04D4 */
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 4)); /* 0x0C04D6 */
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u)); /* 0x0C04D8 */
            d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0)); /* 0x0C04DA neg.w */
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d1)); /* 0x0C04DC */
        }
        wr16(m, a4 + 0x008Eu, (uint16_t)d0);         /* 0x0C04DE */
        wr16(m, a4 + 0x0090u, (uint16_t)d2);         /* 0x0C04E2 */
        wr16(m, a4 + 0x0092u, (uint16_t)d0);         /* 0x0C04E6 */
        wr16(m, a4 + 0x0094u, (uint16_t)d2);         /* 0x0C04EA */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[7] = sp + 4u;                           /* 0x0C04EE rts */
        return;
    }

    d3 = set_word(r->d[3], rd16(m, rd32(m, a4 + 0x009Cu) + 0x0008u)); /* 0x0C04F0 */
    if ((uint16_t)d3 <= 3u && rd16(m, a4 + 0x006Au) != 0u) /* 0x0C04F8 cmpi/bhi */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 ^ 1u)); /* 0x0C0504 eori.w */
    r->d[3] = d3;

    s_call_bfa46(m, r, 0x000C0518u, rd32(m, a4 + 0x009Cu),
                 (uint16_t)d3, rd16(m, a4 + 0x006Au), &x, &y); /* 0x0C0512 */
    d0 = set_word(r->d[0], x);                       /* 0x0C0518 move.w (a7)+,d0 */
    d1 = set_word(r->d[1], y);                       /* 0x0C051A move.w (a7)+,d1 */

    d2 = set_word(r->d[2], rd16(m, a4 + 0x00E6u));   /* 0x0C051E */
    if ((int16_t)(uint16_t)d2 > (int16_t)rd16(m, a4 + 0x00EEu)) /* 0x0C0522 ble */
        d2 = set_word(d2, rd16(m, a4 + 0x00EEu));    /* 0x0C0528 */
    if ((int16_t)(uint16_t)d0 < (int16_t)(uint16_t)d2) /* 0x0C052C bge */
        d0 = set_word(d0, (uint16_t)d2);             /* 0x0C0530 */
    d2 = set_word(d2, rd16(m, a4 + 0x00E8u));        /* 0x0C0532 */
    if ((int16_t)(uint16_t)d2 >= (int16_t)rd16(m, a4 + 0x00F0u)) /* 0x0C0536 bge */
        ;                                            /* keep D2 = A4+0xE8 */
    else
        d2 = set_word(d2, rd16(m, a4 + 0x00F0u));    /* 0x0C053C */
    if ((int16_t)(uint16_t)d0 > (int16_t)(uint16_t)d2) /* 0x0C0540 ble */
        d0 = set_word(d0, (uint16_t)d2);             /* 0x0C0544 */

    wr16(m, a4 + 0x008Eu, (uint16_t)d0);             /* 0x0C0546 */
    wr16(m, a4 + 0x0090u, (uint16_t)d1);             /* 0x0C054A */

    if ((uint16_t)r->d[4] <= 3u) {                   /* 0x0C054E cmpi.w #$3/bhi */
        uint32_t d4 = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] ^ 1u));
        r->d[4] = d4;                                /* 0x0C0556 eori.w */
        s_call_bfa46(m, r, 0x000C056Au, rd32(m, a4 + 0x009Cu),
                     (uint16_t)d4, rd16(m, a4 + 0x006Au), &x, &y); /* 0x0C0564 */
        d0 = set_word(d0, x);                        /* 0x0C056A */
        d1 = set_word(d1, y);                        /* 0x0C056C */

        d2 = set_word(d2, rd16(m, a4 + 0x00E6u));    /* 0x0C0570 */
        if ((int16_t)(uint16_t)d2 > (int16_t)rd16(m, a4 + 0x00EEu)) /* 0x0C0574 */
            d2 = set_word(d2, rd16(m, a4 + 0x00EEu)); /* 0x0C057A */
        if ((int16_t)(uint16_t)d0 < (int16_t)(uint16_t)d2) /* 0x0C057E */
            d0 = set_word(d0, (uint16_t)d2);         /* 0x0C0582 */
        d2 = set_word(d2, rd16(m, a4 + 0x00E8u));    /* 0x0C0584 */
        if ((int16_t)(uint16_t)d2 >= (int16_t)rd16(m, a4 + 0x00F0u)) /* 0x0C0588 */
            ;
        else
            d2 = set_word(d2, rd16(m, a4 + 0x00F0u)); /* 0x0C058E */
        if ((int16_t)(uint16_t)d0 > (int16_t)(uint16_t)d2) /* 0x0C0592 */
            d0 = set_word(d0, (uint16_t)d2);         /* 0x0C0596 */
    }

    wr16(m, a4 + 0x0092u, (uint16_t)d0);             /* 0x0C0598 */
    wr16(m, a4 + 0x0094u, (uint16_t)d1);             /* 0x0C059C */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] = sp + 4u;                               /* 0x0C05A0 rts */
}

int Ea_0C2204(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    const uint32_t a3 = r->a[3];
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t a0;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3 = r->d[3], d4 = r->d[4];
    uint16_t x, y;

    r->a[7] = sp - 32u;                              /* 0x0C2204 movem.l d0-d5/a0/a3 */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->a[0]);
    wr32(m, r->a[7] + 28u, r->a[3]);

    d0 = set_word(r->d[0], rd16(m, a4 + 0x004Eu));   /* 0x0C2208 */
    a0 = rd32(m, 0x000C21F8u + 4u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0); /* 0x0C220C */
    wr32(m, a4 + 0x0072u, a0);                       /* 0x0C2210 */
    wr16(m, a4 + 0x00A8u, rd16(m, a4 + 0x006Au));    /* 0x0C2226 */
    wr32(m, a4 + 0x00AAu, rd32(m, a4 + 0x009Cu));    /* 0x0C222C */
    wr16(m, a4 + 0x007Cu, 0u);                       /* 0x0C2232 */
    wr16(m, a4 + 0x0080u, 0xFFFFu);                  /* 0x0C2236 */
    wr32(m, a4 + 0x0076u, rd32(m, a0 + 0x0008u));    /* 0x0C223C */
    a0 = rd32(m, rd32(m, a4 + 0x0072u));             /* 0x0C2242 movea.l ([$72,a4]),a0: read the
                                                      * pose-table pointer at A4+0x72, then the
                                                      * long it addresses */
    wr16(m, a4 + 0x007Eu, 0xFFFFu);                  /* 0x0C2248 */
    wr16(m, a4 + 0x0834u, 0u);                       /* 0x0C224E */
    wr16(m, a4 + 0x007Au, 0u);                       /* 0x0C2252 */
    d4 = 0u;                                         /* 0x0C2256 moveq #0,d4 */

    if ((int16_t)rd16(m, a3 + 0x0002u) < 0) {        /* 0x0C2258 tst.w/bpl */
        if (rd32(m, rd32(m, a3 + 0x00AEu) + 0x000Cu) & 0x4000u) { /* 0x0C2268 */
            d4 = 0xFFu;                              /* 0x0C2278 moveq #$ff,d4 */
            d3 = set_word(d3, rd16(m, a3 + 0x0082u)); /* 0x0C227A */
        }
    }

    wr16(m, a4 + 0x0082u, (uint16_t)d3);             /* 0x0C227E */
    d3 = (uint32_t)((int32_t)(int16_t)(uint16_t)d3 * 16); /* 0x0C2282 muls.w #$10,d3 */
    a0 += (uint32_t)(int16_t)(uint16_t)d3;           /* 0x0C2286 adda.w d3,a0 */
    wr32(m, a4 + 0x00AEu, a0);                       /* 0x0C2288 */
    a0 = rd32(m, a0);                                /* 0x0C228C movea.l (a0),a0 */
    wr32(m, a4 + 0x009Cu, a0);                       /* 0x0C228E */
    wr16(m, a4 + 0x0084u, rd16(m, a0 + 0x0004u));    /* 0x0C2292 */
    if (d4 != 0u) {                                  /* 0x0C2298 tst.w/beq */
        wr16(m, a4 + 0x0084u, rd16(m, a3 + 0x0084u)); /* 0x0C229C */
        d0 = set_word(d0, rd16(m, a4 + 0x0004u));    /* 0x0C22A2 */
        if ((uint16_t)d0 != rd16(m, a5 + 0x097Eu))   /* 0x0C22A6 beq */
            wr16(m, a4 + 0x0084u,
                 (uint16_t)(rd16(m, a4 + 0x0084u) + 1u)); /* 0x0C22AC */
    }

    wr16(m, a4 + 0x007Cu, 0u);                       /* 0x0C22B0 */
    d4 = 4u;                                         /* 0x0C22B4 moveq #$4,d4 */

    /* 0x0C22B6..0x0C22CA: first sample against the 0xA8/0xAA script */
    s_call_bfa46(m, r, 0x000C22C6u, rd32(m, a4 + 0x00AAu), (uint16_t)d4,
                 rd16(m, a4 + 0x00A8u), &x, &y);
    d0 = set_word(d0, x);                            /* 0x0C22C6 move.w (a7)+,d0 */
    d1 = set_word(d1, y);                            /* 0x0C22C8 move.w (a7)+,d1 */

    /* 0x0C22CC..0x0C22E4: second sample against the new pose */
    s_call_bfa46(m, r, 0x000C22DCu, rd32(m, a4 + 0x009Cu), (uint16_t)d4,
                 rd16(m, a4 + 0x006Au), &x, &y);
    d2 = set_word(d2, x);                            /* 0x0C22DC */
    d3 = set_word(d3, y);                            /* 0x0C22DE */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - (uint16_t)d2)); /* 0x0C22E2 sub.w */
    wr16(m, a4 + 0x00A0u,
         (uint16_t)(rd16(m, a4 + 0x00A0u) + (uint16_t)d0)); /* 0x0C22E4 */

    d4 = 2u;                                         /* 0x0C22E8 moveq #$2,d4 */
    d1 = set_word(d1, rd16(m, a4 + 0x00F4u));        /* 0x0C22EA */
    s_call_bfa46(m, r, 0x000C22FEu, rd32(m, a4 + 0x009Cu), (uint16_t)d4,
                 rd16(m, a4 + 0x006Au), &x, &y);     /* 0x0C22F8 */
    d2 = set_word(d2, x);                            /* 0x0C22FE */
    d3 = set_word(d3, y);                            /* 0x0C2300 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - (uint16_t)d3)); /* 0x0C2304 sub.w */
    wr16(m, a4 + 0x00A4u,
         (uint16_t)(rd16(m, a4 + 0x00A4u) + (uint16_t)d1)); /* 0x0C2306 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;

    push_long(m, r, 0x000C230Eu);                    /* 0x0C230A bsr.w $bfa96 */
    s_bfa96(m, r);
    push_long(m, r, 0x000C2312u);                    /* 0x0C230E bsr.w $c019e */
    s_c019e(m, r);
    push_long(m, r, 0x000C2316u);                    /* 0x0C2312 bsr.w $c04a2 */
    s_c04a2(m, r);

    (void)d0;                                        /* 0x0C2316 moveq #$ff,d0 */
    r->d[0] = rd32(m, r->a[7] + 0u);                 /* 0x0C2318 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[3] = rd32(m, r->a[7] + 28u);
    r->a[7] = sp + 4u;                               /* 0x0C231C rts */
    return 0;
}
