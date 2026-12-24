/* ROM 0x04D7E2: clamp/scale camera bounds, stream visible BG strips via Kk_04D85E, and dispatch particle spawn callback. */
#include "kk_auto.h"

/* ROM 0x001FFA: advance the secondary 16-bit PRNG at A5-0x1E40 and return it in D0.w. */
static int sKk_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);                          /* 0x001FFA move.w -$1e40(a5),d0 */
    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630,d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553,d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #$2,d0 */
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0,-$1e40(a5) */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                                 /* 0x00200C rts */
    return 0;
}

/* ROM 0x04D1CE: find expired particle slot in A5+0x5798 (48 x 0x20 bytes), init it, and tick remaining timers. */
static int sKk_04D1CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] + 0x5798u;                               /* 0x04D1CE lea.l $5798(a5),a0 */
    uint16_t d7w = 0x002Fu;                                        /* 0x04D1D4 move.w #$2f,d7 */
    int found = 0;

    push_word(m, r, (uint16_t)r->d[7]);                            /* 0x04D1D2 move.w d7,-(a7) */
    for (;;) {
        uint16_t t = (uint16_t)(rd16(m, a0) - 1u);                 /* 0x04D1D8 subq.w #$1,(a0) */
        wr16(m, a0, t);
        if ((int16_t)t < 0) {                                      /* 0x04D1DA bmi.b $4d1e8 */
            found = 1;
            break;
        }
        a0 += 0x20u;                                               /* 0x04D1DC lea.l $20(a0),a0 */
        d7w = (uint16_t)(d7w - 1u);                                /* 0x04D1E0 dbra d7,$4d1d8 */
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    if (found) {
        uint32_t d0 = r->d[0];
        uint32_t d1 = r->d[1];
        uint32_t d2 = r->d[2];
        uint32_t d3 = r->d[3];
        uint16_t d4w = (uint16_t)r->d[4];

        wr16(m, a0, 0x002Fu);                                      /* 0x04D1E8 move.w #$2f,(a0) */
        wr16(m, a0 + 0x1Au, 0u);                                   /* 0x04D1EC clr.w $1a(a0) */
        wr16(m, a0 + 2u, 0u);                                      /* 0x04D1F0 clr.w $2(a0) */
        wr16(m, a0 + 0x1Eu, 0u);                                   /* 0x04D1F4 clr.w $1e(a0) */
        wr16(m, a0 + 0x1Cu, (uint16_t)d3);                         /* 0x04D1F8 move.w d3,$1c(a0) */
        d3 = (d3 << 16) | (d3 >> 16);                              /* 0x04D1FC swap d3 */
        wr16(m, a0 + 0x18u, (uint16_t)d3);                         /* 0x04D1FE move.w d3,$18(a0) */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)d2;                    /* 0x04D202 move.w d2,d3 */
        d3 = (d3 << 16) | (d3 >> 16);                              /* 0x04D204 swap d3 */
        d2 &= 0xFFFF0000u;                                         /* 0x04D206 clr.w d2 */
        d3 &= 0xFFFF0000u;                                         /* 0x04D208 clr.w d3 */
        wr32(m, a0 + 0x08u, d0);                                   /* 0x04D20A movem.l d0-d3,$8(a0) */
        wr32(m, a0 + 0x0Cu, d1);
        wr32(m, a0 + 0x10u, d2);
        wr32(m, a0 + 0x14u, d3);
        r->d[2] = d2;
        r->d[3] = d3;
        wr32(m, a0 + 4u, rd32(m, 0x0004D1B6u + (uint32_t)(int32_t)(int16_t)d4w * 4u)); /* 0x04D210 move.l $4d1b6(pc,d4.w*4),$4(a0) */
        for (;;) {
            a0 += 0x20u;                                           /* 0x04D21E lea.l $20(a0),a0 */
            d7w = (uint16_t)(d7w - 1u);                            /* 0x04D222 dbra d7,$4d218 */
            if (d7w == 0xFFFFu) {
                break;
            }
            {
                uint16_t cur = rd16(m, a0);
                if ((int16_t)cur >= 0) {                           /* 0x04D218..0x04D21C tst.w (a0) ; bmi ; subq.w #1,(a0) */
                    wr16(m, a0, (uint16_t)(cur - 1u));
                }
            }
        }
    }

    r->a[0] = a0;
    r->d[7] = set_word(r->d[7], rd16(m, r->a[7]));                 /* 0x04D226 move.w (a7)+,d7 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                                 /* 0x04D228 rts */
    return 0;
}

