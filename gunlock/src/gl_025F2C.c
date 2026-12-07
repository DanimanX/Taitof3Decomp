/* ROM 0x025F2C: render player ship shadow, ground/air sprite, hitbox, and charge-shot effect */
#include "gl_auto.h"

static uint32_t divs_w(uint32_t dividend, uint16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int16_t den = (int16_t)divisor;
    int32_t q, rem;

    if (den == 0) {
        return dividend;
    }
    q = num / den;
    if (q < -32768 || q > 32767) {
        return dividend;
    }
    rem = num % den;
    return (((uint32_t)(uint16_t)rem) << 16) | (uint16_t)q;
}

/* 0x029B76 (no capture reaches it yet, not counted) */
static int sGl_029B76(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d6w = rd16(m, r->a[5] - 0x291Au);
    int16_t d2w;
    uint32_t a1;

    r->d[6] = set_word(r->d[6], d6w);
    if ((int16_t)d6w >= 0x7F) {
        /* 0x029BCA */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 8);
    d2w = (int16_t)((int16_t)r->d[2] + 0x100);
    r->d[2] = set_word(r->d[2], (uint16_t)d2w);
    if (d2w <= 0) {
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }
    r->d[0] = divs_w(r->d[0] - rd32(m, r->a[5] - 0x2968u), (uint16_t)d2w);
    r->d[1] = divs_w(r->d[1], (uint16_t)d2w);
    d6w = (uint16_t)(d6w + 1u);
    r->d[6] = set_word(r->d[6], d6w);
    wr16(m, r->a[5] - 0x291Au, d6w);

    a1 = rd32(m, r->a[5] - 0x2918u);
    wr16(m, a1, d6w);
    wr16(m, a1 + 2u, (uint16_t)d2w);
    a1 += 4u;
    wr32(m, r->a[5] - 0x2918u, a1);

    a1 = rd32(m, r->a[5] - 0x2914u);
    wr16(m, a1, 0u);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, 0x02EE74u + (int32_t)d2w);
    wr16(m, a1 + 2u, (uint16_t)r->d[4]);
    wr16(m, a1 + 4u, (uint16_t)r->d[3]);
    wr16(m, a1 + 6u, (uint16_t)r->d[0]);
    wr16(m, a1 + 8u, (uint16_t)r->d[1]);
    wr16(m, a1 + 10u, (uint16_t)r->d[5]);
    wr32(m, a1 + 12u, r->a[0]);
    wr32(m, a1 + 16u, 0x0003247Cu);
    r->a[1] = a1 + 20u;
    wr32(m, r->a[5] - 0x2914u, r->a[1]);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x02CB84: append sprite entry with ROM handler 0x032446 to 0x406664 list */
static int sGl_02CB84(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[5] - 0x1A42u);

    r->a[1] = a1;
    if (a1 >= 0x406664u) {
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }
    wr16(m, r->a[5] - 0x1A3Eu, (uint16_t)(rd16(m, r->a[5] - 0x1A3Eu) + 1u));
    r->d[0] = (uint32_t)((int32_t)(r->d[0] - rd32(m, r->a[5] - 0x2968u)) >> 8);
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);
    wr16(m, a1, 0u);
    wr16(m, a1 + 2u, 0u);
    wr16(m, a1 + 4u, (uint16_t)r->d[3]);
    wr16(m, a1 + 6u, (uint16_t)r->d[0]);
    wr16(m, a1 + 8u, (uint16_t)r->d[1]);
    wr16(m, a1 + 10u, (uint16_t)r->d[5]);
    wr32(m, a1 + 12u, r->a[0]);
    wr32(m, a1 + 16u, 0x00032446u);
    r->a[1] = a1 + 20u;
    wr32(m, r->a[5] - 0x1A42u, r->a[1]);
    r->a[7] += 4u;
    return 0;
}

