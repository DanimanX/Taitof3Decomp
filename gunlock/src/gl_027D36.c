/* ROM 0x027D36: tick up to 16 active slot objects at -0x2FBC(A5) (stride 0x40) unless paused */
#include "gl_auto.h"

static uint32_t divs_w(uint32_t dividend, uint16_t divisor_u16)
{
    int32_t num = (int32_t)dividend;
    int16_t den = (int16_t)divisor_u16;
    int32_t q, rem;

    if (den == 0 || (num == INT32_MIN && den == -1)) {
        return dividend;
    }
    q = num / den;
    rem = num % den;
    if (q < -32768 || q > 32767) {
        return dividend;
    }
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)q;
}

static int probe_tilemap_0_1(const f3mem_t *m, f3regs_t *r,
                             uint32_t scale_off, uint32_t sx_off,
                             uint32_t sy_off, uint32_t vram_base)
{
    uint8_t scale_b = rd8(m, r->a[5] - scale_off);
    uint16_t d0w, d1w, d2w;
    int nz;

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
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w) == 0u) {
        nz = 0;
        goto done;
    }
    d1w = (uint16_t)((d1w + 4u) & 0x00FCu);
    d2w = (uint16_t)(d0w + d1w);
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w) == 0u) {
        nz = 0;
        goto done;
    }
    d0w = (uint16_t)((d0w + 0x100u) & 0x1F00u);
    d2w = (uint16_t)(d0w + d1w);
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w) == 0u) {
        nz = 0;
        goto done;
    }
    d1w = (uint16_t)((d1w - 4u) & 0x00FCu);
    d0w = (uint16_t)(d0w + d1w);
    nz = (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d0w) != 0u);

done:
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->a[7] += 4u;
    return nz;
}

static int probe_layer(const f3mem_t *m, f3regs_t *r, uint16_t layer)
{
    if (layer == 0u) {
        return probe_tilemap_0_1(m, r, 0x7F34u, 0x46F2u, 0x46F0u, 0x00610000u);
    }
    if (layer == 1u) {
        return probe_tilemap_0_1(m, r, 0x7F32u, 0x44F2u, 0x44F0u, 0x00612000u);
    }
    if (layer == 2u) {
        Gl_025AF6(m, r);
    } else {
        Gl_025B6A(m, r);
    }
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)(uint16_t)r->d[2]) == 0u) {
        return 0;
    }
    return rd16(m, r->a[2] + 2u + (int32_t)(int16_t)(uint16_t)r->d[0]) != 0u;
}

