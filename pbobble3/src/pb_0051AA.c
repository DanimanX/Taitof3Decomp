/* ROM 0x0051AA: draw RLE-compressed tilemap block (src, clip bounds, dst, palette table) into tile RAM. */
#include "pb_auto.h"

/* ROM 0x0054EE: adjust tilemap pointer A1 and row/col strides D5/D6 according to flip bits D4 (0..3). */
static int pb_0054EE_sub(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d4_w = (uint16_t)r->d[4];
    uint16_t d5_w = (uint16_t)r->d[5];
    uint16_t d6_w = (uint16_t)r->d[6];
    uint32_t target;

    if (d4_w == 0u) {                               /* 0x0054EE..0x0054F0 tst.w d4 ; beq.w $550e */
        target = 0x00550Eu;
    } else {
        /* 0x0054F4..0x0054FC movea.l $54fe(pc, d4.w*4), a2 ; nop ; nop ; jmp (a2) */
        target = rd32(m, 0x0054FEu + (uint32_t)((int32_t)(int16_t)d4_w * 4));
        r->a[2] = target;
    }

    switch (target) {
    case 0x00550Eu:                                 /* 0x00550E..0x005516 */
        r->d[5] = set_word(r->d[5], 0x0004u);
        r->d[6] = set_word(r->d[6], 0x0080u);
        break;
    case 0x005518u:                                 /* 0x005518..0x005524 X-flip */
        d6_w = (uint16_t)(d6_w << 2);
        r->d[6] = set_word(r->d[6], d6_w);
        r->a[1] += (uint32_t)(int32_t)(int16_t)d6_w;
        r->d[5] = set_word(r->d[5], 0xFFFCu);
        r->d[6] = set_word(r->d[6], 0x0080u);
        break;
    case 0x005526u:                                 /* 0x005526 (no capture reaches it yet, not counted) */
        d5_w = (uint16_t)(d5_w << 7);
        r->d[5] = set_word(r->d[5], d5_w);
        r->a[1] += (uint32_t)(int32_t)(int16_t)d5_w;
        r->d[5] = set_word(r->d[5], 0x0004u);
        r->d[6] = set_word(r->d[6], 0xFF80u);
        break;
    case 0x005534u:                                 /* 0x005534 (no capture reaches it yet, not counted) */
        d6_w = (uint16_t)(d6_w << 2);
        d5_w = (uint16_t)(d5_w << 7);
        r->d[6] = set_word(r->d[6], d6_w);
        r->d[5] = set_word(r->d[5], d5_w);
        r->a[1] += (uint32_t)(int32_t)(int16_t)d6_w;
        r->a[1] += (uint32_t)(int32_t)(int16_t)d5_w;
        r->d[5] = set_word(r->d[5], 0xFFFCu);
        r->d[6] = set_word(r->d[6], 0xFF80u);
        break;
    default:
        return -1;
    }

    r->a[7] += 4u;
    return 0;
}

static int cmp2_w_outside(const f3mem_t *m, uint32_t bounds_addr, uint16_t val)
{
    int32_t lower = (int16_t)rd16(m, bounds_addr);
    int32_t upper = (int16_t)rd16(m, bounds_addr + 2u);
    int32_t v = (int16_t)val;
    return lower <= upper ? (v < lower || v > upper) : (v < lower && v > upper);
}

static void rle_next_run(const f3mem_t *m, uint32_t *a0, uint32_t a3,
                         uint32_t d0_mask, uint32_t d1_flip, int use_pal_tbl,
                         uint32_t *d2, uint32_t *d3, uint32_t *d4, uint32_t *d0_out)
{
    *d2 = 0u;
    *d3 = 0u;
    *d4 = rd8(m, (*a0)++);
    *d3 = rd8(m, (*a0)++);
    if ((uint16_t)*d4 != 0u) {
        uint32_t tile = rd32(m, *a0);
        *a0 += 4u;
        if (use_pal_tbl) {
            uint32_t idx = (tile >> 16) & 3u;
            uint32_t pal = set_word(idx, rd16(m, a3 + (uint32_t)((int32_t)(int16_t)idx * 2)));
            tile = (tile & 0xFC00FFFFu) | ((pal & 0x3FFu) << 16);
            *d0_out = pal;
        } else {
            tile |= d0_mask;
        }
        *d2 = tile ^ d1_flip;
        *d4 = set_word(*d4, (uint16_t)(*d4 - 2u));
    }
}