static uint16_t probe_tilemap_layer(const f3mem_t *m, f3regs_t *r,
                                    uint32_t scale_off, uint32_t sx_off, uint32_t sy_off,
                                    uint32_t vram_base)
{
    uint8_t scale_b = rd8(m, r->a[5] - scale_off);
    uint16_t d0w, d1w, d2w, tile;

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | scale_b;
    if (scale_b != 0u) {
        int16_t f = (int16_t)(0x100 - (int16_t)scale_b);
        r->d[2] = set_word(r->d[2], (uint16_t)f);
        r->d[0] = (uint32_t)(((int32_t)(int16_t)r->d[0] * (int32_t)f) >> 8);
        r->d[1] = (uint32_t)(((int32_t)(int16_t)r->d[1] * (int32_t)f) >> 8);
    }
    d0w = (uint16_t)r->d[0] + 0x68u;
    d1w = (uint16_t)r->d[1] + 0x98u;
    d0w = (uint16_t)(((d0w + rd16(m, r->a[5] - sx_off)) << 4) & 0x1F00u);
    d1w = (uint16_t)((((int16_t)(d1w + rd16(m, r->a[5] - sy_off))) >> 2) & 0x00FCu);
    r->a[2] = vram_base;

    d2w = (uint16_t)(d0w + d1w);
    tile = rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w);
    if (tile == 0u) {
        goto done;
    }
    d1w = (uint16_t)((d1w + 4u) & 0x00FCu);
    d2w = (uint16_t)(d0w + d1w);
    tile = rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w);
    if (tile == 0u) {
        goto done;
    }
    d0w = (uint16_t)((d0w + 0x100u) & 0x1F00u);
    d2w = (uint16_t)(d0w + d1w);
    tile = rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w);
    if (tile == 0u) {
        goto done;
    }
    d1w = (uint16_t)((d1w - 4u) & 0x00FCu);
    d0w = (uint16_t)(d0w + d1w);
    tile = rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d0w);

done:
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->a[7] += 4u;
    return tile;
}

static void append_02C004_list(const f3mem_t *m, f3regs_t *r,
                               uint32_t ptr_off, uint32_t limit, uint32_t cnt_off,
                               uint32_t table_base)
{
    uint32_t a1 = rd32(m, r->a[5] + ptr_off);

    r->a[1] = a1;
    if (a1 >= limit) {
        r->a[7] += 4u;
        return;
    }
    wr16(m, r->a[5] + cnt_off, (uint16_t)(rd16(m, r->a[5] + cnt_off) + 1u));
    wr16(m, a1, 0u);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, table_base + (int32_t)(int16_t)r->d[7]);
    wr16(m, a1 + 2u, (uint16_t)r->d[4]);
    wr16(m, a1 + 4u, (uint16_t)r->d[3]);
    wr16(m, a1 + 6u, (uint16_t)r->d[0]);
    wr16(m, a1 + 8u, (uint16_t)r->d[1]);
    wr16(m, a1 + 10u, (uint16_t)r->d[5]);
    wr32(m, a1 + 12u, r->a[0]);
    wr32(m, a1 + 16u, 0x0003247Cu);
    r->a[1] = a1 + 20u;
    wr32(m, r->a[5] + ptr_off, r->a[1]);
    r->a[7] += 4u;
}