/* ROM 0x04D412: record A5+0x5E90 and return [D1.w-0x30, D1.w+0x30] in D0.w..D1.w. */
static int sKk_04D412(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w = (uint16_t)r->d[1];
    wr16(m, r->a[5] + 0x5E90u, d1w);                               /* 0x04D412 move.w d1,$5e90(a5) */
    r->d[0] = set_word(r->d[0], (uint16_t)(d1w - 0x0030u));        /* 0x04D416..0x04D418 move.w d1,d0 ; subi.w #$30,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(d1w + 0x0030u));        /* 0x04D41C addi.w #$30,d1 */
    r->a[7] += 4u;                                                 /* 0x04D420 rts */
    return 0;
}

/* ROM 0x04D422: record A5+0x5E90, unpack low/high words of D1 into ordered D0.w <= D1.w, and set A5+0x5E94 flag. */
static int sKk_04D422(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[1];
    uint32_t d1;
    uint16_t d1w;
    wr16(m, r->a[5] + 0x5E90u, d0w);                               /* 0x04D422 move.w d1,$5e90(a5) */
    r->d[0] = set_word(r->d[0], d0w);                              /* 0x04D426 move.w d1,d0 */
    d1 = (r->d[1] << 16) | (r->d[1] >> 16);                        /* 0x04D428 swap d1 */
    r->d[1] = d1;
    d1w = (uint16_t)d1;
    if ((int16_t)d0w > (int16_t)d1w) {                             /* 0x04D42A..0x04D430 cmp.w d1,d0 ; sgt.b $5e94(a5) ; ble.b $4d434 */
        uint32_t tmp = r->d[0];
        wr8(m, r->a[5] + 0x5E94u, 0xFFu);
        r->d[0] = r->d[1];                                         /* 0x04D432 exg.l d0,d1 */
        r->d[1] = tmp;
    } else {
        wr8(m, r->a[5] + 0x5E94u, 0x00u);
    }
    r->a[7] += 4u;                                                 /* 0x04D434 rts */
    return 0;
}

/* ROM 0x04D45C: effect callbacks of table 0x04D78E: 0x04D45C (stage 5 burst, else as 0x04D4F2), 0x04D4F2 (A0+8 list), 0x04D51E / 0x04D526
 * (2 / 1 random entries of the A0+8 list). 0x04D51A (6 entries) has no reference in the ROM: only entered with r->pc = 0x04D51A. */
