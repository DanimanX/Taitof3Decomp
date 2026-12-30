/* ROM 0x0AC052: update and draw special type-0x20 grid bubbles across A4 object slots. */
#include "pb_auto.h"

/* ROM 0x0AC19E: offset D0/D1 by object A0+0x0C/0x0E coordinates and board horizontal offset. */
static int sub_0AC19E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0 = (uint16_t)(r->d[0] + rd16(m, a0 + 0x0Cu)); /* 0x0AC19E */
    uint16_t d1 = (uint16_t)(r->d[1] + rd16(m, a0 + 0x0Eu)); /* 0x0AC1A2 */

    if ((rd8(m, 0x0041F838u) & 0x01u) == 0u) {          /* 0x0AC1A6..0x0AC1AE */
        if ((rd8(m, 0x0041F838u) & 0x04u) != 0u) {      /* 0x0AC1B0..0x0AC1B8 */
            d0 = (uint16_t)(d0 - rd16(m, 0x0041F7B4u)); /* 0x0AC1BA */
        } else {
            d0 = (uint16_t)(d0 + rd16(m, 0x0041F7B4u)); /* 0x0AC1C2 */
        }
    }

    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->a[7] += 4u;                                      /* 0x0AC1C8 */
    return 0;
}

/* ROM 0x0ADFE2: draw sprite via Pb_002A70 with playfield screen offsets and D3.b=0. */
static int sub_0ADFE2(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0, d1;

    push_long(m, r, r->d[3]);                           /* 0x0ADFE2 movem.l d3,-(a7) */
    r->d[3] &= 0xFFFFFF00u;                             /* 0x0ADFE6 clr.b d3 */
    push_long(m, r, 0x000ADFEAu);                       /* 0x0ADFE8 bsr.b $ae008 */

    /* 0x0AE008 movem.l d0-d3,-(a7) */
    r->a[7] -= 16u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);

    d0 = (uint16_t)(r->d[0] + rd16(m, 0x0041F784u));    /* 0x0AE00C add.w $41f784,d0 */
    d1 = (uint16_t)(r->d[1] + rd16(m, 0x0041F786u));    /* 0x0AE012 add.w $41f786,d1 */
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, (uint16_t)r->d[3]);                 /* 0x0AE018 move.w d3,-(a7) */
    push_word(m, r, (uint16_t)r->d[2]);                 /* 0x0AE01A move.w d2,-(a7) */
    push_word(m, r, d1);                                /* 0x0AE01C move.w d1,-(a7) */
    push_word(m, r, d0);                                /* 0x0AE01E move.w d0,-(a7) */
    push_word(m, r, 0u);                                /* 0x0AE020 move.w #0,-(a7) */
    push_long(m, r, r->a[1]);                           /* 0x0AE024 move.l a1,-(a7) */
    push_long(m, r, 0x000AE02Cu);                       /* 0x0AE026 jsr $2a70 */
    if (Pb_002A70(m, r) < 0)
        return -1;
    r->a[7] += 14u;                                     /* 0x0AE02C lea $e(a7),a7 */

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0AE030 movem.l (a7)+,d0-d3 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                      /* 0x0AE034 rts ($ae008) */

    r->d[3] = rd32(m, r->a[7]);                         /* 0x0ADFEA movem.l (a7)+,d3 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0ADFEE rts */
    return 0;
}