/* ROM 0x02BF90: test active layer slots at A5+0x45CA and emit layer sprite if hit */
static int sub_02BF90(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t layer_head[4]  = { 0x138Eu, 0x1D9Au, 0x27A6u, 0x31B2u };
    static const uint32_t layer_limit[4] = { 0x00409894u, 0x0040A2A0u, 0x0040ACACu, 0x0040B6B8u };
    static const uint32_t layer_cnt[4]   = { 0x1392u, 0x1D9Eu, 0x27AAu, 0x31B6u };
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint16_t d3w;
    int16_t d6w;
    uint32_t a2;
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];

    d3w = (uint16_t)(rd16(m, a4 + 2u) & 1u);
    r->d[3] = set_word(r->d[3], d3w);
    if (d3w != rd16(m, a5 - 0x7F62u)) {
        r->a[7] += 4u;
        return 0;
    }
    d0 -= rd32(m, a5 - 0x2968u);
    r->d[0] = d0;
    d3w = 0u;
    r->d[3] = 0u;
    d6w = (int16_t)rd16(m, a5 + 0x45CAu);
    r->d[6] = set_word(r->d[6], (uint16_t)d6w);
    if (d6w < 0) {
        r->a[7] += 4u;
        return 0;
    }
    a2 = a5 + 0x45CCu;
    r->a[2] = a2;
    for (;;) {
        uint32_t d7 = (uint32_t)(d2 - rd32(m, a2) + 0x0000C000u);
        r->d[7] = d7;
        if (d7 < 0x0000C000u) {
            uint16_t d7w, d2w;
            int hit;
            uint32_t a1;

            r->a[7] -= 16u;
            wr32(m, r->a[7] + 0u, d0);
            wr32(m, r->a[7] + 4u, d1);
            wr32(m, r->a[7] + 8u, d2);
            wr32(m, r->a[7] + 12u, a2);

            d7w = rd16(m, a2 + 6u);
            r->d[7] = set_word(r->d[7], d7w);
            r->d[0] = divs_w(d0, d7w);
            r->d[1] = divs_w(d1, d7w);
            d2w = rd16(m, a2 + 4u);
            r->d[2] = set_word(r->d[2], d2w);

            r->a[7] -= 6u;
            wr16(m, r->a[7] + 0u, (uint16_t)r->d[0]);
            wr16(m, r->a[7] + 2u, (uint16_t)r->d[1]);
            wr16(m, r->a[7] + 4u, (uint16_t)r->d[2]);

            push_long(m, r, 0x0002BFECu);
            hit = probe_layer(m, r, d2w);
            if (hit) {
                r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u);
                r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
                r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 4u);
                r->a[7] += 22u;

                a1 = rd32(m, a5 + layer_head[d2w]);
                r->a[1] = a1;
                if (a1 < layer_limit[d2w]) {
                    uint8_t d4b = rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)d7w);
                    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
                    wr16(m, a5 + layer_cnt[d2w],
                         (uint16_t)(rd16(m, a5 + layer_cnt[d2w]) + 1u));
                    wr16(m, a1, 0u);
                    a1 += 2u;
                    wr16(m, a1, (uint16_t)r->d[4]);
                    a1 += 2u;
                    wr16(m, a1, d3w);
                    a1 += 2u;
                    wr16(m, a1, (uint16_t)r->d[0]);
                    a1 += 2u;
                    wr16(m, a1, (uint16_t)r->d[1]);
                    a1 += 2u;
                    wr16(m, a1, (uint16_t)r->d[5]);
                    a1 += 2u;
                    wr32(m, a1, r->a[0]);
                    a1 += 4u;
                    wr32(m, a1, 0x0003247Cu);
                    a1 += 4u;
                    r->a[1] = a1;
                    wr32(m, a5 + layer_head[d2w], a1);
                }
                r->a[7] += 4u;
                return 0;
            }
            r->a[7] += 6u;
            d0 = rd32(m, r->a[7] + 0u);
            d1 = rd32(m, r->a[7] + 4u);
            d2 = rd32(m, r->a[7] + 8u);
            a2 = rd32(m, r->a[7] + 12u);
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->a[2] = a2;
            r->a[7] += 16u;
        }
        d3w = (uint16_t)(d3w + 0x40u);
        r->d[3] = set_word(r->d[3], d3w);
        a2 += 8u;
        r->a[2] = a2;
        d6w--;
        r->d[6] = set_word(r->d[6], (uint16_t)d6w);
        if (d6w == -1) {
            break;
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0295A8: push scaled sprite command record into -0x2918/-0x2914(A5) list */
static int sub_0295A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t d6w = (int16_t)rd16(m, a5 - 0x291Au);
    int32_t d2, d0, d1;
    uint16_t d2w;
    uint32_t a1;
    uint8_t d4b;

    r->d[6] = set_word(r->d[6], (uint16_t)d6w);
    if (d6w >= 0x007F) {
        goto overflow;
    }
    d2 = (int32_t)r->d[2] >> 8;
    d2w = (uint16_t)((uint16_t)d2 + 0x0100u);
    r->d[2] = set_word((uint32_t)d2, d2w);
    if ((int16_t)d2w <= 0) {
        goto overflow;
    }
    d0 = (int32_t)(r->d[0] - rd32(m, a5 - 0x2968u)) >> 8;
    d1 = (int32_t)r->d[1] >> 8;
    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;

    d6w = (int16_t)(d6w + 1);
    r->d[6] = set_word(r->d[6], (uint16_t)d6w);
    wr16(m, a5 - 0x291Au, (uint16_t)d6w);

    a1 = rd32(m, a5 - 0x2918u);
    wr16(m, a1, (uint16_t)d6w);
    a1 += 2u;
    wr16(m, a1, d2w);
    a1 += 2u;
    wr32(m, a5 - 0x2918u, a1);

    a1 = rd32(m, a5 - 0x2914u);
    wr16(m, a1, 0u);
    a1 += 2u;
    d4b = rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)d2w);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
    wr16(m, a1, (uint16_t)r->d[4]);
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);
    a1 += 2u;
    wr16(m, a1, (uint16_t)d0);
    a1 += 2u;
    wr16(m, a1, (uint16_t)d1);
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);
    a1 += 2u;
    wr32(m, a1, r->a[0]);
    a1 += 4u;
    wr32(m, a1, 0x0003247Cu);
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 - 0x2914u, a1);
    r->a[7] += 4u;
    return 0;