static int sKk_04D45C(const f3mem_t *m, f3regs_t *r, uint32_t entry)
{
    const uint32_t a5 = r->a[5];

    switch (entry) {
    case 0x0004D45Cu: goto L_04D45C;
    case 0x0004D4F2u: goto L_04D4F2;
    case 0x0004D51Au: goto L_04D51A;
    case 0x0004D51Eu: goto L_04D51E;
    case 0x0004D526u: goto L_04D526;
    default: return -1;
    }

L_04D436:
    r->d[0] = rd32(m, r->a[1]); r->a[1] += 4u;                         /* 0x04D436 movem.l (a1)+, d0-d3 */
    r->d[1] = rd32(m, r->a[1]); r->a[1] += 4u;
    r->d[2] = rd32(m, r->a[1]); r->a[1] += 4u;
    r->d[3] = rd32(m, r->a[1]); r->a[1] += 4u;
    if (rd8(m, a5 + 0x5E94u) == 0u) goto L_04D448;                     /* 0x04D43A..0x04D43E tst.b $5e94(a5) ; beq.b $4d448 */
    r->d[0] = (uint32_t)(0u - r->d[0]);                                /* 0x04D440 neg.l d0 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x04D442 swap d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(0u - (uint16_t)r->d[2]));   /* 0x04D444 neg.w d2 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x04D446 swap d2 */
L_04D448:
    r->d[2] += r->d[5];                                                /* 0x04D448 add.l d5, d2 */
    r->d[3] = (r->d[3] >> 16) | (r->d[3] << 16);                       /* 0x04D44A swap d3 */
    r->d[3] = set_word(r->d[3], 0u);                                   /* 0x04D44C clr.w d3 */
    r->d[3] += r->d[6];                                                /* 0x04D44E add.l d6, d3 */
    r->d[3] = (r->d[3] >> 16) | (r->d[3] << 16);                       /* 0x04D450 swap d3 */
    push_long(m, r, 0x0004D456u);                                      /* 0x04D452 jsr $4d1ce(pc) */
    if (sKk_04D1CE(m, r) < 0) return -1;
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x04D456 dbra d7, $4d436 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_04D436;
    r->a[7] += 4u;                                                     /* 0x04D45A rts  */
    return 0;
L_04D45C:
    if (rd16(m, a5 + 0x45ACu) != 0x0005u) goto L_04D4F2;               /* 0x04D45C..0x04D462 cmpi.w #$5, $45ac(a5) ; bne.w $4d4f2 */
    r->d[4] = 3u;                                                      /* 0x04D466 moveq #$3, d4 */
    r->d[0] = 0x00008000u;                                             /* 0x04D468 move.l #$8000, d0 */
    r->d[1] = 0u;                                                      /* 0x04D46E moveq #$0, d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x5E90u));                /* 0x04D470 move.w $5e90(a5), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0008u)); /* 0x04D474 addq.w #$8, d2 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x04D476 swap d2 */
    r->d[2] = set_word(r->d[2], 0u);                                   /* 0x04D478 clr.w d2 */
    r->d[3] = 0x032E0F4Fu;                                             /* 0x04D47A move.l #$32e0f4f, d3 */
    push_long(m, r, 0x0004D484u);                                      /* 0x04D480 jsr $4d1ce(pc) */
    if (sKk_04D1CE(m, r) < 0) return -1;
    r->d[0] = (uint32_t)(0u - r->d[0]);                                /* 0x04D484 neg.l d0 */
    r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x5E90u));                /* 0x04D486 move.w $5e90(a5), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0008u)); /* 0x04D48A subq.w #$8, d2 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x04D48C swap d2 */
    r->d[2] = set_word(r->d[2], 0u);                                   /* 0x04D48E clr.w d2 */
    r->d[3] = 0x022E0F4Fu;                                             /* 0x04D490 move.l #$22e0f4f, d3 */
    push_long(m, r, 0x0004D49Au);                                      /* 0x04D496 jsr $4d1ce(pc) */
    if (sKk_04D1CE(m, r) < 0) return -1;
    r->d[4] = 4u;                                                      /* 0x04D49A moveq #$4, d4 */
    push_long(m, r, 0x0004D4A0u);                                      /* 0x04D49C jsr $1ffa.w */
    if (sKk_001FFA(m, r) < 0) return -1;
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);                    /* 0x04D4A0 move.w d0, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x000Fu)); /* 0x04D4A2 andi.w #$f, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0010u)); /* 0x04D4A6 addi.w #$10, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, a5 + 0x5E90u))); /* 0x04D4AA add.w $5e90(a5), d2 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x04D4AE swap d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);                    /* 0x04D4B0 move.w d0, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((int16_t)r->d[2] >> 2));    /* 0x04D4B2 asr.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x001Cu)); /* 0x04D4B4 andi.w #$1c, d2 */
    r->d[0] = 0u;                                                      /* 0x04D4B8 moveq #$0, d0 */
    r->d[1] = 0x00010000u;                                             /* 0x04D4BA move.l #$10000, d1 */
    r->d[3] = 0x022E0F50u;                                             /* 0x04D4C0 move.l #$22e0f50, d3 */
    push_long(m, r, 0x0004D4CAu);                                      /* 0x04D4C6 jsr $4d1ce(pc) */
    if (sKk_04D1CE(m, r) < 0) return -1;
    push_long(m, r, 0x0004D4CEu);                                      /* 0x04D4CA jsr $1ffa.w */
    if (sKk_001FFA(m, r) < 0) return -1;
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);                    /* 0x04D4CE move.w d0, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x000Fu)); /* 0x04D4D0 andi.w #$f, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0xFFE1u)); /* 0x04D4D4 addi.w #$ffe1, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, a5 + 0x5E90u))); /* 0x04D4D8 add.w $5e90(a5), d2 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x04D4DC swap d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);                    /* 0x04D4DE move.w d0, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((int16_t)r->d[2] >> 2));    /* 0x04D4E0 asr.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x001Cu)); /* 0x04D4E2 andi.w #$1c, d2 */
    r->d[0] = 0u;                                                      /* 0x04D4E6 moveq #$0, d0 */
    r->d[3] = 0x022E0F50u;                                             /* 0x04D4E8 move.l #$22e0f50, d3 */
    return sKk_04D1CE(m, r);                 /* 0x04D4EE jmp $4d1ce(pc) */
