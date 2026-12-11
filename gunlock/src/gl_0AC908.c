/* ROM 0x0AC908: trigger scene sound, initialize counters, and drive fade/draw phases. */
#include "gl_auto.h"

/* ROM 0x0B55EA: expand the sprite command list at A5+0x7122 into the DPRAM ring. */
static void s0B55EA(const f3mem_t *m, f3regs_t *r, uint16_t header, const uint8_t *payload, uint32_t ret)
{
    uint32_t packet = r->a[5] + 0x7122u;
    unsigned len = header >> 8;
    uint16_t ring = (uint16_t)r->d[1];

    wr16(m, packet, header);
    for (unsigned i = 2u; i < len; ++i)
        wr8(m, packet + i, payload[i - 2u]);
    push_long(m, r, ret);
    for (unsigned i = 0u; i < len; ++i) {
        wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)ring, rd8(m, packet + i));
        ring = (ring + 1u) & 0x03FFu;
    }
    r->d[1] = set_word(r->d[1], ring);
    r->a[7] += 4u;
}

/* ROM 0x0B574E: start a sound on the descriptor's channel. */
static void s0B574E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t ch = rd8(m, a0);
    uint8_t slot = rd8(m, a0 + 2u);
    uint16_t idx = (uint16_t)((ch - 1u) * 8u);
    idx = (idx & 0xFF00u) | (uint8_t)(idx + slot);
    uint32_t cache = r->a[5] + 0x7075u + (uint32_t)(int32_t)(int16_t)idx;
    push_long(m, r, cache);
    uint8_t old = rd8(m, cache);
    if (old != 0u) {
        const uint8_t stop[3] = {ch, slot, old};
        s0B55EA(m, r, 0x058Fu, stop, 0x000B577Eu);
    }
    const uint8_t start[4] = {ch, slot, rd8(m, a0 + 3u), rd8(m, a0 + 4u)};
    s0B55EA(m, r, 0x068Du, start, 0x000B5798u);
    uint8_t level = rd8(m, a0 + 5u);
    const uint8_t vol[4] = {ch, slot, level, rd8(m, a0 + 1u)};
    s0B55EA(m, r, 0x068Eu, vol, 0x000B57B2u);
    wr8(m, rd32(m, r->a[7]), level);
    r->a[7] += 8u;
}

/* ROM 0x0B563E: dispatch sound command index (word at SP+4). */
static int sub_0B563E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t sound;

    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {        /* 0x0B563E..0x0B5642 */
        r->a[7] += 4u;
        return 0;
    }
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->a[i]);
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->d[i]);

    sound = (int16_t)rd16(m, r->a[7] + 0x1Cu);
    if (rd8(m, a5 + 0x70A0u) == 0u && sound >= 0 &&
        sound <= (int16_t)rd16(m, 0x000B5EB4u)) {
        uint32_t cmd = rd32(m, rd32(m, a5 + 0x709Cu) + 4u * (uint16_t)sound);
        uint16_t vec = rd16(m, 0x000B568Eu + 2u * rd8(m, cmd));
        r->a[1] = 0x00C00000u;
        r->d[1] = set_word(r->d[1], rd16(m, 0x00C00480u) >> 1);
        r->a[0] = cmd + 1u;
        push_long(m, r, 0x000B5682u);
        if (vec == 0x000Au) {
            if (Gl_0B5698(m, r) < 0)
                return -1;
        } else if (vec == 0x00C0u) {
            s0B574E(m, r);
        } else if (vec == 0x0142u) {
            r->a[7] += 4u;
        } else {
            return -1;
        }
        wr16(m, 0x00C00480u, (uint16_t)(r->d[1] * 2u));
    }

    for (unsigned i = 0u; i < 3u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    for (unsigned i = 0u; i < 3u; ++i)
        r->a[i] = rd32(m, r->a[7] + 12u + 4u * i);
    r->a[7] += 28u;
    return 0;
}

static int call_2ea7c(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t ret)
{
    r->a[0] = a0;
    push_long(m, r, ret);
    return Gl_02EA7C(m, r);
}

static int call_2ed76(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t d5, uint32_t ret)
{
    r->a[0] = a0;
    r->d[5] = d5;
    push_long(m, r, ret);
    return Gl_02ED76(m, r);
}

static int call_2ec78(const f3mem_t *m, f3regs_t *r, uint16_t d0, uint16_t d2, uint32_t d5, uint32_t ret)
{
    r->d[0] = set_word(r->d[0], d0);
    r->d[2] = set_word(r->d[2], d2);
    r->d[5] = d5;
    push_long(m, r, ret);
    return Gl_02EC78(m, r);
}

