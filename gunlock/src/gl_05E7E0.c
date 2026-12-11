/* ROM 0x05E7E0: track target coordinates from 0x05E3F0 with +/-0x60 acceleration and run the 0x05E9B0 boss update. */
#include "gl_auto.h"
#include <stdbool.h>

static int call_at(const f3mem_t *m, f3regs_t *r, uint32_t pc,
                   int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, pc);
    return fn(m, r);
}

/* ROM 0x048FA0: look up a radius-scaled vector and rotate it into the desired octant. */
static int angle_vector(const f3mem_t *m, f3regs_t *r)
{
    unsigned angle = (uint8_t)(r->d[0] + 4u) & 0xF8u;
    unsigned octant = angle >> 5;
    unsigned within = angle & 31u;
    if ((octant & 1u) != 0u)
        within = 32u - within;
    r->d[2] = set_word(r->d[2], octant);
    uint32_t addr = 0x049078u + (uint32_t)(int16_t)(40u * (uint16_t)r->d[1] + within);
    uint32_t x = rd32(m, addr), y = rd32(m, addr + 4u);
    bool flip_axes = ((0x66u >> octant) & 1u) != 0u;
    r->d[0] = flip_axes ? y : x;
    r->d[1] = flip_axes ? x : y;
    if (((0x3Cu >> octant) & 1u) != 0u)
        r->d[0] = 0u - r->d[0];
    if (((0xF0u >> octant) & 1u) != 0u)
        r->d[1] = 0u - r->d[1];
    r->a[0] = addr + 4u;
    r->a[7] += 4u;
    return 0;
}

static uint32_t flash_palette(const f3mem_t *m, f3regs_t *r, uint32_t obj)
{
    return (int16_t)rd16(m, obj + 0x3Au) < 0 ? set_word(r->d[3], rd16(m, obj + 0x46u)) : 2u;
}

static bool has_collision(const f3mem_t *m, uint32_t obj)
{
    return rd8(m, obj + 0x132u) == 0u && rd8(m, obj + 0x87u) != 0u;
}

static int draw_side(const f3mem_t *m, f3regs_t *r, bool left)
{
    uint32_t obj = r->a[4];
    uint32_t health = obj + (left ? 0x6Au : 0x68u);
    uint32_t flash = obj + (left ? 0x7Cu : 0x7Au);
    uint32_t mask = obj + (left ? 0x70u : 0x6Cu);
    uint32_t angle = obj + (left ? 0x80u : 0x7Eu);
    uint32_t hit_flag = obj + (left ? 0x76u : 0x74u);
    uint32_t xoff = left ? 0xFFFFE800u : 0x1800u;

    if ((int16_t)rd16(m, health) < 0)
        return 0;
    if (has_collision(m, obj)) {
        r->a[0] = mask;
        if (call_at(m, r, left ? 0x05EA2Cu : 0x05EBFAu, Gl_0307F8) != 0)
            return -1;
        uint16_t damage = (uint16_t)r->d[1] & 0x3FFFu;
        r->d[0] = set_word(r->d[0], damage);
        if (damage != 0u) {
            if (rd32(m, obj + 0x10u) == 0u) {
                uint16_t remaining = (uint16_t)(rd16(m, health) - damage);
                wr16(m, health, remaining);
                if ((int16_t)remaining < 0)
                    return -1;
            }
            if ((int16_t)rd16(m, flash) < 0)
                wr16(m, flash, 1u);
        }
    }

    r->d[3] = set_word(r->d[3], rd16(m, obj + 0x46u));
    uint16_t timer = rd16(m, flash);
    r->d[0] = set_word(r->d[0], timer);
    if ((int16_t)timer >= 0) {
        --timer;
        r->d[0] = set_word(r->d[0], timer);
        wr16(m, flash, timer);
        if ((int16_t)timer >= 0)
            r->d[3] = 2u;
    }
    r->d[0] = ((rd32(m, obj + 8u) + xoff) & 0xFFFFFF00u) | rd8(m, obj + 0xBu);
    r->d[1] = ((rd32(m, obj + 0xCu) + 0x700u) & 0xFFFFFF00u) | rd8(m, obj + 0xFu);
    r->d[5] = (uint8_t)(rd8(m, angle) + 4u) >> 3;
    r->a[0] = 0x0C2D34u;
    r->d[2] = rd32(m, obj + 0x10u);
    if (r->d[2] == 0u) {
        if (call_at(m, r, left ? 0x05EAD8u : 0x05ECA2u, Gl_02DB44) != 0)
            return -1;
    } else {
        r->d[2] -= 0x200u;
        if (call_at(m, r, left ? 0x05EAE6u : 0x05ECB0u, Gl_029BD8) != 0)
            return -1;
    }
    if (!has_collision(m, obj))
        return 0;
    r->d[2] = ((uint32_t)rd16(m, health) << 16) | 4u;
    r->d[3] = 4u;
    r->d[5] = rd32(m, obj + 8u) + xoff;
    r->d[6] = rd32(m, obj + 0xCu) + 0x700u;
    r->d[7] = rd32(m, obj + 0x10u);
    r->a[0] = mask;
    if (call_at(m, r, left ? 0x05EB24u : 0x05ECEEu, Gl_030446) != 0)
        return -1;
    if (rd8(m, hit_flag) == 0u)
        return 0;

    r->d[7] = (uint8_t)(rd8(m, angle) + 4u) & 0xF8u;
    for (unsigned i = 0; i < 2u; ++i) {
        const uint32_t returns[2][2][3] = {
            {{0x05ED0Eu, 0x05ED20u, 0x05ED50u}, {0x05ED5Cu, 0x05ED6Eu, 0x05ED9Eu}},
            {{0x05EB44u, 0x05EB56u, 0x05EB86u}, {0x05EB92u, 0x05EBA4u, 0x05EBD4u}},
        };
        const uint32_t *ret = returns[left][i];
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[7];
        r->d[1] = set_word(r->d[1], 0x10u);
        call_at(m, r, ret[0], angle_vector);
        r->d[3] = r->d[0];
        r->d[4] = r->d[1];
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[7] + (i == 0u ? -0x40u : 0x40u));
        r->d[1] = 4u;
        call_at(m, r, ret[1], angle_vector);
        r->d[0] += r->d[3] + rd32(m, obj + 8u) + xoff;
        r->d[1] += r->d[4] + rd32(m, obj + 0xCu) + 0x700u;
        r->d[4] = (rd16(m, r->a[5] - 0x5CF0u) >> 3) & 1u;
        r->a[0] = obj + 8u;
        r->d[5] = set_word(r->d[5], (uint16_t)r->d[7]);
        if (call_at(m, r, ret[2], Gl_03C8CC) != 0)
            return -1;
    }
    wr8(m, hit_flag, 0u);
    return 0;
}