L_04D4F2:
    r->d[0] = 0u;                                                      /* 0x04D4F2 moveq #$0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x5E8Eu));                /* 0x04D4F4 move.w $5e8e(a5), d0 */
    {                                                                  /* 0x04D4F8 divs.w d4, d0 */
        const int32_t n = (int32_t)r->d[0], q = n / (int16_t)r->d[4];
        if (q == (int16_t)q) r->d[0] = ((uint32_t)(n % (int16_t)r->d[4]) << 16) | (uint16_t)q;
    }
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x04D4FA..0x04D4FC swap d0 ; bpl.b $4d500 */
    if ((int32_t)r->d[0] >= 0) goto L_04D500;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[4])); /* 0x04D4FE add.w d4, d0 */
L_04D500:
    r->d[5] = set_word(r->d[5], rd16(m, a5 + 0x5E90u));                /* 0x04D500 move.w $5e90(a5), d5 */
    r->d[5] = (r->d[5] >> 16) | (r->d[5] << 16);                       /* 0x04D504 swap d5 */
    r->d[5] = set_word(r->d[5], 0u);                                   /* 0x04D506 clr.w d5 */
    r->d[6] = rd32(m, a5 + 0x5DCAu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u); /* 0x04D508 move.l $5dca(a5, d0.w * 4), d6 */
    r->a[1] = rd32(m, r->a[0] + 0x8u);                                 /* 0x04D50E movea.l $8(a0), a1 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[1]));                     /* 0x04D512 move.w (a1)+, d7 */
    r->a[1] += 2u;
    r->d[4] = set_word(r->d[4], rd16(m, r->a[1]));                     /* 0x04D514 move.w (a1)+, d4 */
    r->a[1] += 2u;
    goto L_04D436;                                                     /* 0x04D516 bra.w $4d436 */
L_04D51A:
    r->d[7] = 5u;                                                      /* 0x04D51A moveq #$5, d7 */
    goto L_04D528;                                                     /* 0x04D51C bra.b $4d528 */
L_04D51E:
    r->d[7] = 0x00010000u;                                             /* 0x04D51E move.l #$10000, d7 */
    goto L_04D528;                                                     /* 0x04D524 bra.b $4d528 */
L_04D526:
    r->d[7] = 0u;                                                      /* 0x04D526 moveq #$0, d7 */
L_04D528:
    r->d[0] = 0u;                                                      /* 0x04D528 moveq #$0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x5E8Eu));                /* 0x04D52A move.w $5e8e(a5), d0 */
    {                                                                  /* 0x04D52E divs.w d4, d0 */
        const int32_t n = (int32_t)r->d[0], q = n / (int16_t)r->d[4];
        if (q == (int16_t)q) r->d[0] = ((uint32_t)(n % (int16_t)r->d[4]) << 16) | (uint16_t)q;
    }
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x04D530..0x04D532 swap d0 ; bpl.b $4d536 */
    if ((int32_t)r->d[0] >= 0) goto L_04D536;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[4])); /* 0x04D534 add.w d4, d0 */