overflow:
    r->d[0] = set_word(r->d[0], 0x07FFu);          /* 0x0295FA (no capture reaches it yet, not counted) */
    r->d[1] = set_word(r->d[1], 0x07FFu);
    r->d[2] = set_word(r->d[2], 0xFFFFu);
    r->d[6] = set_word(r->d[6], rd16(m, a5 - 0x5556u));
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x02CE84: push a sprite command record into the -0x199C(A5) list (variant 0x32446) */
static int sub_02CE84(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 - 0x199Cu);
    int32_t d0, d1;

    r->a[1] = a1;
    if (a1 >= 0x00406B6Au) {                       /* 0x02CE88 (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a5 - 0x1998u,
         (uint16_t)(rd16(m, a5 - 0x1998u) + 1u));
    d0 = (int32_t)(r->d[0] - rd32(m, a5 - 0x2968u)) >> 8;
    r->d[0] = (uint32_t)d0;
    d1 = (int32_t)r->d[1] >> 8;
    r->d[1] = (uint32_t)d1;

    wr16(m, a1, 0u);
    a1 += 2u;
    wr16(m, a1, 0u);
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);
    a1 += 2u;
    wr16(m, a1, (uint16_t)d0);
    a1 += 2u;
    wr16(m, a1, (uint16_t)d1);
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);
    a1 += 2u;
    wr32(m, a1, r->a[0]);
    a1 += 4u;
    wr32(m, a1, 0x00032446u);
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 - 0x199Cu, a1);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x02CD04: push a sprite command record into the -0x199C(A5) list (variant 0x32652) */
static int sub_02CD04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 - 0x199Cu);
    int32_t d0, d1;

    r->a[1] = a1;
    if (a1 >= 0x00406B6Au) {                       /* 0x02CD08 (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a5 - 0x1998u,
         (uint16_t)(rd16(m, a5 - 0x1998u) + 1u));
    d0 = (int32_t)(r->d[0] - rd32(m, a5 - 0x2968u)) >> 8;
    r->d[0] = (uint32_t)d0;
    d1 = (int32_t)r->d[1] >> 8;
    r->d[1] = (uint32_t)d1;

    wr16(m, a1, 0u);
    a1 += 2u;
    wr16(m, a1, 0u);
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);
    a1 += 2u;
    wr16(m, a1, (uint16_t)d0);
    a1 += 2u;
    wr16(m, a1, (uint16_t)d1);
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);
    a1 += 2u;
    wr32(m, a1, r->a[0]);
    a1 += 4u;
    wr32(m, a1, 0x00032652u);
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 - 0x199Cu, a1);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x02817E: emit display entry via 0x02CD04 */
static int sub_02817E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[3] = set_word(r->d[3], 0x00E2u);
    r->d[0] = rd32(m, a4 + 4u);
    r->d[1] = rd32(m, a4 + 8u);
    r->a[0] = 0x000C0566u;
    if (rd16(m, 0x000FFFFEu) != 1u) {
        r->a[0] = 0x000C0560u;
    }
    return sub_02CD04(m, r);
}

