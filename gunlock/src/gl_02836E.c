/* ROM 0x02836E: update enemy/item falling object, check player pickup, and queue sprites */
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

/* ROM 0x02BF90: project object (D0,D1,D2) onto background tilemap layer and queue sprite if visible */
static int sGl_02BF90(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d3w;
    uint16_t d6w;

    /* 0x02BF90..0x02BF9C */
    d3w = rd16(m, r->a[4] + 2u) & 1u;
    r->d[3] = set_word(r->d[3], d3w);
    if (d3w != rd16(m, r->a[5] - 0x7F62u)) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x02BFA0..0x02BFAA */
    r->d[0] -= rd32(m, r->a[5] - 0x2968u);
    r->d[3] = 0u;
    d6w = rd16(m, r->a[5] + 0x45CAu);
    r->d[6] = set_word(r->d[6], d6w);
    if ((int16_t)d6w < 0) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x02BFAE */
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

            push_long(m, r, 0x0002BFECu);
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
                uint32_t tbl_base;
                uint32_t a1;

                /* 0x02BFF6..0x02BFFE */
                r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
                r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
                r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 4u);
                r->a[7] += 22u;

                if (d2w == 0u) {
                    list_ptr_off = 0x138Eu;
                    list_cnt_off = 0x1392u;
                    list_end = 0x00409894u;
                    tbl_base = 0x0002EE74u;
                } else if (d2w == 1u) {
                    list_ptr_off = 0x1D9Au;
                    list_cnt_off = 0x1D9Eu;
                    list_end = 0x0040A2A0u;
                    tbl_base = 0x0002EE74u;
                } else if (d2w == 2u) {
                    list_ptr_off = 0x27A6u;
                    list_cnt_off = 0x27AAu;
                    list_end = 0x0040ACACu;
                    tbl_base = 0x0002EE74u;
                } else {
                    list_ptr_off = 0x31B2u;
                    list_cnt_off = 0x31B6u;
                    list_end = 0x0040B6B8u;
                    tbl_base = 0x0002EE74u;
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
                    wr32(m, a1 + 16u, 0x0003247Cu);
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

/* ROM 0x02CE84: append sprite entry with ROM handler 0x032446 to 0x406B6A list */
static int sGl_02CE84(const f3mem_t *m, f3regs_t *r)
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
    wr16(m, a1 + 2u, 0u);
    wr16(m, a1 + 4u, (uint16_t)r->d[3]);
    wr16(m, a1 + 6u, (uint16_t)r->d[0]);
    wr16(m, a1 + 8u, (uint16_t)r->d[1]);
    wr16(m, a1 + 10u, (uint16_t)r->d[5]);
    wr32(m, a1 + 12u, r->a[0]);
    wr32(m, a1 + 16u, 0x00032446u);
    r->a[1] = a1 + 20u;
    wr32(m, r->a[5] - 0x199Cu, r->a[1]);
    r->a[7] += 4u;
    return 0;
}

int Gl_02836E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w20;
    uint16_t w1c;
    uint32_t d0;
    uint32_t d1;

    /* 0x02836E tst.w $20(a4) ; bmi.b $2837a */
    w20 = rd16(m, r->a[4] + 0x20u);
    if ((int16_t)w20 >= 0) {
        /* 0x028374 subq.w #$1,$20(a4) ; bra.b $283ac */
        wr16(m, r->a[4] + 0x20u, (uint16_t)(w20 - 1u));
    } else {
        /* 0x02837A movem.l $4(a4),d0-d1 ; jsr $259c2.l */
        r->d[0] = rd32(m, r->a[4] + 4u);
        r->d[1] = rd32(m, r->a[4] + 8u);
        push_long(m, r, 0x00028386u);
        Gl_0259C2(m, r);
        /* 0x028386 beq.w $283ac */
        if (r->d[0] != 0u) {
            /* 0x02838A..0x0283A8 (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    /* 0x0283AC subq.w #$1,$1c(a4) ; bmi.b $283d8 */
    w1c = (uint16_t)(rd16(m, r->a[4] + 0x1Cu) - 1u);
    wr16(m, r->a[4] + 0x1Cu, w1c);
    if ((int16_t)w1c >= 0) {
        /* 0x0283B2..0x0283D6 */
        d1 = rd32(m, r->a[4] + 0x10u);
        d0 = (uint32_t)((int32_t)d1 >> 5);
        d1 -= d0;
        wr32(m, r->a[4] + 0x10u, d1);
        wr32(m, r->a[4] + 4u, rd32(m, r->a[4] + 4u) + d1);

        d1 = rd32(m, r->a[4] + 0x14u);
        d0 = (uint32_t)((int32_t)d1 >> 5);
        d1 -= d0;
        wr32(m, r->a[4] + 0x14u, d1);
        wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + d1);
    } else {
        /* 0x0283D8..0x0283F0 */
        int32_t d1s = (int32_t)rd32(m, r->a[4] + 0x14u) - 2;
        if (d1s < -0x200) {
            d1s = -0x200;
        }
        d1 = (uint32_t)d1s;
        wr32(m, r->a[4] + 0x14u, d1);
        wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + d1);
    }

    /* 0x0283F4..0x02840C */
    d0 = 0x4800u;
    d1 = rd32(m, r->a[4] + 0x28u);
    d0 = (uint32_t)((int32_t)(d0 - d1) >> 5);
    d1 += d0;
    wr32(m, r->a[4] + 0x28u, d1);
    wr32(m, r->a[4] + 0x2Cu, (rd32(m, r->a[4] + 0x2Cu) + d1) & 0x7FFFFu);

    /* 0x028414..0x028424 */
    r->a[0] = rd32(m, r->a[4] + 0x30u);
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x2Cu));
    r->d[3] = 8u;
    r->d[0] = rd32(m, r->a[4] + 4u);
    r->d[1] = rd32(m, r->a[4] + 8u);
    r->d[2] = rd32(m, r->a[4] + 0x0Cu);
    push_long(m, r, 0x0002842Au);
    if (sGl_02BF90(m, r) < 0) {
        return -1;
    }

    /* 0x02842A..0x028434 */
    r->d[3] = 8u;
    r->d[0] = rd32(m, r->a[4] + 4u);
    r->d[1] = rd32(m, r->a[4] + 8u);
    push_long(m, r, 0x0002843Au);
    sGl_02CE84(m, r);

    /* 0x02843A..0x02845A */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0xE8u));
    if ((uint16_t)r->d[0] > 0x01D0u) {
        wr32(m, r->a[4], 0xFFFFFFFFu);
        r->a[7] += 4u;
        return 0;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 0x148u));
    if ((uint16_t)r->d[1] > 0x0290u) {
        wr32(m, r->a[4], 0xFFFFFFFFu);
        r->a[7] += 4u;
        return 0;
    }
    r->a[7] += 4u;
    return 0;
}
