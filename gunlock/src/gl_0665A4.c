/* ROM 0x0665A4: initialize wave-0/1 enemy position, angle, velocity (via Gl_04B65C), trail/animation (06667C), and draw/update (066C78). */
#include "gl_auto.h"

/* ROM 0x009E4E: D0 = ext.l(word at 0x9EF6 + (D0 & 0xFF)*2), A0 = 0x9EF6. */
static void sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009EF6u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00FFu);
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009EF6u + (uint32_t)(uint16_t)r->d[0] * 2u);
    r->a[7] += 4u;
}

/* ROM 0x009E5E: D0 = ext.l(word at 0x9F76 + (D0 & 0xFF)*2), A0 = 0x9F76. */
static void sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009F76u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00FFu);
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009F76u + (uint32_t)(uint16_t)r->d[0] * 2u);
    r->a[7] += 4u;
}

/* ROM 0x04B638 (local register-faithful copy preserving high bits of D2/D3): D1 = sin*D1, D0 = cos*D1. */
static void sGl_04B638(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d2 = (uint8_t)r->d[0];
    uint16_t d3 = (uint16_t)r->d[1];

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
    r->d[3] = set_word(r->d[3], d3);

    push_long(m, r, 0x0004B642u);
    sGl_009E4E(m, r);
    r->d[1] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[1]);
    r->d[1] <<= 2;
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    r->d[1] = (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu);

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d2;
    push_long(m, r, 0x0004B652u);
    sGl_009E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)d3 * (int32_t)(int16_t)r->d[0]);
    r->d[0] <<= 2;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu);

    r->a[7] += 4u;
}

/* ROM 0x047DEA: seed an animation descriptor at A3 from tables 0x047ECC (D1) and 0x047EEC (D0). */
static void s_047DEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];

    wr16(m, a3, 0xFFFFu);
    wr32(m, a3 + 0x0Cu, rd32(m, 0x00047ECCu + (uint32_t)(int16_t)d1w * 4u));
    r->a[0] = rd32(m, 0x00047EECu + (uint32_t)(int16_t)d0w * 4u);
    wr32(m, a3 + 0x08u, rd32(m, r->a[0]));
    r->a[0] += 4u;
    wr16(m, a3 + 0x02u, rd16(m, r->a[0]));
    r->a[0] += 2u;
    wr32(m, a3 + 0x04u, r->a[0]);
    r->a[7] += 4u;
}

/* ROM 0x0307F4: lea $3c(a4), a0 ; fall into Gl_0307F8. */
static int s_0307F4(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4] + 0x3Cu;
    return Gl_0307F8(m, r);
}

