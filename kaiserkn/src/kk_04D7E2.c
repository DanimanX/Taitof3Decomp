/* ROM 0x04D7E2: clamp/scale camera bounds, stream visible BG strips via Kk_04D85E, and dispatch particle spawn callback. */
#include "kk_auto.h"

/* 0x001FFA (no capture reaches it yet, not counted) */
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

/* ROM 0x04D45C: spawn particles for entry 0 (stage 5 special burst or A0+8 table). */
static int sKk_04D45C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if (rd16(m, a5 + 0x45ACu) == 5u) {                             /* 0x04D45C..0x04D462 cmpi.w #$5,$45ac(a5) ; bne.w $4d4f2 */
        /* 0x04D466 (no capture reaches it yet, not counted) */
        uint16_t base_x = rd16(m, a5 + 0x5E90u);
        uint16_t rnd, x_off;
        r->d[4] = 3u;
        r->d[0] = 0x00008000u;
        r->d[1] = 0u;
        r->d[2] = (uint32_t)(uint16_t)(base_x + 8u) << 16;
        r->d[3] = 0x032E0F4Fu;
        push_long(m, r, 0x0004D484u);
        sKk_04D1CE(m, r);

        r->d[0] = (uint32_t)(-(int32_t)r->d[0]);
        r->d[2] = (uint32_t)(uint16_t)(base_x - 8u) << 16;
        r->d[3] = 0x022E0F4Fu;
        push_long(m, r, 0x0004D49Au);
        sKk_04D1CE(m, r);

        r->d[4] = 4u;
        push_long(m, r, 0x0004D4A0u);
        sKk_001FFA(m, r);
        rnd = (uint16_t)r->d[0];
        x_off = (uint16_t)((rnd & 0x000Fu) + 0x0010u + base_x);
        r->d[2] = ((uint32_t)x_off << 16) | (uint16_t)(((int16_t)rnd >> 2) & 0x001Cu);
        r->d[0] = 0u;
        r->d[1] = 0x00010000u;
        r->d[3] = 0x022E0F50u;
        push_long(m, r, 0x0004D4CAu);
        sKk_04D1CE(m, r);

        push_long(m, r, 0x0004D4CEu);
        sKk_001FFA(m, r);
        rnd = (uint16_t)r->d[0];
        x_off = (uint16_t)((rnd & 0x000Fu) + 0xFFE1u + base_x);
        r->d[2] = ((uint32_t)x_off << 16) | (uint16_t)(((int16_t)rnd >> 2) & 0x001Cu);
        r->d[0] = 0u;
        r->d[3] = 0x022E0F50u;
        return sKk_04D1CE(m, r);
    } else {
        uint16_t d4w = (uint16_t)r->d[4];
        int32_t dividend = (int32_t)(uint32_t)rd16(m, a5 + 0x5E8Eu); /* 0x04D4F2..0x04D4F4 moveq #0,d0 ; move.w $5e8e(a5),d0 */
        int16_t divisor = (int16_t)d4w;
        int32_t quo = dividend / divisor;                          /* 0x04D4F8 divs.w d4,d0 */
        int16_t rem = (int16_t)(dividend % divisor);
        uint32_t d5, d6, a1;
        uint16_t d7w;
        if ((int16_t)(uint16_t)quo < 0) {                          /* 0x04D4FA..0x04D4FC swap d0 ; bpl.b $4d500 */
            rem = (int16_t)(rem + divisor);                        /* 0x04D4FE add.w d4,d0 */
        }
        d5 = (uint32_t)rd16(m, a5 + 0x5E90u) << 16;                /* 0x04D500..0x04D506 */
        d6 = rd32(m, a5 + 0x5DCAu + (uint32_t)(int32_t)rem * 4u);  /* 0x04D508 move.l $5dca(a5,d0.w*4),d6 */
        a1 = rd32(m, r->a[0] + 8u);                                /* 0x04D50E movea.l $8(a0),a1 */
        d7w = rd16(m, a1);                                         /* 0x04D512 move.w (a1)+,d7 */
        d4w = rd16(m, a1 + 2u);                                    /* 0x04D514 move.w (a1)+,d4 */
        a1 += 4u;
        r->d[4] = set_word(r->d[4], d4w);
        r->d[5] = d5;
        r->d[6] = d6;
        r->d[7] = set_word(r->d[7], d7w);
        for (;;) {                                                 /* 0x04D516 bra.w $4d436 */
            uint32_t d0 = rd32(m, a1 + 0u);                        /* 0x04D436 movem.l (a1)+,d0-d3 */
            uint32_t d1 = rd32(m, a1 + 4u);
            uint32_t d2 = rd32(m, a1 + 8u);
            uint32_t d3 = rd32(m, a1 + 12u);
            a1 += 16u;
            if (rd8(m, a5 + 0x5E94u) != 0u) {                      /* 0x04D43A..0x04D43E tst.b $5e94(a5) ; beq.b $4d448 */
                uint16_t hi2 = (uint16_t)(-(int16_t)(d2 >> 16));
                d0 = (uint32_t)(-(int32_t)d0);                     /* 0x04D440 neg.l d0 */
                d2 = ((uint32_t)hi2 << 16) | (d2 & 0xFFFFu);       /* 0x04D442..0x04D446 swap d2 ; neg.w d2 ; swap d2 */
            }
            d2 += d5;                                              /* 0x04D448 add.l d5,d2 */
            d3 = ((d3 & 0xFFFFu) << 16) + d6;                      /* 0x04D44A..0x04D44E */
            d3 = (d3 << 16) | (d3 >> 16);                          /* 0x04D450 swap d3 */
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->d[3] = d3;
            r->a[1] = a1;
            push_long(m, r, 0x0004D456u);                          /* 0x04D452 jsr $4d1ce(pc) */
            sKk_04D1CE(m, r);
            d7w = (uint16_t)(d7w - 1u);                            /* 0x04D456 dbra d7,$4d436 */
            r->d[7] = set_word(r->d[7], d7w);
            if (d7w == 0xFFFFu) {
                break;
            }
        }
        r->a[7] += 4u;                                             /* 0x04D45A rts */
        return 0;
    }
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
        return -1;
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
    if (target2 == 0x0004D45Cu) {
        if (sKk_04D45C(m, r) < 0) {
            return -1;
        }
    } else if (target2 == 0x0004D51Eu) {
        if (Kk_04D51E(m, r) < 0) {
            return -1;
        }
    } else if (target2 == 0x0004D564u) {
        if (sKk_04D564(m, r) < 0) {
            return -1;
        }
    } else {
        /* 0x04D526 / 0x04D56C / 0x04D4F2 (no capture reaches it yet, not counted) */
        return -1;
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