L_04D536:
    r->d[6] = rd32(m, a5 + 0x5DCAu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u); /* 0x04D536 move.l $5dca(a5, d0.w * 4), d6 */
    r->d[5] = set_word(r->d[5], rd16(m, a5 + 0x5E90u));                /* 0x04D53C move.w $5e90(a5), d5 */
    r->d[5] = (r->d[5] >> 16) | (r->d[5] << 16);                       /* 0x04D540 swap d5 */
    r->d[5] = set_word(r->d[5], 0u);                                   /* 0x04D542 clr.w d5 */
    r->a[1] = rd32(m, r->a[0] + 0x8u);                                 /* 0x04D544 movea.l $8(a0), a1 */
    push_long(m, r, 0x0004D54Cu);                                      /* 0x04D548 jsr $1ffa.w */
    if (sKk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0038u)); /* 0x04D54C andi.w #$38, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x04D550 add.w d0, d0 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)r->d[0];                    /* 0x04D552 adda.w d0, a1 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[7]);                    /* 0x04D554 move.w d7, d4 */
    r->d[7] = (r->d[7] >> 16) | (r->d[7] << 16);                       /* 0x04D556 swap d7 */
    goto L_04D436;                                                     /* 0x04D558 bra.w $4d436 */
}

/* ROM 0x04D564: no-op callback for entry 4. */
static int sKk_04D564(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                                 /* 0x04D564 rts */
    return 0;
}