static int draw_segments(const f3mem_t *m, f3regs_t *r, uint32_t obj)
{
    if (rd8(m, obj + 0x270u) != 0u)
        return 0;
    if (rd8(m, obj + 0x98u) == 0u && (int8_t)rd8(m, obj + 0x157u) < 0)
        return 0;
    if (rd8(m, obj + 0x98u) == 0u && rd8(m, obj + 0x133u) != 0u) {
        uint32_t yoff = rd32(m, obj + 0x90u) - 0x30u;
        wr32(m, obj + 0x90u, yoff);
        r->d[0] = rd32(m, obj + 0xCu) - 0x1040u - yoff;
        wr32(m, obj + 0x94u, rd32(m, obj + 0x94u) - 0x18u);
        if ((int32_t)yoff <= 0) {
            wr8(m, obj + 0x98u, 0xFFu);
            wr8(m, obj + 0x99u, 0xFFu);
        }
    }
    if (rd8(m, obj + 0x98u) != 0u) {
        r->d[3] = set_word(r->d[3], rd16(m, obj + 0x46u));
        r->d[0] = rd32(m, obj + 8u);
        r->d[1] = rd32(m, obj + 0xCu) - 0x1040u;
        uint32_t z = rd32(m, obj + 0x10u);
        r->d[2] = set_word(z, (uint16_t)(z + 0x100u));
        wr32(m, obj + 0xA0u, r->d[1]);
        wr32(m, obj + 0xA4u, r->d[2]);
        return call_at(m, r, 0x05F216u, Gl_05F388);
    }

    if (rd8(m, obj + 0x156u) != 0u)
        return -1;
    r->d[3] = flash_palette(m, r, obj);
    wr32(m, obj + 0xA8u, r->d[3]);
    r->d[6] = 0u;
    for (r->d[7] = 7u; (uint16_t)r->d[7] != 0xFFFFu; r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u))) {
        ++r->d[6];
        r->d[2] = (uint16_t)((int32_t)rd32(m, obj + 0x94u) >> 3) * r->d[6] + rd32(m, obj + 0x10u) + 0x100u;
        wr32(m, obj + 0xA4u, r->d[2]);
        r->d[1] = rd32(m, obj + 0xCu) - 0x1040u - (uint16_t)((int32_t)rd32(m, obj + 0x90u) >> 3) * r->d[6];
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, obj + 0xFu);
        wr32(m, obj + 0xA0u, r->d[1]);
        r->d[3] = rd32(m, obj + 0xA8u);
        r->d[0] = rd32(m, obj + 8u) & 0xFFFFFF00u;
        if ((uint16_t)r->d[7] == 0u) {
            if (call_at(m, r, 0x05F0E0u, Gl_05F388) != 0)
                return -1;
            continue;
        }
        if ((int32_t)(r->d[2] - 0x8000u) >= 0)
            r->d[3] = set_word(r->d[3], 0x70u);
        r->a[0] = 0x0C30A0u;
        push_long(m, r, r->d[7]);
        push_long(m, r, r->d[6]);
        if (call_at(m, r, 0x05F100u, Gl_029AB2) != 0)
            return -1;
        r->d[6] = rd32(m, r->a[7]);
        r->d[7] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->d[0] = rd32(m, obj + 8u);
        r->d[1] = rd32(m, obj + 0xA0u);
        r->d[2] = rd32(m, obj + 0xA4u);
        r->d[3] = rd32(m, obj + 0xA8u);
        r->a[0] = 0x0C30A0u;
        r->d[5] = 0u;
        push_long(m, r, r->d[7]);
        push_long(m, r, r->d[6]);
        if (call_at(m, r, 0x05F126u, Gl_02BB74) != 0)
            return -1;
        r->d[6] = rd32(m, r->a[7]);
        r->d[7] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
    }
    return 0;
}