/* ROM 0x02BF90: test shadow position against background tilemap planes and queue shadow sprite */
static int sGl_02BF90(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t scale_offs[4] = { 0x7F34u, 0x7F32u, 0x7F30u, 0x7F2Eu };
    static const uint32_t sx_offs[4]    = { 0x46F2u, 0x44F2u, 0x42F2u, 0x40F2u };
    static const uint32_t sy_offs[4]    = { 0x46F0u, 0x44F0u, 0x42F0u, 0x40F0u };
    static const uint32_t vram_bases[4] = { 0x610000u, 0x612000u, 0x614000u, 0x616000u };
    static const uint32_t ptr_offs[4]   = { 0x138Eu, 0x1D9Au, 0x27A6u, 0x31B2u };
    static const uint32_t limits[4]     = { 0x409894u, 0x40A2A0u, 0x40ACACu, 0x40B6B8u };
    static const uint32_t cnt_offs[4]   = { 0x1392u, 0x1D9Eu, 0x27AAu, 0x31B6u };
    static const uint32_t tbl_bases[4]  = { 0x02EE74u, 0x02EE74u, 0x02EE74u, 0x02EE74u };

    uint16_t d3w;
    int16_t d6s;

    /* 0x02BF90..0x02BF9C */
    d3w = rd16(m, r->a[4] + 2u) & 1u;
    r->d[3] = set_word(r->d[3], d3w);
    if (d3w != rd16(m, r->a[5] - 0x7F62u)) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x02BFA0..0x02BFAC */
    r->d[0] -= rd32(m, r->a[5] - 0x2968u);
    r->d[3] = 0u;
    d6s = (int16_t)rd16(m, r->a[5] + 0x45CAu);
    r->d[6] = set_word(r->d[6], (uint16_t)d6s);
    if (d6s < 0) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x02BFAE lea.l $45cc(a5),a2 */
    r->a[2] = r->a[5] + 0x45CCu;
    for (;;) {
        uint32_t d7 = (r->d[2] - rd32(m, r->a[2])) + 0xC000u;
        r->d[7] = d7;
        if (d7 < 0xC000u) {
            uint16_t d7w, d2w, tile;
            /* 0x02BFD2 movem.l d0-d2/a2,-(a7) */
            push_long(m, r, r->a[2]);
            push_long(m, r, r->d[2]);
            push_long(m, r, r->d[1]);
            push_long(m, r, r->d[0]);

            d7w = rd16(m, r->a[2] + 6u);
            r->d[7] = set_word(r->d[7], d7w);
            r->d[0] = divs_w(r->d[0], d7w);
            r->d[1] = divs_w(r->d[1], d7w);
            d2w = rd16(m, r->a[2] + 4u);
            r->d[2] = set_word(r->d[2], d2w);

            /* 0x02BFE2 movem.w d0-d2,-(a7) */
            push_word(m, r, d2w);
            push_word(m, r, (uint16_t)r->d[1]);
            push_word(m, r, (uint16_t)r->d[0]);

            /* 0x02BFE6 jsr ([$3bce4,pc,d2.w*4]) */
            push_long(m, r, 0x0002BFECu);
            tile = probe_tilemap_layer(m, r,
                                       scale_offs[d2w & 3u],
                                       sx_offs[d2w & 3u],
                                       sy_offs[d2w & 3u],
                                       vram_bases[d2w & 3u]);
            if (tile != 0u) {
                /* 0x02BFF6 movem.w (a7)+,d0-d2 ; lea.l $10(a7),a7 */
                r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
                r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
                r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 4u);
                r->a[7] += 22u;
                append_02C004_list(m, r,
                                   ptr_offs[d2w & 3u], limits[d2w & 3u], cnt_offs[d2w & 3u],
                                   tbl_bases[d2w & 3u]);
                return 0;
            }
            /* 0x02BFEE addq.l #$6,a7 ; movem.l (a7)+,d0-d2/a2 */
            r->a[7] += 6u;
            r->d[0] = rd32(m, r->a[7]);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[2] = rd32(m, r->a[7] + 12u);
            r->a[7] += 16u;
        }
        /* 0x02BFC4..0x02BFCA */
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + 0x40u));
        r->a[2] += 8u;
        d6s = (int16_t)(d6s - 1);
        r->d[6] = set_word(r->d[6], (uint16_t)d6s);
        if (d6s == -1) {
            break;
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x009E4E: sine-like lookup table for shadow scaling */
static int sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx;

    r->a[0] = 0x00009EF6u;
    idx = (uint16_t)(r->d[0] & 0x00FFu);
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x02E23C: append sprite entry with ROM handler 0x03247C to 0x406B6A list */
static int sGl_02E23C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[5] - 0x199Cu);

    r->a[1] = a1;
    if (a1 >= 0x406B6Au) {
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }
    wr16(m, r->a[5] - 0x1998u, (uint16_t)(rd16(m, r->a[5] - 0x1998u) + 1u));
    wr16(m, a1, 0u);
    wr16(m, a1 + 2u, (uint16_t)r->d[4]);
    wr16(m, a1 + 4u, (uint16_t)r->d[3]);
    wr16(m, a1 + 6u, (uint16_t)r->d[0]);
    wr16(m, a1 + 8u, (uint16_t)r->d[1]);
    wr16(m, a1 + 10u, (uint16_t)r->d[5]);
    wr32(m, a1 + 12u, r->a[0]);
    wr32(m, a1 + 16u, 0x0003247Cu);
    r->a[1] = a1 + 20u;
    wr32(m, r->a[5] - 0x199Cu, r->a[1]);
    r->a[7] += 4u;
    return 0;
}

