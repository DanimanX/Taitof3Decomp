/* ROM 0x028758: update hovering boss/enemy part, check collision/HP, and queue sprites */
#include "gl_auto.h"

static uint32_t divs_w(int32_t dividend, int16_t divisor)
{
    int16_t quot = (int16_t)(dividend / divisor);
    int16_t rem = (int16_t)(dividend % divisor);
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)quot;
}

static int probe_tilemap_nonzero(const f3mem_t *m, const f3regs_t *r)
{
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)r->d[2]) == 0u) {
        return 0;
    }
    return rd16(m, r->a[2] + 2u + (int32_t)(int16_t)r->d[0]) != 0u;
}

static int sGl_025A0E(const f3mem_t *m, f3regs_t *r, uint32_t base_ram, uint32_t scale_off, uint32_t scroll_off)
{
    uint8_t scale_b = rd8(m, r->a[5] - scale_off);
    uint16_t d0w, d1w, d2w;
    int nz = 1;

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | scale_b;
    if (scale_b != 0u) {
        int16_t f = (int16_t)(0x100 - (int16_t)scale_b);
        r->d[2] = set_word(r->d[2], (uint16_t)f);
        r->d[0] = (uint32_t)(((int32_t)(int16_t)r->d[0] * (int32_t)f) >> 8);
        r->d[1] = (uint32_t)(((int32_t)(int16_t)r->d[1] * (int32_t)f) >> 8);
    }

    d0w = (uint16_t)r->d[0] + 0x68u;
    d1w = (uint16_t)r->d[1] + 0x98u;
    d0w = (uint16_t)(((d0w + rd16(m, r->a[5] - scroll_off)) << 4) & 0x1F00u);
    d1w = (uint16_t)((((int16_t)(d1w + rd16(m, r->a[5] - (scroll_off - 2u)))) >> 2) & 0x00FCu);

    r->a[2] = base_ram;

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
    nz = rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d0w) != 0u;

done:
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->a[7] += 4u;
    return nz;
}

/* ROM 0x009E4E: sine lookup from ROM table at 0x009EF6 */
static int sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);

    r->a[0] = 0x00009EF6u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u);
    r->a[7] += 4u;
    return 0;
}

/* 0x009E5E (no capture reaches it yet, not counted) */
static int sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);

    r->a[0] = 0x00009F76u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u);
    r->a[7] += 4u;
    return 0;
}

static int sGl_sprite_emit_406b6a(const f3mem_t *m, f3regs_t *r, uint32_t handler, int use_d4)
{
    uint32_t a1 = rd32(m, r->a[5] - 0x199Cu);

    r->a[1] = a1;
    if (a1 >= 0x00406B6Au) {
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }
    wr16(m, r->a[5] - 0x1998u, (uint16_t)(rd16(m, r->a[5] - 0x1998u) + 1u));
    r->d[0] = (uint32_t)((int32_t)(r->d[0] - rd32(m, r->a[5] - 0x2968u)) >> 8);
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);
    wr16(m, a1, 0u);
    wr16(m, a1 + 2u, use_d4 ? (uint16_t)r->d[4] : 0u);
    wr16(m, a1 + 4u, (uint16_t)r->d[3]);
    wr16(m, a1 + 6u, (uint16_t)r->d[0]);
    wr16(m, a1 + 8u, (uint16_t)r->d[1]);
    wr16(m, a1 + 10u, (uint16_t)r->d[5]);
    wr32(m, a1 + 12u, r->a[0]);
    wr32(m, a1 + 16u, handler);
    r->a[1] = a1 + 20u;
    wr32(m, r->a[5] - 0x199Cu, r->a[1]);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x02CDC4: append sprite entry with ROM handler 0x0323F6 to 0x406B6A list */
static int sGl_02CDC4(const f3mem_t *m, f3regs_t *r)
{
    return sGl_sprite_emit_406b6a(m, r, 0x000323F6u, 0);
}