static int draw_column(const f3mem_t *m, f3regs_t *r, uint32_t obj, bool left)
{
    uint32_t xoff = left ? 0xFFFFC300u : 0x3D00u;
    r->d[6] = 0u;
    for (r->d[7] = 5u; (uint16_t)r->d[7] != 0xFFFFu; r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u))) {
        r->d[5] = set_word(r->d[5], (uint16_t)r->d[6]);
        ++r->d[6];
        r->d[0] = rd32(m, obj + 8u) + xoff;
        r->d[1] = rd32(m, obj + 0xCu) - 0x2A00u;
        r->d[3] = (0x2800u / 6u) * r->d[6];
        r->d[2] = rd32(m, obj + 0x10u) - r->d[3];
        wr32(m, obj + 0xA0u, r->d[2]);
        r->d[3] = flash_palette(m, r, obj);
        wr16(m, obj + 0xA4u, (uint16_t)r->d[3]);
        wr16(m, obj + 0xA6u, (uint16_t)r->d[5]);
        if (rd16(m, obj + 0x46u) == 0x70u && (int32_t)(r->d[2] - 0x8000u) < 0)
            r->d[3] = set_word(r->d[3], 0x30u);
        r->a[0] = 0x0C2C3Eu;
        push_long(m, r, r->d[7]);
        push_long(m, r, r->d[6]);
        if (call_at(m, r, left ? 0x05F286u : 0x05F33Cu, Gl_029BD8) != 0)
            return -1;
        r->d[6] = rd32(m, r->a[7]);
        r->d[7] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        if ((uint16_t)r->d[6] == 1u) {
            r->d[0] = rd32(m, obj + 8u) + xoff;
            r->d[1] = rd32(m, obj + 0xCu) - 0x2A00u;
            r->d[2] = rd32(m, obj + 0xA0u);
            if ((int32_t)r->d[2] < 0)
                r->d[2] = 0u;
            r->d[3] = set_word(r->d[3], rd16(m, obj + 0xA4u));
            r->d[5] = set_word(r->d[5], rd16(m, obj + 0xA6u));
            r->a[0] = 0x0C2C3Eu;
            push_long(m, r, r->d[7]);
            push_long(m, r, r->d[6]);
            if (call_at(m, r, left ? 0x05F2C4u : 0x05F37Au, Gl_02BC88) != 0)
                return -1;
            r->d[6] = rd32(m, r->a[7]);
            r->d[7] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
        }
    }
    return 0;
}

