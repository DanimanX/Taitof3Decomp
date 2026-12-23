/* ROM 0x04D51E: spawn 2 bouncing debris particles (A5+0x5798 slots) at A5+0x5E90/5DCA using A0+8 velocity table and RNG 0x001FFA. */
#include "kk_auto.h"

/* ROM 0x001FFA: advance secondary 16-bit PRNG at A5-0x1E40 and return new value in D0.w. */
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

/* ROM 0x04D1CE: find an expired particle slot in A5+0x5798 (48 x 0x20 bytes), initialize it with D0-D3 and handler D4.w, and tick remaining timers. */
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

int Kk_04D51E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t d7 = 0x00010000u;                                     /* 0x04D51E move.l #$10000,d7 */
    uint16_t d4w = (uint16_t)r->d[4];
    int32_t quo, rem;
    uint16_t remw, d0w;
    uint32_t d5, d6, a1;
    uint16_t cnt;

    {
        int32_t dividend = (int32_t)(uint32_t)rd16(m, a5 + 0x5E8Eu); /* 0x04D528..0x04D52A moveq #0,d0 ; move.w $5e8e(a5),d0 */
        int16_t divisor = (int16_t)d4w;
        quo = dividend / divisor;                                  /* 0x04D52E divs.w d4,d0 */
        rem = dividend % divisor;
        remw = (uint16_t)rem;
        if ((int16_t)(uint16_t)quo < 0) {                          /* 0x04D530..0x04D532 swap d0 ; bpl.b $4d536 */
            /* 0x04D534 (not run in this copy, not counted here: validated in another file) */
            remw = (uint16_t)(remw + d4w);
        }
    }

    d6 = rd32(m, a5 + 0x5DCAu + (uint32_t)(int32_t)(int16_t)remw * 4u); /* 0x04D536 move.l $5dca(a5,d0.w*4),d6 */
    d5 = (uint32_t)rd16(m, a5 + 0x5E90u) << 16;                    /* 0x04D53C..0x04D542 move.w $5e90(a5),d5 ; swap d5 ; clr.w d5 */
    r->d[5] = d5;
    r->d[6] = d6;
    a1 = rd32(m, a0 + 8u);                                         /* 0x04D544 movea.l $8(a0),a1 */

    push_long(m, r, 0x0004D54Cu);                                  /* 0x04D548 jsr $1ffa.w */
    sKk_001FFA(m, r);
    d0w = (uint16_t)((r->d[0] & 0x0038u) << 1);                    /* 0x04D54C..0x04D550 andi.w #$38,d0 ; add.w d0,d0 */
    a1 += (uint32_t)(int32_t)(int16_t)d0w;                         /* 0x04D552 adda.w d0,a1 */
    r->d[4] = set_word(r->d[4], (uint16_t)d7);                     /* 0x04D554 move.w d7,d4 */
    d7 = (d7 << 16) | (d7 >> 16);                                  /* 0x04D556 swap d7 */
    r->d[7] = d7;

    cnt = (uint16_t)d7;
    for (;;) {                                                     /* 0x04D558 bra.w $4d436 */
        uint32_t d0 = rd32(m, a1 + 0u);                            /* 0x04D436 movem.l (a1)+,d0-d3 */
        uint32_t d1 = rd32(m, a1 + 4u);
        uint32_t d2 = rd32(m, a1 + 8u);
        uint32_t d3 = rd32(m, a1 + 12u);
        a1 += 16u;
        if (rd8(m, a5 + 0x5E94u) != 0u) {                          /* 0x04D43A..0x04D43E tst.b $5e94(a5) ; beq.b $4d448 */
            uint16_t hi2 = (uint16_t)(-(int16_t)(d2 >> 16));
            d0 = (uint32_t)(-(int32_t)d0);                         /* 0x04D440 neg.l d0 */
            d2 = ((uint32_t)hi2 << 16) | (d2 & 0xFFFFu);           /* 0x04D442..0x04D446 swap d2 ; neg.w d2 ; swap d2 */
        }
        d2 += d5;                                                  /* 0x04D448 add.l d5,d2 */
        d3 = ((d3 & 0xFFFFu) << 16) + d6;                          /* 0x04D44A..0x04D44E swap d3 ; clr.w d3 ; add.l d6,d3 */
        d3 = (d3 << 16) | (d3 >> 16);                              /* 0x04D450 swap d3 */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        r->a[1] = a1;
        push_long(m, r, 0x0004D456u);                              /* 0x04D452 jsr $4d1ce(pc) */
        sKk_04D1CE(m, r);
        cnt = (uint16_t)(cnt - 1u);                                /* 0x04D456 dbra d7,$4d436 */
        r->d[7] = set_word(r->d[7], cnt);
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;                                                 /* 0x04D45A rts */
    return 0;
}