/* ROM 0x0B206C: queue cleared/popped bubble slot A1 into list at *0x41F768 and clear slot. */
static int sub_0B206C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = rd32(m, 0x0041F768u);                 /* 0x0B2070 movea.l $41f768,a2 */
    uint8_t b0;

    push_long(m, r, r->d[4]);                           /* 0x0B206C movem.l d4,-(a7) */
    wr32(m, a2 + 0u, rd32(m, a1 + 0u));                 /* 0x0B2076 move.l (a1),(a2) */
    wr32(m, a2 + 4u, rd32(m, a1 + 4u));                 /* 0x0B2078 move.l $4(a1),$4(a2) */
    wr32(m, a2 + 8u, rd32(m, a1 + 8u));                 /* 0x0B207E move.l $8(a1),$8(a2) */
    wr32(m, a2 + 12u, rd32(m, a1 + 12u));               /* 0x0B2084 move.l $c(a1),$c(a2) */
    wr8(m, a2 + 6u, 0u);                                /* 0x0B208A clr.b $6(a2) */
    wr8(m, a2 + 7u, 0u);                                /* 0x0B208E clr.b $7(a2) */
    wr8(m, a2 + 4u, 0u);                                /* 0x0B2092 clr.b $4(a2) */
    wr8(m, a2 + 5u, 0u);                                /* 0x0B2096 clr.b $5(a2) */

    b0 = rd8(m, a1);
    if ((b0 & 0x10u) != 0u) {                           /* 0x0B209A..0x0B209E btst #4,(a1) ; beq $b210c */
        if (rd8(m, a1 + 2u) < 9u) {                     /* 0x0B20A0..0x0B20A6 */
            wr8(m, a2 + 4u, rd8(m, a2 + 8u));           /* 0x0B20A8 */
            wr8(m, a2 + 8u, 0u);                        /* 0x0B20AE */
        }
        if (rd8(m, a1 + 2u) == 0x20u) {                 /* 0x0B20B2..0x0B20B8 */
            uint8_t b5 = rd8(m, a1 + 5u);
            if (b5 == 0u) {                             /* 0x0B20BA..0x0B20BE */
                wr8(m, a1 + 2u, 0xFFu);                 /* 0x0B2104 */
            } else {
                uint8_t d4 = (uint8_t)(rd8(m, 0x0041F828u) - 1u);
                int branch_ee = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? ((b5 & 1u) == 0u) : ((b5 & 1u) != 0u);
                r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4; /* 0x0B20DC..0x0B20FA */
                if (!branch_ee) {
                    if (rd8(m, a1 + 4u) == d4)
                        wr8(m, a1 + 2u, 0xFFu);
                    else
                        wr8(m, a1 + 2u, 0u);
                } else {
                    if (rd8(m, a1 + 4u) == 0u || rd8(m, a1 + 4u) == d4)
                        wr8(m, a1 + 2u, 0xFFu);
                    else
                        wr8(m, a1 + 2u, 0u);
                }
            }
        } else {
            wr8(m, a1 + 2u, 0u);                        /* 0x0B210C */
        }
    } else {
        wr8(m, a1 + 2u, 0u);                            /* 0x0B210C */
    }

    if ((b0 & 0x10u) != 0u) {                           /* 0x0B2112..0x0B2144 */
        wr8(m, 0x0041F867u, (uint8_t)(rd8(m, 0x0041F867u) | 0x01u));
    } else if ((b0 & 0x20u) != 0u) {
        wr8(m, 0x0041F867u, (uint8_t)(rd8(m, 0x0041F867u) | 0x02u));
    } else if ((b0 & 0x08u) != 0u) {
        wr8(m, 0x0041F867u, (uint8_t)(rd8(m, 0x0041F867u) | 0x04u));
    }

    wr8(m, a1 + 0u, 0u);                                /* 0x0B2144 */
    wr8(m, a1 + 1u, 0u);                                /* 0x0B2146 */
    wr8(m, a1 + 2u, 0u);                                /* 0x0B214A */

    r->d[4] = rd32(m, r->a[7]);                         /* 0x0B214E movem.l (a7)+,d4 */
    r->a[7] += 4u;
    r->a[2] = a2;
    wr16(m, 0x0041F7B2u, (uint16_t)(rd16(m, 0x0041F7B2u) + 1u)); /* 0x0B2152 */
    wr32(m, 0x0041F768u, a2 + 0x10u);                   /* 0x0B215A */
    r->a[7] += 4u;                                      /* 0x0B2164 rts */
    return 0;
}