/* ROM 0x061174 (with A3 preserved in 0x0614E6): per-frame update of the 8 part slots at A4+0x160. */
static int sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a1;
    int d7;
    uint8_t b;
    int found = 0;

    r->a[7] = sp - 4u;
    wr32(m, r->a[7], r->d[7]);
    b = (uint8_t)~rd8(m, r->a[5] + 0x6209u);
    wr8(m, r->a[5] + 0x6209u, b);
    if ((b & 0x80u) != 0u) {
        a1 = 0x00418A08u;
        for (d7 = 0x2F; d7 >= 0; d7--) {
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u) { found = 1; break; }
        }
    } else {
        a1 = 0x00414208u;
        for (d7 = 0x2F; d7 >= 0; d7--) {
            if (rd16(m, a1) == 0u) { found = 1; break; }
            a1 += 0x180u;
        }
    }
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    if (!found) { r->a[1] = 0u; return 0; }
    wr16(m, a1, (uint16_t)r->d[3]);
    wr32(m, a1 + 0x04u, rd32(m, 0x0003904Cu + (r->d[3] & 0xFFFFu) * 4u));
    wr32(m, a1 + 0x08u, r->d[0]); wr32(m, a1 + 0x0Cu, r->d[1]); wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]); wr32(m, a1 + 0x3Cu, 0u);
    wr16(m, a1 + 0x34u, 0u); wr16(m, a1 + 0x3Au, 0u);
    wr16(m, a1 + 0x24u, 0x07FFu); wr16(m, a1 + 0x26u, 0x07FFu);
    r->a[1] = a1;
    return 0;
}

static int sGl_03BBAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    r->d[4] = set_word(rd32(m, r->a[4] + 0x46u), (uint16_t)r->d[0]);
    r->d[3] = 0x0Bu;
    push_long(m, r, 0x03BBB8u);
    if (sGl_03A3B8(m, r) < 0) return -1;
    if (r->a[1] != 0u) {
        wr32(m, r->a[1] + 0x64u, r->a[0]);
        r->a[0] = r->a[4] + 0x08u;
        wr32(m, r->a[1] + 0x60u, r->a[0]);
    }
    r->a[7] = sp + 4u;
    return 0;
}

static int sGl_0619B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], sp = r->a[7];
    uint32_t off = (uint32_t)((rd16(m, a2) << 3) & 0x0038u);
    r->d[0] = set_word(r->d[0], (uint16_t)off);
    r->a[0] = rd32(m, 0x0619E2u + off);
    r->d[0] = rd32(m, 0x0619E6u + off);
    r->a[7] = sp - 24u;
    wr32(m, r->a[7] + 0u, r->d[3]); wr32(m, r->a[7] + 4u, r->d[4]); wr32(m, r->a[7] + 8u, r->d[5]);
    wr32(m, r->a[7] + 12u, r->d[6]); wr32(m, r->a[7] + 16u, r->d[7]); wr32(m, r->a[7] + 20u, r->a[1]);
    push_long(m, r, 0x0619CAu);
    if (sGl_03BBAA(m, r) < 0) return -1;
    r->d[3] = rd32(m, r->a[7] + 0u); r->d[4] = rd32(m, r->a[7] + 4u); r->d[5] = rd32(m, r->a[7] + 8u);
    r->d[6] = rd32(m, r->a[7] + 12u); r->d[7] = rd32(m, r->a[7] + 16u); r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;
    return 0;
}

static void sGl_0614E6_set(const f3mem_t *m, f3regs_t *r, uint32_t a2, uint32_t base)
{
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] << 3));
    r->a[3] = base + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2] * 2u;
    wr32(m, a2 + 0x04u, r->a[3]);
}

static int sGl_0614E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int d3;
    r->d[2] = 0u; r->d[4] = 0u;
    r->d[5] = set_word(r->d[5], rd16(m, a2 + 0x08u));
    for (d3 = 3; d3 >= 0; d3--) {
        uint32_t a0 = a2 + 0x14u;
        r->d[0] = set_word(r->d[0], rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[5] * 2u));
        if ((r->d[0] & 0x8000u) != 0u) {
            uint8_t b = (uint8_t)r->d[4] | (uint8_t)(1u << ((uint16_t)r->d[2] & 7u));
            r->d[4] = (r->d[4] & 0xFFFFFF00u) | b;
        }
        r->d[5] = set_word(r->d[5], (uint16_t)(((uint16_t)r->d[5] + 1u) & 3u));
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 1u));
    }
    r->d[3] = set_word(r->d[3], 0xFFFFu);
    r->d[5] = set_word(r->d[5], rd16(m, a2 + 0x08u));
    r->d[2] = (uint16_t)r->d[5] != 0u ? set_word(r->d[2], (uint16_t)(4u - (uint16_t)r->d[5])) : 0u;
    switch ((uint16_t)r->d[4]) {
    case 1:   sGl_0614E6_set(m, r, a2, 0x00061630u); return 0;
    case 5:   sGl_0614E6_set(m, r, a2, 0x000616A0u); return 0;
    case 3:   sGl_0614E6_set(m, r, a2, 0x00061710u); return 0;
    case 7:   sGl_0614E6_set(m, r, a2, 0x00061780u); return 0;
    case 0xF: sGl_0614E6_set(m, r, a2, 0x000617F0u); return 0;
    case 9:   sGl_0614E6_set(m, r, a2, 0x00061860u); return 0;
    case 0xB: sGl_0614E6_set(m, r, a2, 0x000618D0u); return 0;
    case 0xD: sGl_0614E6_set(m, r, a2, 0x00061940u); return 0;
    default:
        wr16(m, a2 + 0x14u, 0xFFFFu); wr16(m, a2 + 0x16u, 0xFFFFu);
        wr16(m, a2 + 0x18u, 0xFFFFu); wr16(m, a2 + 0x1Au, 0xFFFFu);
        sGl_0614E6_set(m, r, a2, 0x000617F0u);
        return 0;
    }
}