static int run_066C78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d1w, d3w, flash;
    uint32_t d0, d1, d2;

    /* 0x066C78..0x066C96 */
    r->d[0] = 0u;
    r->d[1] = 0u;
    r->d[2] = rd32(m, a4 + 0x78u) - rd32(m, a4 + 0x08u);
    r->d[3] = rd32(m, a4 + 0x7Cu) - rd32(m, a4 + 0x0Cu);
    push_long(m, r, 0x00066C92u);
    if (Gl_00A6EA(m, r) < 0)
        return -1;

    d1w = (uint16_t)r->d[1];
    if (d1w <= 0x0100u) {
        wr32(m, a4 + 0x78u, rd32(m, a4 + 0x08u));
        wr32(m, a4 + 0x7Cu, rd32(m, a4 + 0x0Cu));
    } else {
        if (rd8(m, a4 + 0x64u) != 0u) {
            /* 0x066C9E (no capture reaches it yet, not counted) */
            return -1;
        }
        if (d1w >= 0x0500u) {
            r->d[1] = set_word(r->d[1], 0x0400u);
            push_long(m, r, 0x00066CD8u);
            sGl_04B638(m, r);
            d0 = rd32(m, a4 + 0x08u) + r->d[0];
            d1 = rd32(m, a4 + 0x0Cu) + r->d[1];
            r->d[0] = d0;
            r->d[1] = d1;
            wr32(m, a4 + 0x78u, d0);
            wr32(m, a4 + 0x7Cu, d1);
        } else {
            d1w >>= 2;
            if (d1w < 0x0080u) d1w = 0x0080u;
            r->d[1] = set_word(r->d[1], d1w);
            push_long(m, r, 0x00066CBEu);
            sGl_04B638(m, r);
            wr32(m, a4 + 0x78u, rd32(m, a4 + 0x78u) - r->d[0]);
            wr32(m, a4 + 0x7Cu, rd32(m, a4 + 0x7Cu) - r->d[1]);
        }
    }

    /* 0x066CF4..0x066D00 */
    d0 = rd32(m, a4 + 0x10u);
    if (d0 != 0u) d0 += 0x00000100u;
    r->d[0] = d0;
    wr32(m, a4 + 0x80u, d0);

    if (rd32(m, a4 + 0x10u) == 0u) {
        /* 0x066D0A (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x066D30 jsr $307f4.l */
    push_long(m, r, 0x00066D36u);
    if (s_0307F4(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {
        /* 0x066D3A (no capture reaches it yet, not counted) */
        return -1;
    }

    if (rd8(m, a4 + 0x42u) == 2u) {
        /* 0x066D74 (no capture reaches it yet, not counted) */
        return -1;
    }

    d2 = rd32(m, a4 + 0x10u);
    r->d[2] = d2;
    if (d2 == 0u) {
        d3w = 0x0018u;
    } else {
        push_long(m, r, 0x00066D68u);
        if (Gl_028C36(m, r) < 0)
            return -1;
        d3w = (uint16_t)(r->d[3] + 0x34u);
    }
    r->d[3] = set_word(r->d[3], d3w);
    wr16(m, a4 + 0x46u, d3w);
    r->a[0] = 0x000C1078u;
    r->d[5] = (uint32_t)((uint8_t)(rd8(m, a4 + 0x38u) + 8u) >> 4);
    if (rd8(m, a4 + 0x42u) > 1u) {
        /* 0x066DEC (no capture reaches it yet, not counted) */
        return -1;
    }

    flash = rd16(m, a4 + 0x3Au);
    if ((int16_t)flash >= 0) {
        flash = (uint16_t)(flash - 1u);
        wr16(m, a4 + 0x3Au, flash);
        if ((int16_t)flash >= 0) {
            d3w = (uint16_t)((d3w & 0x00C0u) + 2u);
            r->d[3] = set_word(r->d[3], d3w);
        }
    }

    /* 0x066E10..0x066E30 */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    if (r->d[2] == 0u) {
        /* 0x066E1C (no capture reaches it yet, not counted) */
        return -1;
    }
    push_long(m, r, 0x00066E2Au);
    if (Gl_029BD8(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);

    /* 0x066E34..0x066E54 */
    r->a[0] = 0x000C10D8u;
    r->d[0] = rd32(m, a4 + 0x78u);
    r->d[1] = rd32(m, a4 + 0x7Cu);
    r->d[2] = rd32(m, a4 + 0x80u);
    if (r->d[2] == 0u) {
        /* 0x066E46 (no capture reaches it yet, not counted) */
        return -1;
    }
    push_long(m, r, 0x00066E54u);
    if (Gl_029BD8(m, r) < 0)
        return -1;

    {
        uint16_t x = rd16(m, a4 + 0x24u);
        uint16_t y = rd16(m, a4 + 0x26u);
        r->d[0] = set_word(r->d[0], (uint16_t)(x + 0x0120u));
        r->d[1] = set_word(r->d[1], y);
        if ((uint16_t)r->d[0] > 0x0240u || (uint16_t)(y + 0x0110u) > 0x0220u) {
            /* 0x066E6E (no capture reaches it yet, not counted) */
            return -1;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)(y + 0x0110u));
    }

    if ((int16_t)rd16(m, a4 + 0x36u) < 0) {
        r->a[7] += 4u;
        return 0;
    }
    if (rd32(m, a4 + 0x10u) == 0u)
        return Gl_030738(m, r);
    r->d[2] = set_word(r->d[2], 5u);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u);
    return Gl_03058A(m, r);
}

static int run_06667C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    int16_t d0s;
    uint16_t timer;

    /* 0x06667C..0x066690 */
    wr32(m, a4 + 0x78u, rd32(m, a4 + 0x08u));
    wr32(m, a4 + 0x7Cu, rd32(m, a4 + 0x0Cu));
    wr32(m, a4 + 0x80u, rd32(m, a4 + 0x10u));
    r->d[0] = 2u;
    r->d[1] = 6u;
    r->a[3] = a4 + 0xB0u;
    push_long(m, r, 0x00066696u);
    s_047DEA(m, r);

    /* 0x066696..0x0666BC */
    d0s = (int16_t)((rd16(m, a4 + 0x02u) & 0x000Fu) << 3);
    d0s = (int16_t)(d0s + (int16_t)rd16(m, a5 - 0x5CF0u));
    d0s = (int16_t)(-d0s + 0x0090);
    wr32(m, a4 + 0x74u, (uint32_t)((int32_t)d0s << 7));
    wr8(m, a4 + 0x64u, 0u);
    r->d[0] = (uint32_t)rd8(m, a4 + 0x41u);
    wr16(m, a4 + 0x66u, (uint16_t)r->d[0]);

    if (rd8(m, a4 + 0x42u) >= 2u) {
        /* 0x0666C6 / 0x0666D0 (no capture reaches it yet, not counted) */
        return -1;
    }

    wr32(m, a4 + 0x04u, 0x000666DAu);
    timer = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);
    wr16(m, a4 + 0x60u, timer);
    if ((int16_t)timer < 0)
        return -1;
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + rd32(m, a4 + 0x18u));
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0x1Cu));
    return run_066C78(m, r);
}

int Gl_0665A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t dir;

    /* 0x0665A4..0x0665AE */
    wr32(m, a4 + 0xA0u, rd32(m, a4 + 0x08u));
    wr32(m, a4 + 0xA4u, rd32(m, a4 + 0x0Cu) + rd32(m, a5 - 0x2964u));
    wr32(m, a4 + 0xA8u, rd32(m, a4 + 0x10u));

    /* 0x0665B4 */
    wr16(m, a4 + 0x60u, 0x001Eu);

    /* 0x0665BA..0x0665CE */
    dir = rd16(m, a5 - 0x7F0Au) & 0xFF00u;
    wr16(m, a4 + 0x38u, dir);
    wr16(m, a4 + 0x98u, dir);
    wr16(m, a4 + 0x9Au, dir);
    wr16(m, a4 + 0x68u, dir);

    /* 0x0665D2..0x0665DA */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(dir >> 8);
    r->d[1] = set_word(r->d[1], 0x0080u);
    push_long(m, r, 0x000665E0u);
    if (Gl_04B65C(m, r) < 0)
        return -1;

    /* 0x0665E0..0x0665FC */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) - r->d[0]);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) - r->d[1]);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 5);
    wr32(m, a4 + 0x18u, r->d[0]);
    r->d[1] += rd32(m, a5 - 0x294Cu);
    wr32(m, a4 + 0x1Cu, r->d[1]);
    wr32(m, a4 + 0x20u, 0u);
    return run_06667C(m, r);
}