/* ROM 0x02CE84: append sprite entry with ROM handler 0x032446 to 0x406B6A list */
static int sGl_02CE84(const f3mem_t *m, f3regs_t *r)
{
    return sGl_sprite_emit_406b6a(m, r, 0x00032446u, 0);
}

/* 0x02CFC4 (no capture reaches it yet, not counted) */
static int sGl_02CFC4(const f3mem_t *m, f3regs_t *r)
{
    return sGl_sprite_emit_406b6a(m, r, 0x000325E4u, 1);
}

/* 0x02CD84 (no capture reaches it yet, not counted) */
static int sGl_02CD84(const f3mem_t *m, f3regs_t *r)
{
    return sGl_sprite_emit_406b6a(m, r, 0x000326E4u, 1);
}

/* 0x027CCA (no capture reaches it yet, not counted) */
static int sGl_027CCA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d3w = (uint16_t)(r->d[3] & 0xFFu);
    uint16_t d4w;
    uint32_t a0;

    r->d[3] = set_word(r->d[3], d3w);
    if (d3w == 0u) {
        r->a[7] += 4u;
        return 0;
    }

    d4w = 0x0Fu;
    a0 = r->a[5] - 0x2FBCu;
    while ((int16_t)rd16(m, a0) >= 0) {
        a0 += 0x40u;
        d4w = (uint16_t)(d4w - 1u);
        if (d4w == 0xFFFFu) {
            r->d[4] = set_word(r->d[4], d4w);
            r->a[0] = a0;
            r->a[7] += 4u;
            return 0;
        }
    }
    r->d[4] = set_word(r->d[4], d4w);
    r->a[0] = a0;

    wr32(m, a0, rd32(m, 0x00027C78u + (uint32_t)(int32_t)(int16_t)d3w * 4u));
    wr32(m, a0 + 4u, r->d[0]);
    wr32(m, a0 + 8u, r->d[1]);
    wr32(m, a0 + 12u, r->d[2]);
    wr16(m, a0 + 0x1Cu, 0u);
    if (d3w == 4u) {
        uint16_t d5w;

        r->a[1] = a0;
        r->d[2] = 0u;
        r->d[3] = 0x1000u;
        push_long(m, r, 0x00027D0Cu);
        Gl_00AFA4(m, r);
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] + r->d[0]);
        d5w = (uint16_t)r->d[5];
        r->d[0] = set_word(r->d[0], d5w);
        push_long(m, r, 0x00027D16u);
        sGl_009E5E(m, r);
        r->d[0] = (uint32_t)(((int32_t)(int16_t)r->d[6] * (int32_t)(int16_t)r->d[0]) >> 6);
        wr32(m, r->a[1] + 0x10u, r->d[0]);
        r->d[0] = set_word(r->d[0], d5w);
        push_long(m, r, 0x00027D26u);
        sGl_009E4E(m, r);
        r->d[0] = (uint32_t)((((int32_t)(int16_t)r->d[6] * (int32_t)(int16_t)r->d[0]) >> 6) + 0x200);
        wr32(m, r->a[1] + 0x14u, r->d[0]);
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x02BE42: project object (D0,D1,D2) onto background tilemap layer and queue sprite (0x32404) if visible */
static int sGl_02BE42(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d3w;
    uint16_t d6w;

    d3w = rd16(m, r->a[4] + 2u) & 1u;
    r->d[3] = set_word(r->d[3], d3w);
    if (d3w != rd16(m, r->a[5] - 0x7F62u)) {
        r->a[7] += 4u;
        return 0;
    }

    r->d[0] -= rd32(m, r->a[5] - 0x2968u);
    r->d[3] = 0u;
    d6w = rd16(m, r->a[5] + 0x45CAu);
    r->d[6] = set_word(r->d[6], d6w);
    if ((int16_t)d6w < 0) {
        r->a[7] += 4u;
        return 0;
    }

    r->a[2] = r->a[5] + 0x45CCu;
    do {
        uint32_t d7 = r->d[2] - rd32(m, r->a[2]) + 0xC000u;

        r->d[7] = d7;
        if (d7 < 0xC000u) {
            uint16_t d7w;
            uint16_t d2w;
            int nz;

            push_long(m, r, r->a[2]);
            push_long(m, r, r->d[2]);
            push_long(m, r, r->d[1]);
            push_long(m, r, r->d[0]);

            d7w = rd16(m, r->a[2] + 6u);
            r->d[7] = set_word(r->d[7], d7w);
            r->d[0] = divs_w((int32_t)r->d[0], (int16_t)d7w);
            r->d[1] = divs_w((int32_t)r->d[1], (int16_t)d7w);
            d2w = rd16(m, r->a[2] + 4u);
            r->d[2] = set_word(r->d[2], d2w);

            push_word(m, r, d2w);
            push_word(m, r, (uint16_t)r->d[1]);
            push_word(m, r, (uint16_t)r->d[0]);

            push_long(m, r, 0x0002BE9Eu);
            if (d2w == 0u) {
                nz = sGl_025A0E(m, r, 0x00610000u, 0x7F34u, 0x46F2u);
            } else if (d2w == 1u) {
                nz = sGl_025A0E(m, r, 0x00612000u, 0x7F32u, 0x44F2u);
            } else if (d2w == 2u) {
                Gl_025AF6(m, r);
                nz = probe_tilemap_nonzero(m, r);
            } else if (d2w == 3u) {
                Gl_025B6A(m, r);
                nz = probe_tilemap_nonzero(m, r);
            } else {
                return -1;
            }

            if (nz) {
                uint32_t list_ptr_off;
                uint32_t list_cnt_off;
                uint32_t list_end;
                uint32_t tbl_base = 0x0002EE74u;
                uint32_t a1;

                r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
                r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
                r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 4u);
                r->a[7] += 22u;

                if (d2w == 0u) {
                    list_ptr_off = 0x138Eu;
                    list_cnt_off = 0x1392u;
                    list_end = 0x00409894u;
                } else if (d2w == 1u) {
                    list_ptr_off = 0x1D9Au;
                    list_cnt_off = 0x1D9Eu;
                    list_end = 0x0040A2A0u;
                } else if (d2w == 2u) {
                    list_ptr_off = 0x27A6u;
                    list_cnt_off = 0x27AAu;
                    list_end = 0x0040ACACu;
                } else {
                    list_ptr_off = 0x31B2u;
                    list_cnt_off = 0x31B6u;
                    list_end = 0x0040B6B8u;
                }

                a1 = rd32(m, r->a[5] + list_ptr_off);
                r->a[1] = a1;
                if (a1 < list_end) {
                    wr16(m, r->a[5] + list_cnt_off, (uint16_t)(rd16(m, r->a[5] + list_cnt_off) + 1u));
                    wr16(m, a1, 0u);
                    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, tbl_base + (uint32_t)(int32_t)(int16_t)r->d[7]);
                    wr16(m, a1 + 2u, (uint16_t)r->d[4]);
                    wr16(m, a1 + 4u, (uint16_t)r->d[3]);
                    wr16(m, a1 + 6u, (uint16_t)r->d[0]);
                    wr16(m, a1 + 8u, (uint16_t)r->d[1]);
                    wr16(m, a1 + 10u, (uint16_t)r->d[5]);
                    wr32(m, a1 + 12u, r->a[0]);
                    wr32(m, a1 + 16u, 0x00032404u);
                    r->a[1] = a1 + 20u;
                    wr32(m, r->a[5] + list_ptr_off, r->a[1]);
                }
                r->a[7] += 4u;
                return 0;
            }

            r->a[7] += 6u;
            r->d[0] = rd32(m, r->a[7]);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[2] = rd32(m, r->a[7] + 12u);
            r->a[7] += 16u;
        }
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + 0x40u));
        r->a[2] += 8u;
        d6w = (uint16_t)(d6w - 1u);
        r->d[6] = set_word(r->d[6], d6w);
    } while (d6w != 0xFFFFu);

    r->a[7] += 4u;
    return 0;
}