static int sGl_0613E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], sp = r->a[7];
    uint16_t idx;
    if (rd16(m, r->a[5] - 0x5CE4u) != 0u) { r->a[7] = sp + 4u; return 0; }
    if ((rd8(m, a2 + 0x0Fu) & 0x80u) != 0u) { wr16(m, a2 + 0x0Eu, 0u); r->a[7] = sp + 4u; return 0; }
    if ((int16_t)rd16(m, a2 + 0x1Cu) <= 0x63 && ((uint16_t)(rd16(m, a2 + 0x1Cu) - 0x40u) & 0x8000u) == 0u) {
        r->a[7] = sp + 4u; return 0;
    }
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x0Eu) & 3u);
    idx = rd16(m, 0x061418u + (uint16_t)r->d[0] * 2u);
    r->d[0] = set_word(r->d[0], idx);
    if (idx == 0x00CCu) { r->a[7] = sp + 4u; return 0; }
    if (idx == 0x0046u) {
        wr16(m, a2 + 0x0Eu, 0u);
        int32_t diff = (int32_t)(rd32(m, r->a[4] + 0xA0u) - rd32(m, r->a[5] - 0x2968u)) >> 8;
        uint16_t dw = (uint16_t)diff;
        if ((dw & 0x8000u) != 0u) dw = (uint16_t)(0u - dw);
        r->d[0] = set_word(r->d[0], dw);
        if ((int16_t)dw <= 0x6C) { r->a[7] = sp + 4u; return 0; }
    }
    return -1;
}

static int sGl_0612CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a2 = r->a[2], sp = r->a[7];
    wr32(m, a4 + 0xA8u, r->d[3]);
    r->d[2] = set_word(r->d[2], (uint16_t)((rd16(m, a2 + 0x08u) << 3) + rd16(m, a2 + 0x0Cu)));
    uint32_t a0 = rd32(m, a2 + 0x04u);
    r->d[5] = set_word(r->d[5], rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2] * 2u));
    wr16(m, a4 + 0xACu, (uint16_t)r->d[5]);
    r->d[6] = set_word(r->d[6], rd16(m, a2));
    r->d[0] = ((uint32_t)(int32_t)(int16_t)rd16(m, 0x061376u + (r->d[6] & 0xFFFFu) * 2u)) << 8;
    r->d[1] = ((uint32_t)(int32_t)(int16_t)rd16(m, 0x061386u + (r->d[6] & 0xFFFFu) * 2u)) << 8;
    r->d[0] += rd32(m, a4 + 0x08u);
    r->d[1] += rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xCCu);
    wr32(m, a4 + 0xA0u, r->d[0]); wr32(m, a4 + 0xA4u, r->d[1]);
    r->a[0] = 0x000C2C6Eu;
    if (rd8(m, a4 + 0x86u) != 0u && rd32(m, a4 + 0x10u) == 0u) {
        r->a[7] = sp - 12u;
        wr32(m, r->a[7] + 0u, r->d[7]); wr32(m, r->a[7] + 4u, r->a[1]); wr32(m, r->a[7] + 8u, r->a[2]);
        push_long(m, r, 0x06132Au);
        if (Gl_02DD84(m, r) < 0) return -1;
        r->d[7] = rd32(m, r->a[7] + 0u); r->a[1] = rd32(m, r->a[7] + 4u); r->a[2] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
        push_long(m, r, 0x061332u);
        if (sGl_0613E0(m, r) < 0) return -1;
    } else {
        r->d[2] = rd32(m, a4 + 0x10u) + 0x100u;
        r->a[7] = sp - 12u;
        wr32(m, r->a[7] + 0u, r->d[7]); wr32(m, r->a[7] + 4u, r->a[1]); wr32(m, r->a[7] + 8u, r->a[2]);
        push_long(m, r, 0x061348u);
        if (Gl_029B76(m, r) < 0) return -1;
        r->d[7] = rd32(m, r->a[7] + 0u); r->a[1] = rd32(m, r->a[7] + 4u); r->a[2] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
    }
    r->d[0] = rd32(m, a4 + 0xA0u); r->d[1] = rd32(m, a4 + 0xA4u);
    r->d[2] = rd32(m, a4 + 0x10u); r->d[3] = rd32(m, a4 + 0xA8u);
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0xACu));
    r->a[0] = 0x000C2C6Eu;
    r->a[7] = sp - 12u;
    wr32(m, r->a[7] + 0u, r->d[7]); wr32(m, r->a[7] + 4u, r->a[1]); wr32(m, r->a[7] + 8u, r->a[2]);
    push_long(m, r, 0x061370u);
    if (Gl_02BC2C(m, r) < 0) return -1;
    r->d[7] = rd32(m, r->a[7] + 0u); r->a[1] = rd32(m, r->a[7] + 4u); r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;
    return 0;
}