/* ROM 0x03A8F0: pick nearest active player slot */
static int sub_03A8F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t flg = rd8(m, a5 - 0x34EEu);
    uint16_t d4w;

    r->d[4] = (r->d[4] & 0xFFFFFF00u) | flg;
    if (flg == 0u || (flg & 2u) == 0u) {
        r->a[1] = a5 - 0x34ECu;
        r->a[7] += 4u;
        return 0;
    }
    if ((flg & 1u) == 0u) {                        /* 0x03A8FC (no capture reaches it yet, not counted) */
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;
        return 0;
    }

    r->a[7] -= 8u;                                 /* 0x03A902 (no capture reaches it yet, not counted) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    r->d[2] = rd32(m, a5 - 0x34E4u);
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0003A912u);
    Gl_00B7B6(m, r);
    d4w = (uint16_t)r->d[1];
    r->d[4] = set_word(r->d[4], d4w);
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[2] = rd32(m, a5 - 0x33E4u);
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0003A924u);
    Gl_00B7B6(m, r);
    if ((uint16_t)r->d[1] <= d4w) {
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;
        return 0;
    }
    r->d[1] = set_word(r->d[1], d4w);
    r->a[1] = a5 - 0x34ECu;
    r->a[7] += 4u;
    return 0;
}

static int trig_lookup(const f3mem_t *m, f3regs_t *r, uint32_t tbl_base)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);

    r->a[0] = tbl_base;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, tbl_base + (uint32_t)idx * 2u);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x02808E: aim at nearest active player and store velocity in A4+0x20/A4+0x24 */
static int sub_02808E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a1;
    int32_t d2, d3, d0, d1;

    r->d[0] = rd32(m, a4 + 4u);
    r->d[1] = rd32(m, a4 + 8u);
    push_long(m, r, 0x0002809Au);
    sub_03A8F0(m, r);

    r->d[0] = rd32(m, a4 + 4u);
    r->d[1] = rd32(m, a4 + 8u);
    a1 = r->a[1];
    d2 = (int32_t)rd32(m, a1 + 8u);
    d3 = (int32_t)rd32(m, a1 + 0x0Cu);

    if (d3 >= 0x00006000) {
        d3 = 0x00006000;
    }
    if (d3 <= -0x00006000) {
        d3 = -0x00006000;
    }
    d2 -= (int32_t)rd32(m, a5 - 0x2968u);
    if (d2 >= 0x00003000) {
        d2 = 0x00003000;
    }
    if (d2 <= -0x00003000) {
        d2 = -0x00003000;
    }
    d2 += (int32_t)rd32(m, a5 - 0x2968u);
    r->d[2] = (uint32_t)d2;
    r->d[3] = (uint32_t)d3;

    push_long(m, r, 0x000280ECu);
    Gl_00AFA4(m, r);

    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);
    push_long(m, r, 0x000280F4u);
    trig_lookup(m, r, 0x00009F76u);
    d0 = (int32_t)r->d[0] >> 5;
    d1 = d0 >> 2;
    d0 -= d1;
    wr32(m, a4 + 0x20u, (uint32_t)d0);

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);
    push_long(m, r, 0x00028108u);
    trig_lookup(m, r, 0x00009EF6u);
    d0 = (int32_t)r->d[0] >> 5;
    d1 = d0 >> 2;
    d0 -= d1;
    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    wr32(m, a4 + 0x24u, (uint32_t)d0);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x027E88: tick collectible/powerup slot at A4 */
