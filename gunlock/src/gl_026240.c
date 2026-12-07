/* ROM 0x026240: update P1 lock-on gauge tiles at 0x61C202 when lock counts change */
#include "gl_auto.h"

static void fill_gauge_tiles(const f3mem_t *m, f3regs_t *r, uint16_t tile, int16_t count)
{
    uint16_t d0w = tile;
    uint16_t d1w = (uint16_t)((d0w & 0xFF00u) | ((uint8_t)d0w + 1u));

    /* 0x0262AA..0x0262C0 / 0x0262D6..0x0262EC / 0x0262F8..0x02630E */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    for (;;) {
        if (r->a[0] >= r->a[3]) {
            return;
        }
        wr16(m, r->a[0], d0w);
        wr16(m, r->a[0] - 2u, d1w);
        r->a[0] += 0x80u;
        count = (int16_t)(count - 1);
        r->d[2] = set_word(r->d[2], (uint16_t)count);
        if (count == -1) {
            return;
        }
    }
}

int Gl_026240(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d1w, cur_8e, cur_c4;
    int16_t cnt;

    /* 0x026240..0x02625E */
    d0w = rd16(m, r->a[4] + 0xC8u);
    cur_8e = rd16(m, r->a[4] + 0x8Eu);
    wr16(m, r->a[4] + 0xC8u, cur_8e);
    d1w = rd16(m, r->a[4] + 0xCAu);
    cur_c4 = rd16(m, r->a[4] + 0xC4u);
    wr16(m, r->a[4] + 0xCAu, cur_c4);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    if (d0w == cur_8e && d1w == cur_c4) {
        /* 0x026260 rts */
        r->a[7] += 4u;
        return 0;
    }

    /* 0x026262..0x02628C */
    r->a[0] = 0x0061C202u;
    r->a[3] = r->a[0] + 0x400u;
    if (rd8(m, r->a[5] - 0x5D1Au) != 0u && rd8(m, r->a[5] - 0x5D18u) != 0u) {
        r->a[3] = r->a[0] + 0x200u;
        wr32(m, r->a[3] - 2u, 0u);
        wr32(m, r->a[3] + 0x7Eu, 0u);
        wr32(m, r->a[3] + 0xFEu, 0u);
        wr32(m, r->a[3] + 0x17Eu, 0u);
    }

    /* 0x02628C..0x02629C */
    if (rd8(m, r->a[5] - 0x5D1Au) == 0u || rd8(m, r->a[4] + 0x29u) == 1u) {
        cnt = 7;
        r->d[2] = set_word(r->d[2], (uint16_t)cnt);
        fill_gauge_tiles(m, r, 0x62E4u, cnt);
        r->a[7] += 4u;
        return 0;
    }

    /* 0x02629E..0x0262C0 */
    cnt = (int16_t)((int16_t)cur_8e - (int16_t)cur_c4 - 1);
    r->d[2] = set_word(r->d[2], (uint16_t)cnt);
    if (cnt >= 0) {
        fill_gauge_tiles(m, r, 0x62E0u, cnt);
        if (r->a[0] >= r->a[3]) {
            r->a[7] += 4u;
            return 0;
        }
    }

    /* 0x0262C4..0x0262EC */
    d1w = cur_c4;
    if (d1w > cur_8e) {
        d1w = cur_8e;
    }
    cnt = (int16_t)(d1w - 1u);
    r->d[2] = set_word(r->d[2], (uint16_t)cnt);
    if (cnt >= 0) {
        fill_gauge_tiles(m, r, 0x62E2u, cnt);
        if (r->a[0] >= r->a[3]) {
            r->a[7] += 4u;
            return 0;
        }
    }

    /* 0x0262F0..0x026312 */
    cnt = (int16_t)(7 - (int16_t)cur_8e);
    r->d[2] = set_word(r->d[2], (uint16_t)cnt);
    if (cnt >= 0) {
        fill_gauge_tiles(m, r, 0x62E4u, cnt);
    }
    r->a[7] += 4u;
    return 0;
}