int Kk_04D7E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d0w, d1w, d2w, d3w, d4w;
    uint32_t d0, d1, a0, target1, target2;

    if (r->pc == 0x04D564u) { if (sKk_04D564(m, r) < 0) return -1; r->pc = rd32(m, r->a[7] - 4u); return 0; }   /* back at the address that its rts took */
    if (r->pc == 0x0004D51Au) {                                    /* the callback that no table refers to, called alone */
        const uint32_t ret = rd32(m, sp);
        if (sKk_04D45C(m, r, 0x0004D51Au) < 0) return -1;
        r->pc = ret;
        return 0;
    }
    r->a[7] = sp - 24u;                                            /* 0x04D7E2 movem.l d2-d7,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->d[4]);
    wr32(m, r->a[7] + 12u, r->d[5]);
    wr32(m, r->a[7] + 16u, r->d[6]);
    wr32(m, r->a[7] + 20u, r->d[7]);

    d4w = rd16(m, a5 + 0x4644u);                                   /* 0x04D7E6 move.w $4644(a5),d4 */
    r->d[4] = set_word(r->d[4], d4w);
    d0w = (uint16_t)r->d[0];
    d2w = (uint16_t)(d0w * 3u);                                    /* 0x04D7EA..0x04D7EE move.w d0,d2 ; add.w d0,d2 ; add.w d0,d2 */
    r->d[2] = set_word(r->d[2], d2w);
    a0 = 0x0004D78Eu + (uint32_t)((int32_t)(int16_t)d2w * 4);      /* 0x04D7F0 lea.l $4d78e(pc,d2.w*4),a0 */
    r->a[0] = a0;

    target1 = rd32(m, a0);                                         /* 0x04D7F4 jsr ([a0]) */
    push_long(m, r, 0x0004D7F8u);
    if (target1 == 0x0004D412u) {
        if (sKk_04D412(m, r) < 0) {
            return -1;
        }
    } else if (target1 == 0x0004D422u) {
        if (sKk_04D422(m, r) < 0) {
            return -1;
        }
    } else {
        return -1; /* not counted: impossible, the table holds only the handlers above */
    }

    d0 = r->d[0];
    d1 = r->d[1];
    d0w = (uint16_t)d0;
    d1w = (uint16_t)d1;

    d3w = rd16(m, a5 + 0x6156u);                                   /* 0x04D7F8 move.w $6156(a5),d3 */
    if ((int16_t)d0w <= (int16_t)d3w) {                            /* 0x04D7FC..0x04D800 cmp.w d3,d0 ; bgt.b $4d802 ; move.w d3,d0 */
        d0w = d3w;
    }
    if ((int16_t)d1w <= (int16_t)d3w) {                            /* 0x04D802..0x04D806 cmp.w d3,d1 ; bgt.b $4d808 ; move.w d3,d1 */
        d1w = d3w;
    }
    d3w = (uint16_t)(rd16(m, a5 + 0x6158u) + 0x0140u);             /* 0x04D808..0x04D80C move.w $6158(a5),d3 ; addi.w #$140,d3 */
    if ((int16_t)d0w >= (int16_t)d3w) {                            /* 0x04D810..0x04D814 cmp.w d3,d0 ; blt.b $4d816 ; move.w d3,d0 */
        d0w = d3w;
    }
    if ((int16_t)d1w >= (int16_t)d3w) {                            /* 0x04D816..0x04D81A cmp.w d3,d1 ; blt.b $4d81c ; move.w d3,d1 */
        d1w = d3w;
    }

    d0w = (uint16_t)(d0w + 0x003Cu);                               /* 0x04D81C addi.w #$3c,d0 */
    d1w = (uint16_t)(d1w + 0x003Cu);                               /* 0x04D820 addi.w #$3c,d1 */
    {
        uint16_t scale = rd16(m, a5 + 0x4656u);
        d0 = (uint32_t)d0w * (uint32_t)scale;                      /* 0x04D824 mulu.w $4656(a5),d0 */
        d1 = (uint32_t)d1w * (uint32_t)scale;                      /* 0x04D828 mulu.w $4656(a5),d1 */
    }
    d0 <<= 4;                                                      /* 0x04D82C asl.l #$4,d0 */
    d1 <<= 4;                                                      /* 0x04D82E asl.l #$4,d1 */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x04D830 swap d0 */
    d1 = (d1 << 16) | (d1 >> 16);                                  /* 0x04D832 swap d1 */

    d0w = (uint16_t)d0;
    d1w = (uint16_t)d1;
    d3w = (uint16_t)((int16_t)(uint16_t)(d0w + d1w) >> 6);         /* 0x04D834..0x04D838 move.w d0,d3 ; add.w d1,d3 ; asr.w #$6,d3 */
    wr16(m, a5 + 0x5E8Eu, d3w);                                    /* 0x04D83A move.w d3,$5e8e(a5) */

    d0w = (uint16_t)((uint16_t)(d0w + 0x0010u) >> 5);              /* 0x04D83E..0x04D846 addi.w #$10,d0 ; lsr.w #$5,d0 */
    d1w = (uint16_t)((uint16_t)(d1w - 0x0010u) >> 5);              /* 0x04D842..0x04D848 subi.w #$10,d1 ; lsr.w #$5,d1 */
    d0 = (d0 & 0xFFFF0000u) | d0w;
    d1 = (d1 & 0xFFFF0000u) | d1w;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[3] = set_word(r->d[3], d3w);

    if (d1w >= d0w) {                                              /* 0x04D84A..0x04D84C cmp.w d0,d1 ; bcs.b $4d852 */
        push_long(m, r, 0x0004D852u);                              /* 0x04D84E jsr $4d85e(pc) */
        if (Kk_04D85E(m, r) < 0) {
            return -1;
        }
    }

    target2 = rd32(m, r->a[0] + 4u);                               /* 0x04D852 jsr ([$4,a0]) */
    push_long(m, r, 0x0004D858u);
    if (target2 == 0x0004D564u) {
        if (sKk_04D564(m, r) < 0) return -1;
    } else if (target2 == 0x0004D56Cu) {
        if (Kk_04D56C(m, r) < 0) return -1;
    } else {                                                       /* 0x04D45C, 0x04D4F2, 0x04D51E or 0x04D526 */
        if (sKk_04D45C(m, r, target2) < 0) return -1;
    }

    r->d[2] = rd32(m, r->a[7] + 0u);                               /* 0x04D858 movem.l (a7)+,d2-d7 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->d[5] = rd32(m, r->a[7] + 12u);
    r->d[6] = rd32(m, r->a[7] + 16u);
    r->d[7] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;                                             /* 0x04D85C rts */
    return 0;
}