static int sub_027E88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    int32_t d0, d1, d2, d3;
    int16_t t1c;
    uint16_t u0, u1;

    if (rd32(m, a4 + 0x0Cu) == 0u) {
        r->d[0] = rd32(m, a4 + 4u);
        r->d[1] = rd32(m, a4 + 8u);
        push_long(m, r, 0x00027E9Cu);
        Gl_0259C2(m, r);
        if ((uint16_t)r->d[0] != 0u) {             /* 0x027E9C (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    t1c = (int16_t)rd16(m, a4 + 0x1Cu);
    if (t1c >= 0) {
        uint16_t d0w = (uint16_t)(t1c - 1);
        wr16(m, a4 + 0x1Cu, d0w);
        d0w &= 7u;
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0u) {
            push_long(m, r, 0x00027EF8u);
            sub_02808E(m, r);
        }
    }

    d1 = (int32_t)rd32(m, a4 + 0x10u);
    d0 = ((int32_t)rd32(m, a4 + 0x20u) - d1) >> 6;
    d1 += d0;
    wr32(m, a4 + 0x10u, (uint32_t)d1);

    d1 = (int32_t)rd32(m, a4 + 0x14u);
    d0 = ((int32_t)rd32(m, a4 + 0x24u) - d1) >> 6;
    d1 += d0;
    wr32(m, a4 + 0x14u, (uint32_t)d1);

    d2 = (int32_t)rd32(m, a4 + 0x0Cu);
    r->d[2] = (uint32_t)d2;
    if (d2 != 0) {
        d2 = (d2 >> 8) + 0x00000100;
        r->d[2] = (uint32_t)d2;
        d0 = (int32_t)((uint32_t)rd32(m, a4 + 0x10u) << 8);
        if (d2 != 0) {
            d0 /= d2;
        }
        wr32(m, a4 + 4u, rd32(m, a4 + 4u) + (uint32_t)d0);

        d0 = (int32_t)((uint32_t)rd32(m, a4 + 0x14u) << 8);
        if (d2 != 0) {
            d0 /= d2;
        }
        wr32(m, a4 + 8u, rd32(m, a4 + 8u) + (uint32_t)d0);
    } else {
        d0 = (int32_t)rd32(m, a4 + 0x10u);
        wr32(m, a4 + 4u, rd32(m, a4 + 4u) + (uint32_t)d0);
        d0 = (int32_t)rd32(m, a4 + 0x14u);
        wr32(m, a4 + 8u, rd32(m, a4 + 8u) + (uint32_t)d0);
    }

    d0 = 0x00004800;
    d1 = (int32_t)rd32(m, a4 + 0x28u);
    d0 = (d0 - d1) >> 5;
    d1 += d0;
    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    wr32(m, a4 + 0x28u, (uint32_t)d1);
    wr32(m, a4 + 0x2Cu,
         (rd32(m, a4 + 0x2Cu) + (uint32_t)d1) & 0x0007FFFFu);

    r->a[0] = rd32(m, a4 + 0x30u);
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x2Cu));
    r->d[3] = 8u;
    r->d[0] = rd32(m, a4 + 4u);
    r->d[1] = rd32(m, a4 + 8u);
    r->d[2] = rd32(m, a4 + 0x0Cu);
    push_long(m, r, 0x00027F8Eu);
    sub_02BF90(m, r);

    if (rd32(m, a4 + 0x0Cu) != 0u) {
        d0 = (int32_t)rd32(m, a4 + 4u);
        d1 = (int32_t)rd32(m, a4 + 8u);
        d2 = (int32_t)rd32(m, a4 + 0x0Cu);
        r->d[0] = (uint32_t)d0;
        r->d[1] = (uint32_t)d1;
        d3 = d2 >> 4;
        d2 -= d3;
        d3 = d2 + 0x00000200;
        r->d[2] = (uint32_t)d2;
        r->d[3] = (uint32_t)d3;
        if ((uint32_t)d3 <= 0x00000400u) {
            wr32(m, a4 + 0x0Cu, 0u);
            goto ground_emit;
        }
        wr32(m, a4 + 0x0Cu, (uint32_t)d2);
        r->d[3] = 8u;
        push_long(m, r, 0x00027FC2u);
        sub_0295A8(m, r);
        goto bounds_check;
    }

ground_emit:
    r->d[3] = 8u;
    r->d[0] = rd32(m, a4 + 4u);
    r->d[1] = rd32(m, a4 + 8u);
    push_long(m, r, 0x00027FD4u);
    sub_02CE84(m, r);
    if ((int8_t)rd8(m, a5 - 0x5CE5u) < 0) {
        push_long(m, r, 0x00027FDEu);
        sub_02817E(m, r);
    }

bounds_check:
    u0 = (uint16_t)(r->d[0] + 0x00E8u);
    r->d[0] = set_word(r->d[0], u0);
    if (u0 > 0x01D0u) {                            /* 0x027FE2 (no capture reaches it yet, not counted) */
        wr32(m, a4, 0xFFFFFFFFu);
        r->a[7] += 4u;
        return 0;
    }
    u1 = (uint16_t)(r->d[1] + 0x0148u);
    r->d[1] = set_word(r->d[1], u1);
    if (u1 > 0x0290u) {                            /* 0x027FEE (no capture reaches it yet, not counted) */
        wr32(m, a4, 0xFFFFFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    if (rd32(m, a4 + 0x0Cu) == 0u &&
        (int16_t)rd16(m, a4 + 0x1Cu) < 0) {
        r->a[7] += 4u;
        return 0;
    }

    d2 = (int32_t)(rd32(m, a4 + 4u) - rd32(m, a5 - 0x2968u)) >> 8;
    d3 = (int32_t)rd32(m, a4 + 8u) >> 8;
    r->d[2] = (uint32_t)d2;
    r->d[3] = (uint32_t)d3;

    if (((int16_t)d2 >= 0x004C && (int32_t)rd32(m, a4 + 0x10u) >= 0) ||
        ((int16_t)d2 <= -0x004C && (int32_t)rd32(m, a4 + 0x10u) < 0)) {
        if (rd16(m, a4 + 0x1Cu) == 0x0059u) {
            d0 = (-(int32_t)rd32(m, a4 + 0x10u)) >> 2;
            r->d[0] = (uint32_t)d0;
            wr32(m, a4 + 0x10u, (uint32_t)d0);
        } else {
            d0 = (int32_t)rd32(m, a4 + 0x10u) >> 3;
            r->d[0] = (uint32_t)d0;
            wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) - (uint32_t)d0);
        }
    }

    if (((int16_t)d3 >= 0x007C && (int32_t)rd32(m, a4 + 0x14u) >= 0) ||
        ((int16_t)d3 <= -0x007C && (int32_t)rd32(m, a4 + 0x14u) < 0)) {
        if (rd16(m, a4 + 0x1Cu) == 0x0059u) {
            d0 = (-(int32_t)rd32(m, a4 + 0x14u)) >> 2;
            r->d[0] = (uint32_t)d0;
            wr32(m, a4 + 0x14u, (uint32_t)d0);
        } else {
            d0 = (int32_t)rd32(m, a4 + 0x14u) >> 3;
            r->d[0] = (uint32_t)d0;
            wr32(m, a4 + 0x14u, rd32(m, a4 + 0x14u) - (uint32_t)d0);
        }
    }

    r->a[7] += 4u;
    return 0;
}

int Gl_027D36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4;
    unsigned i;

    if ((int8_t)rd8(m, a5 - 0x5CF6u) < 0) {        /* 0x027D36..0x027D3A (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                             /* 0x027D3C rts */
        return 0;
    }

    a4 = a5 - 0x2FBCu;                             /* 0x027D3E lea.l -$2fbc(a5),a4 */
    r->a[4] = a4;
    for (i = 0u; i < 16u; i++) {
        if ((int16_t)rd16(m, a4) >= 0) {           /* 0x027D42..0x027D44 tst.w (a4) ; bmi.b */
            uint32_t fn = rd32(m, a4);
            push_long(m, r, 0x00027D4Au + i * 0x0Cu); /* jsr ([a4]) */
            if (fn == 0x00027E88u) {
                if (sub_027E88(m, r) < 0) {
                    return -1;
                }
            } else {
                return -1;                         /* other slot handlers (no capture reaches it yet, not counted) */
            }
        }
        a4 += 0x40u;                               /* lea.l $40(a4),a4 */
        r->a[4] = a4;
    }

    r->a[7] += 4u;                                 /* 0x027E02 rts */
    return 0;
}