/* ROM 0x0AC9FE: queue the multi-part scene sprite records and animate countdown timers. */
static int sub_0AC9FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t v60;

    r->d[0] = 0u;                                      /* 0x0AC9FE */
    r->d[1] = 0u;                                      /* 0x0ACA00 */
    r->d[2] = set_word(r->d[2], 0x0114u);              /* 0x0ACA02 */
    r->d[3] = set_word(r->d[3], 0x01C0u);              /* 0x0ACA06 */

    if (call_2ea7c(m, r, 0x000C6580u, 0x000ACA16u) < 0)
        return -1;
    if (call_2ea7c(m, r, 0x000C65C2u, 0x000ACA22u) < 0)
        return -1;
    if (call_2ed76(m, r, 0x000C6574u, 0u, 0x000ACA30u) < 0)
        return -1;
    if (call_2ed76(m, r, 0x000C6586u, 0u, 0x000ACA3Eu) < 0)
        return -1;
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + 2u));
    if (call_2ea7c(m, r, 0x000C6568u, 0x000ACA4Cu) < 0)
        return -1;

    v60 = rd16(m, a4 + 0x60u);
    r->d[0] = set_word(r->d[0], v60);
    if (v60 != 0u) {
        if ((rd8(m, rd32(m, a4 + 0x14u) + 0x6Bu) & 1u) != 0u) {
            wr16(m, a4 + 0x60u, (uint16_t)(v60 - 1u));
            wr16(m, a4 + 0x62u, (uint16_t)(rd16(m, a4 + 0x62u) + 1u));
        }
    } else {
        /* 0x0ACA6C (no capture reaches it yet, not counted) */
        return -1;
    }

    r->a[0] = 0x000C65B0u;
    r->d[1] = 0x10u;
    if (call_2ec78(m, r, rd16(m, a4 + 0x60u), 0x0111u, 1u, 0x000ACB0Au) < 0)
        return -1;
    if (call_2ec78(m, r, rd16(m, a4 + 0x62u), 0x0110u, 0u, 0x000ACB1Au) < 0)
        return -1;

    r->d[0] = 0u;
    r->d[1] = 0x10u;
    r->d[2] = set_word(r->d[2], 0x0114u);
    r->d[3] = set_word(r->d[3], 0x01C8u);
    if (call_2ed76(m, r, 0x000C6826u, 3u, 0x000ACB34u) < 0)
        return -1;

    r->a[7] += 4u;
    return 0;
}

static int call_2cca(const f3mem_t *m, f3regs_t *r, uint16_t d0, uint32_t d1, uint32_t d2, uint32_t a0, uint32_t ret)
{
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    push_long(m, r, ret);
    return Gl_002CCA(m, r);
}

static int call_2c50(const f3mem_t *m, f3regs_t *r, uint16_t d0, uint32_t d1, uint32_t a0, uint32_t ret)
{
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    r->a[0] = a0;
    push_long(m, r, ret);
    return Gl_002C50(m, r);
}

int Gl_0AC908(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t v68;

    push_word(m, r, 0x0040u);                          /* 0x0AC908 */
    push_long(m, r, 0x000AC912u);                      /* 0x0AC90C */
    if (sub_0B563E(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                     /* 0x0AC912 */

    wr32(m, a4 + 4u, 0x000AC940u);                     /* 0x0AC914 */
    wr16(m, a4 + 0x60u, 0x0040u);                      /* 0x0AC91C */
    wr16(m, a4 + 0x62u, 0xFFC0u);                      /* 0x0AC922 */
    wr16(m, a4 + 0x64u, 0x000Fu);                      /* 0x0AC928 */
    wr16(m, a4 + 0x66u, 0x0009u);                      /* 0x0AC92E */
    wr16(m, a4 + 0x68u, 0x000Cu);                      /* 0x0AC934 */
    wr16(m, a4 + 0x6Au, 0x0004u);                      /* 0x0AC93A */

    v68 = rd32(m, rd32(m, a4 + 0x14u) + 0x68u);        /* 0x0AC940 */
    if (v68 <= 0x180u) {                               /* 0x0AC94C */
        push_long(m, r, 0x000AC952u);                  /* 0x0AC94E */
        if (sub_0AC9FE(m, r) < 0)
            return -1;
        if (call_2cca(m, r, 0x7004u, 0x1Eu, 2u, 0x000B137Eu, 0x000AC966u) < 0) /* 0x0AC952..0x0AC960 */
            return -1;
        if (call_2cca(m, r, 0x7204u, 0x1Eu, 2u, 0x000B175Cu, 0x000AC97Au) < 0) /* 0x0AC966..0x0AC974 */
            return -1;
        r->a[7] += 4u;                                 /* 0x0AC97A */
        return 0;
    }

    wr32(m, a4 + 4u, 0x000AC984u);                     /* 0x0AC97C */
    if (v68 > 0x201u) {                                /* 0x0AC984..0x0AC990 */
        push_word(m, r, 0x001Bu);                      /* 0x0AC9EE */
        push_long(m, r, 0x000AC9F8u);                  /* 0x0AC9F2 */
        if (Gl_0B57D2(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                 /* 0x0AC9F8 */
        wr16(m, a4, 0u);                               /* 0x0AC9FA */
        r->a[7] += 4u;                                 /* 0x0AC9FC */
        return 0;
    }

    push_long(m, r, 0x000AC996u);                      /* 0x0AC992 */
    if (sub_0AC9FE(m, r) < 0)
        return -1;
    if ((rd8(m, rd32(m, a4 + 0x14u) + 0x6Bu) & 1u) != 0u) { /* 0x0AC996..0x0AC9A0 */
        if (call_2c50(m, r, 0x7004u, 0x1Eu, 0x000B13FAu, 0x000AC9B4u) < 0) /* 0x0AC9A2..0x0AC9AE */
            return -1;
        if (call_2c50(m, r, 0x7204u, 0x1Eu, 0x000B179Au, 0x000AC9C6u) < 0) /* 0x0AC9B4..0x0AC9C0 */
            return -1;
    } else {
        if (call_2c50(m, r, 0x7004u, 0x1Eu, 0x000B137Eu, 0x000AC9DAu) < 0) /* 0x0AC9C8..0x0AC9D4 */
            return -1;
        if (call_2c50(m, r, 0x7204u, 0x1Eu, 0x000B175Cu, 0x000AC9ECu) < 0) /* 0x0AC9DA..0x0AC9E6 */
            return -1;
    }
    r->a[7] += 4u;                                     /* 0x0AC9EC */
    return 0;
}