/* 0x02C884 (no capture reaches it yet, not counted) */
static int sGl_02C884(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[5] - 0x1CC8u);

    r->a[1] = a1;
    if (a1 >= 0x4065BEu) {
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }
    wr16(m, r->a[5] - 0x1CC4u, (uint16_t)(rd16(m, r->a[5] - 0x1CC4u) + 1u));
    r->d[0] = (uint32_t)((int32_t)(r->d[0] - rd32(m, r->a[5] - 0x2968u)) >> 8);
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);
    wr16(m, a1, 0u);
    wr16(m, a1 + 2u, 0u);
    wr16(m, a1 + 4u, (uint16_t)r->d[3]);
    wr16(m, a1 + 6u, (uint16_t)r->d[0]);
    wr16(m, a1 + 8u, (uint16_t)r->d[1]);
    wr16(m, a1 + 10u, (uint16_t)r->d[5]);
    wr32(m, a1 + 12u, r->a[0]);
    wr32(m, a1 + 16u, 0x00032446u);
    r->a[1] = a1 + 20u;
    wr32(m, r->a[5] - 0x1CC8u, r->a[1]);
    r->a[7] += 4u;
    return 0;
}

/* 0x02CC44 (no capture reaches it yet, not counted) */
static int sGl_02CC44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[5] - 0x1A42u);

    r->a[1] = a1;
    if (a1 >= 0x406664u) {
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }
    wr16(m, r->a[5] - 0x1A3Eu, (uint16_t)(rd16(m, r->a[5] - 0x1A3Eu) + 1u));
    r->d[0] = (uint32_t)((int32_t)(r->d[0] - rd32(m, r->a[5] - 0x2968u)) >> 8);
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);
    wr16(m, a1, 0u);
    wr16(m, a1 + 2u, 0u);
    wr16(m, a1 + 4u, (uint16_t)r->d[3]);
    wr16(m, a1 + 6u, (uint16_t)r->d[0]);
    wr16(m, a1 + 8u, (uint16_t)r->d[1]);
    wr16(m, a1 + 10u, (uint16_t)r->d[5]);
    wr32(m, a1 + 12u, r->a[0]);
    wr32(m, a1 + 16u, 0x00032542u);
    r->a[1] = a1 + 20u;
    wr32(m, r->a[5] - 0x1A42u, r->a[1]);
    r->a[7] += 4u;
    return 0;
}