int Pb_0AC052(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0;

    r->a[7] -= 20u;                                     /* 0x0AC052 movem.l a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    wr16(m, 0x0041F7B4u, rd16(m, a0 + 0x1Au));          /* 0x0AC056 move.w $1a(a0),$41f7b4 */
    a0 = r->a[4];                                       /* 0x0AC05E movea.l a4,a0 */
    r->a[0] = a0;
    d0 = rd16(m, 0x0041F788u);                          /* 0x0AC060 move.w $41f788,d0 */
    r->d[0] = set_word(r->d[0], d0);

    for (;;) {
        r->a[7] -= 8u;                                  /* 0x0AC066 movem.l d0/a0,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->a[0]);

        if ((rd8(m, a0) & 0x80u) != 0u                  /* 0x0AC06A..0x0AC06E btst #7,(a0) ; beq $ac16e */
            && rd8(m, a0 + 2u) == 0x20u) {              /* 0x0AC072..0x0AC078 cmpi.b #$20,$2(a0) ; bne $ac16e */
            uint16_t mode = rd16(m, 0x0041F76Eu);
            if (mode == 0u || mode == 1u || rd8(m, a0 + 5u) != 0u) { /* 0x0AC07C..0x0AC094 */
                if (rd16(m, 0x0041F772u) >= 6u          /* 0x0AC098..0x0AC0A0 */
                    && (rd8(m, 0x0041F838u) & 0x01u) == 0u /* 0x0AC0A2..0x0AC0AA */
                    && (uint8_t)rd16(m, 0x0041F7BAu) >= rd8(m, a0 + 3u)) { /* 0x0AC0AC..0x0AC0B6 */
                    r->d[0] = set_word(r->d[0], rd16(m, 0x0041F7BAu));
                    if (rd8(m, a0 + 2u) < 9u) {         /* 0x0AC0B8..0x0AC0C6 */
                        wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x20u));
                    } else {
                        wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x10u));
                    }
                    wr8(m, a0 + 6u, 0u);                /* 0x0AC0CA clr.b $6(a0) */
                    wr8(m, a0 + 7u, 0u);                /* 0x0AC0CE clr.b $7(a0) */
                    r->a[1] = a0;                       /* 0x0AC0D2 movea.l a0,a1 */
                    push_long(m, r, 0x000AC0DAu);       /* 0x0AC0D4 jsr $b206c */
                    sub_0B206C(m, r);
                } else {
                    uint32_t a1 = 0x0001F6A6u;          /* 0x0AC0DE movea.l #$1f6a6,a1 */
                    uint16_t d2w;
                    uint32_t a2;

                    r->d[0] = set_word(r->d[0], rd16(m, 0x0041F7BAu)); /* note: skipped if <6 or btst, wait! */
                    for (;;) {
                        wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u)); /* 0x0AC0E4 */
                        d2w = (uint16_t)(rd8(m, a0 + 6u) >> 1); /* 0x0AC0EA..0x0AC0F0 */
                        a2 = (rd8(m, a0 + 5u) != 0u) ? 0x000AC1CAu : 0x000AC1ECu; /* 0x0AC0F2..0x0AC102 */
                        d2w = rd16(m, a2 + (uint32_t)((int32_t)(int16_t)d2w * 2)); /* 0x0AC104 */
                        if ((int16_t)d2w >= 0)          /* 0x0AC108 bpl $ac110 */
                            break;
                        wr8(m, a0 + 6u, 0u);            /* 0x0AC10A clr.b $6(a0) */
                    }
                    r->a[2] = a2;
                    r->d[2] = (uint32_t)d2w;
                    r->a[1] = a1;
                    r->d[0] = set_word(r->d[0], 0u);    /* 0x0AC110 clr.w d0 */
                    r->d[1] = set_word(r->d[1], 0xFFF8u); /* 0x0AC112 move.w #$fff8,d1 */
                    push_long(m, r, 0x000AC11Au);       /* 0x0AC116 bsr.w $ac19e */
                    sub_0AC19E(m, r);
                    push_long(m, r, 0x000AC120u);       /* 0x0AC11A jsr $adfe2 */
                    sub_0ADFE2(m, r);

                    a1 = 0x000AC182u;                   /* 0x0AC120 lea $ac182,a1 */
                    d0 = 0u;                            /* 0x0AC126 clr.w d0 */
                    if (rd16(m, 0x0041F76Cu) == 1u && rd16(m, 0x0041F76Eu) != 2u) { /* 0x0AC128..0x0AC13C */
                        d0 = (uint16_t)((rd16(m, 0x0041F782u) & 3u) + 1u); /* 0x0AC13E..0x0AC148 */
                    }
                    a1 = rd32(m, a1 + (uint32_t)((int32_t)(int16_t)d0 * 4)); /* 0x0AC14C */
                    d2w = (rd8(m, a0 + 5u) != 0u) ? 0x017Fu : 0x01C0u; /* 0x0AC150..0x0AC15A */
                    r->a[1] = a1;
                    r->d[2] = set_word(r->d[2], d2w);
                    r->d[0] = set_word(r->d[0], 0u);    /* 0x0AC15E clr.w d0 */
                    r->d[1] = set_word(r->d[1], 0xFFF8u); /* 0x0AC160 move.w #$fff8,d1 */
                    push_long(m, r, 0x000AC168u);       /* 0x0AC164 bsr.w $ac19e */
                    sub_0AC19E(m, r);
                    push_long(m, r, 0x000AC16Eu);       /* 0x0AC168 jsr $adfe2 */
                    sub_0ADFE2(m, r);
                }
            }
        }

        r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AC16E movem.l (a7)+,d0/a0 */
        r->a[0] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        a0 = r->a[0] + 0x10u;                           /* 0x0AC172 adda.l #$10,a0 */
        r->a[0] = a0;
        d0 = (uint16_t)((uint16_t)r->d[0] - 1u);        /* 0x0AC178 dbra d0,$ac066 */
        r->d[0] = set_word(r->d[0], d0);
        if (d0 == 0xFFFFu)
            break;
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                    /* 0x0AC17C movem.l (a7)+,a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                      /* 0x0AC180 rts */
    return 0;
}
