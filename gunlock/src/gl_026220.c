/* ROM 0x026220: initialize lock-on gauge header tiles and render initial P1/P2 gauge */
#include "gl_auto.h"

/* ROM 0x001D72: write null-terminated byte string at A1 into tilemap at A0 (stride 0x80) */
static int sGl_001D72(const f3mem_t *m, f3regs_t *r)
{
    /* 0x001D72 move.b (a1)+,d1 ; beq.b $1d7e ; move.w d1,(a0) ; lea.l $80(a0),a0 ; bra.b */
    for (;;) {
        uint8_t ch = rd8(m, r->a[1]);
        r->a[1] += 1u;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {
            /* 0x001D7E rts */
            r->a[7] += 4u;
            return 0;
        }
        wr16(m, r->a[0], (uint16_t)r->d[1]);
        r->a[0] += 0x80u;
    }
}

/* ROM 0x026872: draw lock-on gauge label tiles for P1 or P2 */
static int sGl_026872(const f3mem_t *m, f3regs_t *r)
{
    /* 0x026872 tst.w (a4) ; bne.b $26896 */
    if (rd16(m, r->a[4]) == 0u) {
        /* 0x026876..0x026894 */
        r->d[1] = set_word(r->d[1], 0x6200u);
        r->a[0] = 0x0061C204u;
        r->a[1] = 0x000268B6u;
        push_long(m, r, 0x0002688Cu);
        sGl_001D72(m, r);
        wr16(m, r->a[0], 0xE2E6u);
        wr16(m, r->a[0] + 0x80u, 0u);
        r->a[7] += 4u;
        return 0;
    }

    /* 0x026896..0x0268B4 (no capture reaches it yet, not counted) */
    r->d[1] = set_word(r->d[1], 0x6400u);
    r->a[0] = 0x0061C884u;
    wr16(m, r->a[0] - 0x80u, 0u);
    r->a[1] = 0x000268B6u;
    push_long(m, r, 0x000268B0u);
    sGl_001D72(m, r);
    wr16(m, r->a[0], 0xE4E6u);
    r->a[7] += 4u;
    return 0;
}

static void fill_gauge_tiles(const f3mem_t *m, f3regs_t *r, uint16_t tile, int16_t count, int32_t step)
{
    uint16_t d0w = tile;
    uint16_t d1w = (uint16_t)((d0w & 0xFF00u) | ((uint8_t)d0w + 1u));

    /* 0x0262AA..0x02630E / 0x026394..0x0263F8 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    for (;;) {
        if (step > 0 ? (r->a[0] >= r->a[3]) : (r->a[0] <= r->a[3])) {
            return;
        }
        wr16(m, r->a[0], d0w);
        wr16(m, r->a[0] - 2u, d1w);
        r->a[0] = (uint32_t)((int32_t)r->a[0] + step);
        count = (int16_t)(count - 1);
        r->d[2] = set_word(r->d[2], (uint16_t)count);
        if (count == -1) {
            return;
        }
    }
}

int Gl_026220(const f3mem_t *m, f3regs_t *r)
{
    uint16_t v8e, vc4, d1w;
    int16_t cnt;

    /* 0x026220 jsr $26872(pc) */
    push_long(m, r, 0x00026224u);
    sGl_026872(m, r);

    v8e = rd16(m, r->a[4] + 0x8Eu);
    vc4 = rd16(m, r->a[4] + 0xC4u);

    /* 0x026224 tst.w (a4) ; bne.w $26314 */
    if (rd16(m, r->a[4]) == 0u) {
        /* 0x02622A..0x02623E */
        wr16(m, r->a[4] + 0xC8u, v8e);
        wr16(m, r->a[4] + 0xCAu, vc4);
        wr32(m, r->a[4] + 0xC0u, 0x00026240u);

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
            fill_gauge_tiles(m, r, 0x62E4u, cnt, 0x80);
            r->a[7] += 4u;
            return 0;
        }

        /* 0x02629E..0x0262C0 */
        cnt = (int16_t)((int16_t)v8e - (int16_t)vc4 - 1);
        r->d[2] = set_word(r->d[2], (uint16_t)cnt);
        if (cnt >= 0) {
            fill_gauge_tiles(m, r, 0x62E0u, cnt, 0x80);
            if (r->a[0] >= r->a[3]) {
                r->a[7] += 4u;
                return 0;
            }
        }

        /* 0x0262C4..0x0262EC */
        d1w = vc4;
        if (d1w > v8e) {
            d1w = v8e;
        }
        cnt = (int16_t)(d1w - 1u);
        r->d[2] = set_word(r->d[2], (uint16_t)cnt);
        if (cnt >= 0) {
            fill_gauge_tiles(m, r, 0x62E2u, cnt, 0x80);
            if (r->a[0] >= r->a[3]) {
                r->a[7] += 4u;
                return 0;
            }
        }

        /* 0x0262F0..0x026312 */
        cnt = (int16_t)(7 - (int16_t)v8e);
        r->d[2] = set_word(r->d[2], (uint16_t)cnt);
        if (cnt >= 0) {
            fill_gauge_tiles(m, r, 0x62E4u, cnt, 0x80);
        }
        r->a[7] += 4u;
        return 0;
    }

    /* 0x026314 (no capture reaches it yet, not counted) */
    wr16(m, r->a[4] + 0xC8u, v8e);
    wr16(m, r->a[4] + 0xCAu, vc4);
    wr32(m, r->a[4] + 0xC0u, 0x0002632Au);
    r->a[0] = 0x0061CB82u;
    r->a[3] = r->a[0] - 0x400u;
    if (rd8(m, r->a[5] - 0x5D1Au) != 0u && rd8(m, r->a[5] - 0x5D18u) != 0u) {
        r->a[3] = r->a[0] - 0x200u;
        wr32(m, r->a[3] - 2u, 0u);
        wr32(m, r->a[3] - 0x82u, 0u);
        wr32(m, r->a[3] - 0x102u, 0u);
        wr32(m, r->a[3] - 0x182u, 0u);
    }
    if (rd8(m, r->a[5] - 0x5D18u) == 0u || rd8(m, r->a[4] + 0x29u) == 1u) {
        cnt = 7;
        r->d[2] = set_word(r->d[2], (uint16_t)cnt);
        fill_gauge_tiles(m, r, 0xE2E4u, cnt, -0x80);
        r->a[7] += 4u;
        return 0;
    }
    cnt = (int16_t)((int16_t)v8e - (int16_t)vc4 - 1);
    r->d[2] = set_word(r->d[2], (uint16_t)cnt);
    if (cnt >= 0) {
        fill_gauge_tiles(m, r, 0xE2E0u, cnt, -0x80);
        if (r->a[0] <= r->a[3]) {
            r->a[7] += 4u;
            return 0;
        }
    }
    d1w = vc4;
    if (d1w > v8e) {
        d1w = v8e;
    }
    cnt = (int16_t)(d1w - 1u);
    r->d[2] = set_word(r->d[2], (uint16_t)cnt);
    if (cnt >= 0) {
        fill_gauge_tiles(m, r, 0xE2E2u, cnt, -0x80);
        if (r->a[0] <= r->a[3]) {
            r->a[7] += 4u;
            return 0;
        }
    }
    cnt = (int16_t)(7 - (int16_t)v8e);
    r->d[2] = set_word(r->d[2], (uint16_t)cnt);
    if (cnt >= 0) {
        fill_gauge_tiles(m, r, 0xE2E4u, cnt, -0x80);
    }
    r->a[7] += 4u;
    return 0;
}