static int sGl_061174(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], sp = r->a[7];
    int d7;
    r->a[2] = a4 + 0x160u;
    r->d[7] = 7u; r->d[6] = 0u;
    for (d7 = 7; d7 >= 0; d7--) {
        if (rd8(m, r->a[2] + 0x0Au) == 0u) {
            if (rd8(m, a4 + 0x86u) != 0u) {
                int16_t c = (int16_t)rd16(m, r->a[2] + 0x1Cu);
                if (c <= 0x63) {
                    if (c == 0x63) {
                        wr16(m, r->a[2] + 0x08u, (uint16_t)((rd16(m, r->a[2] + 0x08u) + 1u) & 3u));
                        wr16(m, r->a[2] + 0x0Cu, 0u);
                        wr16(m, r->a[2] + 0x02u, 0u);
                    }
                    r->d[0] = set_word(r->d[0], (uint16_t)(c - 0x40u));
                    if ((r->d[0] & 0x8000u) == 0u) {
                        uint16_t rem = (uint16_t)(0x23u - (uint16_t)r->d[0]);
                        r->d[1] = set_word(r->d[1], rem);
                        if ((int16_t)rem >= 5) {
                            uint32_t num = r->d[1];
                            r->d[1] = ((uint32_t)(uint16_t)(num % 5u) << 16) | (uint16_t)(num / 5u);
                        } else {
                            r->d[1] = 0u;
                        }
                        wr16(m, r->a[2] + 0x0Cu, (uint16_t)r->d[1]);
                        goto tail;
                    }
                }
                r->a[1] = r->a[2] + 0x14u;
                r->d[2] = set_word(r->d[2], (uint16_t)((rd16(m, r->a[2] + 0x08u) & 3u) * 2u));
                r->a[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2];
                if ((rd16(m, r->a[1]) & 0x8000u) == 0u &&
                    (c > 0x63 || ((uint16_t)(c - 0x40u) & 0x8000u) != 0u) &&
                    rd32(m, a4 + 0x10u) == 0u) {
                    r->d[6] = set_word(r->d[6], rd16(m, r->a[2]));
                    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x061376u + (r->d[6] & 0xFFFFu) * 2u);
                    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 8));
                    r->d[2] = rd32(m, a4 + 0x08u) + r->d[0];
                    wr32(m, a4 + 0xA0u, r->d[2]);
                    r->d[3] = r->d[2] + 0x400u; r->d[2] -= 0x400u;
                    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x061386u + (r->d[6] & 0xFFFFu) * 2u);
                    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 8));
                    r->d[4] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xCCu) + r->d[0];
                    wr32(m, a4 + 0xA4u, r->d[4]);
                    r->d[5] = r->d[4] + 0x600u; r->d[4] -= 0x600u;
                    r->a[7] = sp - 12u;
                    wr32(m, r->a[7] + 0u, r->d[6]); wr32(m, r->a[7] + 4u, r->d[7]); wr32(m, r->a[7] + 8u, r->a[2]);
                    push_long(m, r, 0x06125Au);
                    push_long(m, r, 0x02567Au);
                    if (Gl_0256AA(m, r) < 0 || Gl_025930(m, r) < 0) return -1;
                    r->d[6] = rd32(m, r->a[7] + 0u); r->d[7] = rd32(m, r->a[7] + 4u); r->a[2] = rd32(m, r->a[7] + 8u);
                    r->a[7] += 12u;
                    uint16_t mask = (uint16_t)r->d[1] & 0x3FFFu;
                    r->d[0] = set_word(r->d[0], mask);
                    if (mask != 0u) {
                        r->a[1] = r->a[2] + 0x14u;
                        r->d[2] = (rd16(m, r->a[2] + 0x08u) & 3u) * 2u;
                        r->a[1] += r->d[2];
                        wr16(m, r->a[1], (uint16_t)(rd16(m, r->a[1]) - mask));
                        if ((rd16(m, r->a[1]) & 0x8000u) == 0u) {
                            if (rd16(m, r->a[2] + 0x1Eu) & 0x8000u)
                                wr16(m, r->a[2] + 0x1Eu, 1u);
                        } else {
                            r->d[0] = 0x00001000u;
                            r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] & 0xC000u);
                            push_long(m, r, 0x06128Cu);
                            if (Gl_001F24(m, r) < 0) return -1;
                            wr16(m, r->a[5] - 0x4732u, (uint16_t)(rd16(m, r->a[5] - 0x4732u) + 2u));
                            push_long(m, r, 0x061294u);
                            if (sGl_0619B0(m, r) < 0) return -1;
                            push_long(m, r, 0x061298u);
                            if (sGl_0614E6(m, r) < 0) return -1;
                        }
                    }
                }
            }
        tail:
            r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
            r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x1Eu));
            if ((r->d[0] & 0x8000u) == 0u) {
                uint16_t w = (uint16_t)(r->d[0] - 1u);
                r->d[0] = set_word(r->d[0], w);
                wr16(m, r->a[2] + 0x1Eu, w);
                if ((w & 0x8000u) == 0u) r->d[3] = set_word(r->d[3], 2u);
            }
            push_long(m, r, 0x0612BEu);
            if (sGl_0612CA(m, r) < 0) return -1;
        }
        r->a[2] += 0x20u;
        r->d[7] = set_word(r->d[7], (uint16_t)(d7 - 1));
    }
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x05E9B0: integrate the boss's motion, update hits, and draw its parts. */
static int boss_update(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    uint16_t countdown = rd16(m, obj + 0xBAu);
    if ((int16_t)countdown >= 0)
        wr16(m, obj + 0xBAu, countdown - 1u);
    wr16(m, obj + 0xDCu, rd16(m, obj + 0xDCu) + 1u);
    for (unsigned i = 0; i < 3u; ++i) {
        uint32_t velocity = rd32(m, obj + 0x18u + 4u * i);
        if (i < 2u) {
            uint32_t delta = rd32(m, obj + 0x60u + 4u * i) - velocity;
            if ((int32_t)delta < 0)
                velocity -= (uint32_t)((int32_t)(0u - delta) >> 6);
            else
                velocity += delta >> 6;
            wr32(m, obj + 0x18u + 4u * i, velocity);
        }
        r->d[i] = velocity;
        wr32(m, obj + 8u + 4u * i, rd32(m, obj + 8u + 4u * i) + velocity);
    }
    if (draw_side(m, r, true) != 0 || draw_side(m, r, false) != 0)
        return -1;

    if (rd8(m, obj + 0x132u) == 0u) {
        if (call_at(m, r, 0x05EDAEu, Gl_05F6FE) != 0 || call_at(m, r, 0x05EDB2u, Gl_05FA6C) != 0)
            return -1;
        if (rd8(m, obj + 0x87u) != 0u) {
            r->a[0] = obj + 0x3Cu;
            if (call_at(m, r, 0x05EDC4u, Gl_0307F8) != 0)
                return -1;
            uint16_t damage = (uint16_t)r->d[1] & 0x3FFFu;
            r->d[0] = set_word(r->d[0], damage);
            if (damage != 0u) {
                uint16_t phase = rd16(m, obj + 0xD8u);
                if (phase != 2u)
                    damage >>= phase == 0u ? 3u : 1u;
                r->d[0] = set_word(r->d[0], damage);
                uint16_t health = (uint16_t)(rd16(m, obj + 0x36u) - damage);
                wr16(m, obj + 0x36u, health);
                if ((int16_t)health < 0)
                    return -1;
                if ((int16_t)rd16(m, obj + 0x3Au) < 0)
                    wr16(m, obj + 0x3Au, 1u);
            }
            if (rd32(m, obj + 0x10u) == 0u && rd8(m, obj + 0x132u) == 0u) {
                if (call_at(m, r, 0x05EE0Eu, Gl_05F5EE) != 0)
                    return -1;
                r->d[0] = set_word(r->d[0], rd16(m, obj + 0x88u));
                if ((uint16_t)r->d[0] != 0u)
                    return -1;
            }
        }
    }

    if (call_at(m, r, 0x05EECEu, Gl_06214E) != 0)
        return -1;
    r->d[3] = set_word(r->d[3], rd16(m, obj + 0x46u));
    uint16_t flash = rd16(m, obj + 0x3Au);
    if ((int16_t)flash >= 0) {
        --flash;
        wr16(m, obj + 0x3Au, flash);
        if ((int16_t)flash >= 0)
            r->d[3] = 2u;
    }
    wr16(m, obj + 0xA0u, (uint16_t)r->d[3]);
    if ((int8_t)rd8(m, obj + 0x157u) >= 0 && call_at(m, r, 0x05EEEEu, Gl_0620FA) != 0)
        return -1;
    r->d[2] = rd32(m, obj + 0x10u);
    if (r->d[2] == 0u) {
        if (call_at(m, r, 0x05EEF8u, Gl_05F4C6) != 0)
            return -1;
    } else {
        return -1;
    }

    const uint32_t returns[] = {0x05EF9Au, 0x05EFC6u, 0x05EFF2u, 0x05F01Eu};
    for (unsigned i = 0; i < 4u; ++i) {
        r->d[0] = rd32(m, obj + 8u);
        r->d[1] = rd32(m, obj + 0xCu);
        r->d[3] = flash_palette(m, r, obj);
        r->d[5] = 0u;
        r->a[0] = i < 2u ? 0x0C2C62u : 0x0C2C68u;
        r->d[2] = rd32(m, obj + 0x10u) + 0x100u;
        if (call_at(m, r, returns[i], (i & 1u) == 0u ? Gl_029AB2 : Gl_02BB74) != 0)
            return -1;
    }
    if (draw_segments(m, r, obj) != 0 || draw_column(m, r, obj, true) != 0 ||
        draw_column(m, r, obj, false) != 0 || call_at(m, r, 0x05F386u, sGl_061174) != 0)
        return -1;
    r->a[7] += 4u;
    return 0;
}