int Pb_0051AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x0051AA link.w a6,#$fffc */
    uint32_t a0, a1, a2, a3, a4;
    uint32_t d0, d1, d2, d3, d4, d5, d6, d7;
    uint16_t row;

    wr32(m, a6_frame, r->a[6]);
    r->a[7] = a6_frame - 4u - 52u;                  /* 0x0051AE movem.l d0-d7/a0-a4,-(a7) */
    for (int i = 0; i < 8; i++) {
        wr32(m, r->a[7] + (uint32_t)(i * 4), r->d[i]);
    }
    for (int i = 0; i < 5; i++) {
        wr32(m, r->a[7] + 32u + (uint32_t)(i * 4), r->a[i]);
    }

    a0 = rd32(m, a6_frame + 8u);                    /* 0x0051B2 movea.l $8(a6),a0 */
    a1 = rd32(m, a6_frame + 20u);                   /* 0x0051B6 movea.l $14(a6),a1 */
    a3 = a6_frame + 24u;                            /* 0x0051BA lea.l $18(a6),a3 */

    d0 = set_word(r->d[0], rd16(m, a3));            /* 0x0051BE move.w (a3),d0 */
    d0 = (d0 << 16) | (d0 >> 16);                   /* 0x0051C0 swap d0 */
    d1 = d0;                                        /* 0x0051C2 move.l d0,d1 */
    d0 &= 0x03FF0000u;                              /* 0x0051C4 andi.l #$3ff0000,d0 */
    d1 &= 0xC0000000u;                              /* 0x0051CA andi.l #$c0000000,d1 */

    d5 = rd8(m, a0++);                              /* 0x0051D0..0x0051D4 move.b (a0)+,d5 */
    d6 = rd8(m, a0++);                              /* 0x0051D2..0x0051D6 move.b (a0)+,d6 */

    wr16(m, a6_frame - 4u, (uint16_t)d5);           /* 0x0051D8 move.w d5,-$4(a6) */
    wr16(m, a6_frame - 2u, (uint16_t)d6);           /* 0x0051DC move.w d6,-$2(a6) */
    wr16(m, a5 - 0x0594u, (uint16_t)d5);            /* 0x0051E0 move.w d5,-$594(a5) */
    wr16(m, a5 - 0x0592u, (uint16_t)d5);            /* 0x0051E4 move.w d5,-$592(a5) */
    wr16(m, a5 - 0x0598u, (uint16_t)d6);            /* 0x0051E8 move.w d6,-$598(a5) */
    wr16(m, a5 - 0x0596u, (uint16_t)d6);            /* 0x0051EC move.w d6,-$596(a5) */

    d7 = set_word(r->d[7], rd16(m, a6_frame + 0x0Eu)); /* 0x0051F0 */
    wr16(m, a5 - 0x0592u, (uint16_t)(rd16(m, a5 - 0x0592u) - (uint16_t)d7)); /* 0x0051F4 */
    d7 = set_word(d7, rd16(m, a6_frame + 0x12u));   /* 0x0051F8 */
    wr16(m, a5 - 0x0594u, (uint16_t)(rd16(m, a5 - 0x0594u) - (uint16_t)d7)); /* 0x0051FC */
    d7 = set_word(d7, rd16(m, a6_frame + 0x0Cu));   /* 0x005200 */
    wr16(m, a5 - 0x0596u, (uint16_t)(rd16(m, a5 - 0x0596u) - (uint16_t)d7)); /* 0x005204 */
    d7 = set_word(d7, rd16(m, a6_frame + 0x10u));   /* 0x005208 */
    wr16(m, a5 - 0x0598u, (uint16_t)(rd16(m, a5 - 0x0598u) - (uint16_t)d7)); /* 0x00520C */

    d4 = (d1 << 2) | (d1 >> 30);                    /* 0x005210..0x005212 move.l d1,d4 ; rol.l #$2,d4 */
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->a[1] = a1;
    push_long(m, r, 0x005218u);                     /* 0x005214 bsr.w $54ee */
    if (pb_0054EE_sub(m, r) < 0) {
        return -1;
    }
    d5 = r->d[5];
    d6 = r->d[6];
    a1 = r->a[1];

    if ((d0 & 0x01FF0000u) != 0u) {                 /* 0x005218..0x00521C bftst d0{7:9} ; beq.w $5326 */
        rle_next_run(m, &a0, a3, d0, d1, 1, &d2, &d3, &d4, &d0); /* 0x005220..0x005246 */

        for (;;) {
            a2 = a1;                                /* 0x005248 */
            a4 = 0u;                                /* 0x00524A */
            d0 = set_word(d0, rd16(m, a6_frame - 4u)); /* 0x00524C */
            d7 = (d7 & ~0xFFu) | (cmp2_w_outside(m, a5 - 0x0594u, (uint16_t)d0) ? 0xFFu : 0x00u); /* 0x005250..0x005256 */
            d7 = (d7 << 16) | (d7 >> 16);           /* 0x005258 swap d7 */
            d7 = set_word(d7, rd16(m, a6_frame - 2u)); /* 0x00525A */

            for (;;) {
                if ((d7 & 0x00010000u) == 0u && !cmp2_w_outside(m, a5 - 0x0598u, (uint16_t)d7)) { /* 0x00525E..0x00526C */
                    wr32(m, a2, d2);                /* 0x005270 */
                    a2 += (uint32_t)(int32_t)(int16_t)d5; /* 0x005272 */
                    a4 = (uint32_t)(int32_t)(int16_t)d6;  /* 0x005274 */
                }
                d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 + d4); /* 0x005276 add.w d4,d2 */
                d3 = set_word(d3, (uint16_t)(d3 - 1u)); /* 0x005278 */
                if ((int16_t)(uint16_t)d3 < 0) {    /* 0x00527A bpl.w $52a6 */
                    rle_next_run(m, &a0, a3, d0, d1, 1, &d2, &d3, &d4, &d0); /* 0x00527E..0x0052A4 */
                }
                d7 = set_word(d7, (uint16_t)(d7 - 1u)); /* 0x0052A6 dbra d7,$525e */
                if ((uint16_t)d7 == 0xFFFFu) {
                    break;
                }
            }

            a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)a4; /* 0x0052AA adda.w a4,a1 */
            row = (uint16_t)(rd16(m, a6_frame - 4u) - 1u); /* 0x0052AC subq.w #$1,-$4(a6) */
            wr16(m, a6_frame - 4u, row);
            if ((int16_t)row < 0) {                 /* 0x0052B0 bpl.b $5248 */
                break;
            }
        }

        for (int i = 0; i < 8; i++) {               /* 0x0052B2 movem.l (a7)+,d0-d7/a0-a4 */
            r->d[i] = rd32(m, r->a[7] + (uint32_t)(i * 4));
        }
        for (int i = 0; i < 5; i++) {
            r->a[i] = rd32(m, r->a[7] + 32u + (uint32_t)(i * 4));
        }
    } else {
        /* 0x005326 (no capture reaches it yet, not counted) */
        rle_next_run(m, &a0, a3, d0, d1, 0, &d2, &d3, &d4, &d0);

        for (;;) {
            uint32_t d0_loop;
            a2 = a1;
            a4 = 0u;
            d0_loop = set_word(d0, rd16(m, a6_frame - 4u));
            d7 = (d7 & ~0xFFu) | (cmp2_w_outside(m, a5 - 0x0594u, (uint16_t)d0_loop) ? 0xFFu : 0x00u);
            d7 = (d7 << 16) | (d7 >> 16);
            d7 = set_word(d7, rd16(m, a6_frame - 2u));

            for (;;) {
                if ((d7 & 0x00010000u) == 0u && !cmp2_w_outside(m, a5 - 0x0598u, (uint16_t)d7)) {
                    wr32(m, a2, d2);
                    a2 += (uint32_t)(int32_t)(int16_t)d5;
                    a4 = (uint32_t)(int32_t)(int16_t)d6;
                }
                d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 + d4);
                d3 = set_word(d3, (uint16_t)(d3 - 1u));
                if ((int16_t)(uint16_t)d3 < 0) {
                    rle_next_run(m, &a0, a3, d0, d1, 0, &d2, &d3, &d4, &d0);
                }
                d7 = set_word(d7, (uint16_t)(d7 - 1u));
                if ((uint16_t)d7 == 0xFFFFu) {
                    break;
                }
            }

            a1 += a4;
            row = (uint16_t)(rd16(m, a6_frame - 4u) - 1u);
            wr16(m, a6_frame - 4u, row);
            if ((int16_t)row < 0) {
                break;
            }
        }

        for (int i = 0; i < 8; i++) {
            r->d[i] = rd32(m, r->a[7] + (uint32_t)(i * 4));
        }
        r->a[0] = rd32(m, r->a[7] + 32u);
        r->a[1] = rd32(m, r->a[7] + 36u);
        r->a[2] = rd32(m, r->a[7] + 40u);
        r->a[3] = a3;
        r->a[4] = rd32(m, r->a[7] + 44u);
    }

    r->a[6] = rd32(m, a6_frame);                    /* 0x0052B6 / 0x00539C unlk a6 */
    r->a[7] = sp + 4u;                              /* rts */
    return 0;
}