int Gl_028758(const f3mem_t *m, f3regs_t *r)
{
    uint8_t b74;
    uint32_t d0;
    uint32_t d1;
    uint16_t d0w;
    uint16_t d1w;
    uint16_t d5w;

    /* 0x028758..0x02876C */
    b74 = (uint8_t)(rd8(m, r->a[4] + 0x74u) + 1u);
    wr8(m, r->a[4] + 0x74u, b74);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b74;
    push_long(m, r, 0x00028766u);
    sGl_009E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3) + rd32(m, r->a[4] + 0x70u);
    wr32(m, r->a[4] + 8u, r->d[0]);

    /* 0x028770..0x028790 */
    d0 = ((int32_t)rd32(m, r->a[4] + 0x0Cu) > (int32_t)0xFFFF6000u) ? 0xFFFFFF90u : 0xFFFFFE80u;
    d1 = rd32(m, r->a[4] + 0x1Cu);
    d0 = (uint32_t)((int32_t)(d0 - d1) >> 4);
    d1 += d0;
    wr32(m, r->a[4] + 0x1Cu, d1);
    wr32(m, r->a[4] + 0x0Cu, rd32(m, r->a[4] + 0x0Cu) + d1);
    r->d[0] = d0;
    r->d[1] = d1;

    /* 0x028794 jsr $25656.l */
    push_long(m, r, 0x0002879Au);
    Gl_025656(m, r);

    /* 0x02879A..0x0287B4 */
    d0w = (uint16_t)r->d[1];
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {
        uint16_t hp;

        d0w &= 0x3FFFu;
        r->d[0] = set_word(r->d[0], d0w);
        hp = (uint16_t)(rd16(m, r->a[4] + 0x36u) - d0w);
        wr16(m, r->a[4] + 0x36u, hp);
        if ((int16_t)hp < 0) {
            uint16_t d7w;
            uint16_t d0w2;

            /* 0x028860..0x028892 */
            r->d[0] = 0x100u;
            push_long(m, r, 0x0002886Cu);
            Gl_001F24(m, r);
            r->d[0] = rd32(m, r->a[4] + 8u);
            r->d[1] = rd32(m, r->a[4] + 0x0Cu);
            r->d[2] = 0u;
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | rd8(m, r->a[4] + 0x40u);
            push_long(m, r, 0x0002887Cu);
            sGl_027CCA(m, r);
            r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, r->a[4] + 0x60u) >> 2));
            wr16(m, r->a[4] + 0x60u, (uint16_t)r->d[0]);
            wr16(m, r->a[4] + 0x76u, 0u);
            wr32(m, r->a[4] + 4u, 0x00028894u);

            /* 0x02889C..0x028906 */
            d0w2 = 0x0240u;
            d7w = rd16(m, r->a[4] + 0x76u);
            d0w2 = (uint16_t)(d0w2 - d7w);
            d0w2 = (uint16_t)((int16_t)d0w2 >> 5);
            d7w = (uint16_t)(d7w + d0w2);
            r->d[0] = set_word(r->d[0], d0w2);
            r->d[7] = set_word(r->d[7], d7w);
            if (d7w >= 0x0100u) {
                wr16(m, r->a[4], 0u);
                r->a[7] += 4u;
                return 0;
            }
            wr16(m, r->a[4] + 0x76u, d7w);
            r->d[4] = set_word(r->d[4], d7w);
            if (rd16(m, r->a[5] - 0x7F62u) != 0u) {
                uint16_t d5k = (uint16_t)((rd16(m, r->a[4] + 0x60u) + 1u) & 7u);
                r->d[7] = (uint32_t)((int32_t)(int16_t)d7w << 5);
                r->d[5] = set_word(r->d[5], d5k);
                wr16(m, r->a[4] + 0x60u, d5k);
                r->d[3] = 8u;
                r->d[0] = rd32(m, r->a[4] + 8u) - r->d[7];
                r->d[1] = rd32(m, r->a[4] + 0x0Cu);
                r->a[0] = 0x000C02F0u;
                push_long(m, r, 0x000288E4u);
                sGl_02CFC4(m, r);
                r->d[0] = rd32(m, r->a[4] + 8u) + r->d[7];
                r->d[1] = rd32(m, r->a[4] + 0x0Cu);
                r->a[0] = 0x000C0320u;
                return sGl_02CFC4(m, r);
            }
            r->d[3] = 8u;
            r->d[0] = rd32(m, r->a[4] + 8u);
            r->d[1] = rd32(m, r->a[4] + 0x0Cu);
            r->a[0] = 0x000C02EAu;
            return sGl_02CD84(m, r);
        }
        if ((int16_t)rd16(m, r->a[4] + 0x3Au) < 0) {
            wr16(m, r->a[4] + 0x3Au, 1u);
        }
    }

    /* 0x0287B6..0x0287F0 */
    d5w = (uint16_t)((rd16(m, r->a[4] + 0x60u) + 1u) & 0x1Fu);
    wr16(m, r->a[4] + 0x60u, d5w);
    d5w = (uint16_t)(((d5w >> 2) * 2u) + rd16(m, r->a[5] - 0x7F62u));
    r->d[5] = set_word(r->d[5], d5w);
    r->a[0] = rd32(m, 0x0002890Cu + (uint32_t)(int32_t)(int16_t)d5w * 4u);
    r->d[3] = 8u;
    d0w = rd16(m, r->a[4] + 0x3Au);
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w >= 0) {
        d0w = (uint16_t)(d0w - 1u);
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, r->a[4] + 0x3Au, d0w);
        if ((int16_t)d0w >= 0) {
            r->d[3] = 2u;
        }
    }
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 0x0Cu);
    push_long(m, r, 0x000287F0u);
    sGl_02CDC4(m, r);
    wr16(m, r->a[4] + 0x26u, (uint16_t)r->d[1]);

    /* 0x0287F4..0x028806 */
    d5w |= 1u;
    r->d[5] = set_word(r->d[5], d5w);
    r->a[0] = rd32(m, 0x0002890Cu + (uint32_t)(int32_t)(int16_t)d5w * 4u);
    r->d[3] = 8u;
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 0x0Cu);
    r->d[2] = rd32(m, r->a[4] + 0x10u);
    push_long(m, r, 0x0002880Cu);
    if (sGl_02BE42(m, r) < 0) {
        return -1;
    }

    /* 0x02880C tst.w -$7f62(a5) ; bne.b $28846 */
    if (rd16(m, r->a[5] - 0x7F62u) == 0u) {
        wr32(m, r->a[4] + 0x64u, rd32(m, r->a[4] + 0x64u) + 0x8000u);
        d0w = rd16(m, r->a[4] + 0x62u);
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w <= rd16(m, r->a[4] + 0x64u)) {
            wr16(m, r->a[4] + 0x64u, (uint16_t)(rd16(m, r->a[4] + 0x64u) - d0w));
        }
        r->a[0] = rd32(m, r->a[4] + 0x6Cu);
        r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x64u));
        r->d[3] = ((int16_t)rd16(m, r->a[4] + 0x3Au) < 0) ? 8u : 2u;
        r->d[0] = rd32(m, r->a[4] + 8u);
        r->d[1] = rd32(m, r->a[4] + 0x0Cu);
        r->a[1] = rd32(m, r->a[4] + 0x68u);
        push_long(m, r, 0x00028846u);
        /* 0x028844 jsr (a1) */
        if (r->a[1] == 0x0002CE84u) {
            sGl_02CE84(m, r);
        } else {
            return -1;
        }
    }

    /* 0x028846..0x02885E */
    d1w = (uint16_t)(rd16(m, r->a[4] + 0x26u) + 0x110u);
    r->d[1] = set_word(r->d[1], d1w);
    if (d1w > 0x0220u || (int8_t)rd8(m, r->a[5] - 0x5CF6u) < 0) {
        wr16(m, r->a[4], 0u);
    }
    r->a[7] += 4u;
    return 0;
}