int Gl_05E7E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    uint16_t d0w, d1w;
    uint32_t d2;

    push_long(m, r, 0x0005E7E4u);                       /* 0x05E7E0 jsr $5e3f0(pc) */
    if (Gl_05E3F0(m, r) < 0)
        return -1;

    d2 = 0x60u;                                         /* 0x05E7E4 moveq #$60, d2 */
    d0w = (uint16_t)((uint16_t)r->d[0] - rd16(m, obj + 0x24u)); /* 0x05E7E6 sub.w $24(a4), d0 */
    if ((int16_t)d0w < 0) {                             /* 0x05E7EA bpl.b $5e7f0 */
        d2 = 0u - d2;                                   /* 0x05E7EC neg.l d2 */
        d0w = (uint16_t)(0u - d0w);                     /* 0x05E7EE neg.w d0 */
    }
    r->d[0] = set_word(r->d[0], d0w);
    if (((uint16_t)(d0w - 0x0Cu) & 0x8000u) == 0u)      /* 0x05E7F0..0x05E7F4 cmpi.w #$c, d0 ; bmi.b */
        wr32(m, obj + 0x60u, d2);                       /* 0x05E7F6 move.l d2, $60(a4) */

    d2 = 0x60u;                                         /* 0x05E7FA moveq #$60, d2 */
    d1w = (uint16_t)((uint16_t)r->d[1] - rd16(m, obj + 0x26u)); /* 0x05E7FC sub.w $26(a4), d1 */
    if ((int16_t)d1w < 0) {                             /* 0x05E800 bpl.b $5e806 */
        d2 = 0u - d2;                                   /* 0x05E802 neg.l d2 */
        d1w = (uint16_t)(0u - d1w);                     /* 0x05E804 neg.w d1 */
    }
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = d2;
    if (((uint16_t)(d1w - 0x08u) & 0x8000u) == 0u)      /* 0x05E806..0x05E80A cmpi.w #$8, d1 ; bmi.b */
        wr32(m, obj + 0x64u, d2);                       /* 0x05E80C move.l d2, $64(a4) */

    return boss_update(m, r);                           /* 0x05E810 jmp $5e9b0(pc) */
}