int Gl_025F2C(const f3mem_t *m, f3regs_t *r)
{
    uint8_t flags28;
    uint16_t d0w, d1w, d5w;

    /* 0x025F2C tst.l $a4(a4) ; bpl.w $2606a */
    if ((int32_t)rd32(m, r->a[4] + 0xA4u) >= 0) {
        /* 0x02606A (no capture reaches it yet, not counted) */
        uint8_t b;
        int32_t d0s;
        r->a[0] = rd32(m, r->a[4] + 0xA4u);
        b = rd8(m, r->a[0]);
        r->a[0] += 1u;
        r->d[5] = b;
        if (b & 0x80u) {
            wr32(m, r->a[4] + 0xA4u, 0xFFFFFFFFu);
            r->a[7] += 4u;
            return 0;
        }
        wr32(m, r->a[4] + 0xA4u, r->a[0]);
        if (b == 0x7Eu || b == 0x7Fu) {
            r->a[7] += 4u;
            return 0;
        }
        d0s = (int32_t)rd32(m, r->a[5] - 0x2954u);
        if (d0s > 0x200) {
            d0s = 0x200;
        }
        wr32(m, r->a[4] + 0x0Cu, rd32(m, r->a[4] + 0x0Cu) - (uint32_t)d0s);
        r->d[0] = rd32(m, r->a[4] + 8u);
        r->d[1] = rd32(m, r->a[4] + 0x0Cu);
        r->d[3] = 0x0Au;
        r->a[0] = 0x000C001Eu;
        return sGl_02CC44(m, r);
    }

    /* 0x025F34..0x025F50 */
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 0x0Cu);
    r->d[2] = rd32(m, r->a[4] + 0x10u);
    flags28 = rd8(m, r->a[4] + 0x28u);
    if (flags28 & 0x20u) {
        r->d[3] = 2u;
    }
    d5w = (uint16_t)(rd16(m, r->a[4] + 0x88u) + 3u);
    r->d[5] = set_word(r->d[5], d5w);
    r->a[0] = 0x000C0000u;

    /* 0x025F56 btst.b #$6,$28(a4) ; beq.l $25f6a */
    if (flags28 & 0x40u) {
        push_long(m, r, 0x00025F68u);
        sGl_029B76(m, r);
    } else {
        push_long(m, r, 0x00025F70u);
        sGl_02CB84(m, r);
    }

    /* 0x025F70..0x025F82 */
    wr16(m, r->a[4] + 0x24u, (uint16_t)r->d[0]);
    wr16(m, r->a[4] + 0x26u, (uint16_t)r->d[1]);
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 0x0Cu);
    r->d[2] = rd32(m, r->a[4] + 0x10u);
    r->a[0] = 0x000C0000u;
    push_long(m, r, 0x00025F88u);
    sGl_02BF90(m, r);

    /* 0x025F88 btst.b #$6,$28(a4) ; bne.w $26068 */
    if (rd8(m, r->a[4] + 0x28u) & 0x40u) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x025F92 tst.w -$5cfa(a5) ; bpl.b $25fa2 ; cmpi.w #$300,$b0(a4) ; beq.w $26026 */
    if ((rd16(m, r->a[5] - 0x5CFAu) & 0x8000u) != 0u && rd16(m, r->a[4] + 0xB0u) == 0x0300u) {
        goto step_a0;
    }

    /* 0x025FA2..0x025FD6 */
    d0w = rd16(m, r->a[4] + 0x24u);
    d1w = (uint16_t)(rd16(m, r->a[4] + 0x26u) + 0x68u);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    if ((int16_t)d1w > 0x72) {
        uint16_t d4w = d0w;
        uint32_t v;
        d1w = (uint16_t)(d1w - 0x72u);
        d0w = d1w;
        if (d0w >= 0x40u) {
            d0w = 0x40u;
        }
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        r->d[4] = set_word(r->d[4], d4w);
        push_long(m, r, 0x00025FCCu);
        sGl_009E4E(m, r);
        v = (uint32_t)((int32_t)r->d[0] << 7);
        v = (v >> 16) | (v << 16);
        r->d[1] = v;
        d1w = (uint16_t)(v + 0x72u);
        d0w = d4w;
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
    }

    /* 0x025FD8..0x026022 */
    r->d[3] = set_word(r->d[3], 6u);
    r->a[0] = 0x000C010Eu;
    r->d[4] = 0u;
    d5w = rd16(m, r->a[4] + 0xB0u);
    if ((uint8_t)d5w > 0x55u) {
        r->d[4] = 0x20u;
        if ((uint8_t)d5w > 0xAAu) {
            r->d[4] = 0x40u;
        }
    }
    d5w >>= 8;
    if (rd16(m, r->a[4]) != 0u) {
        d5w = (uint16_t)(d5w + 4u);
    }
    r->d[5] = set_word(r->d[5], d5w);
    push_long(m, r, 0x00026006u);
    sGl_02E23C(m, r);

    d0w = (uint16_t)((uint16_t)r->d[0] - 0x0Au);
    wr16(m, r->a[4] + 0x60u, d0w);
    d0w = (uint16_t)(d0w + 0x14u);
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, r->a[4] + 0x62u, d0w);

    d1w = (uint16_t)((uint16_t)r->d[1] - 0x0Au);
    wr16(m, r->a[4] + 0x64u, d1w);
    d1w = (uint16_t)(d1w + 0x14u);
    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, r->a[4] + 0x66u, d1w);

step_a0:
    /* 0x026026..0x026068 */
    d0w = rd16(m, r->a[4] + 0xA0u);
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w & 0x8000u) {
        r->a[7] += 4u;
        return 0;
    }
    if (d0w >= 2u) {
        wr16(m, r->a[4] + 0xA0u, 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }
    d5w = rd8(m, r->a[4] + 0x82u);
    if (d5w > 5u) {
        d5w = 5u;
    }
    d5w = (uint16_t)(d5w * 2u + d0w);
    r->d[5] = set_word(r->d[5], d5w);
    d0w = (uint16_t)(d0w + 1u);
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, r->a[4] + 0xA0u, d0w);

    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 0x0Cu);
    r->d[3] = 0x10u;
    r->a[0] = 0x000C00DCu;
    return sGl_02C884(m, r);
}
