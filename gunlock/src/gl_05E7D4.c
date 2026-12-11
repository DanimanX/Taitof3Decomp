/* ROM 0x05E7D4: steer towards the pattern target and update the boss. */
#include "gl_auto.h"
#include <stdbool.h>

static int call_at(const f3mem_t *m, f3regs_t *r, uint32_t pc,
                   int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, pc);
    return fn(m, r);
}

/* 0x048FA0 (no capture reaches it yet, not counted): look up a radius-scaled vector and rotate it into the desired octant. */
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

    /* 0x05EA0A / 0x05EBD8: skip a destroyed side. */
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

    /* 0x05EA84 / 0x05EC52: resolve the side palette and project its sprite. */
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

/* ROM 0x05E9B0: integrate the boss's motion, update hits, and draw its parts. */
static int boss_update(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    /* 0x05E9B0..0x05E9BA: tick the countdown and frame counter. */
    uint16_t countdown = rd16(m, obj + 0xBAu);
    if ((int16_t)countdown >= 0)
        wr16(m, obj + 0xBAu, countdown - 1u);
    wr16(m, obj + 0xDCu, rd16(m, obj + 0xDCu) + 1u);
    /* 0x05E9BE..0x05EA06: ease X/Y velocity, then integrate X, Y and Z. */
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

    /* 0x05EDA2..0x05EDE4: update the main body and read damage. */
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
                    return -1;                         /* 0x05EDE6: destruction path */
                if ((int16_t)rd16(m, obj + 0x3Au) < 0)
                    wr16(m, obj + 0x3Au, 1u);
            }
            /* 0x05EDFA..0x05EE12: update contact at ground depth. */
            if (rd32(m, obj + 0x10u) == 0u && rd8(m, obj + 0x132u) == 0u) {
                if (call_at(m, r, 0x05EE0Eu, Gl_05F5EE) != 0)
                    return -1;
                r->d[0] = set_word(r->d[0], rd16(m, obj + 0x88u));
                if ((uint16_t)r->d[0] != 0u)
                    return -1;                         /* 0x05EE16: contact reaction */
            }
        }
    }

    /* 0x05EECA..0x05EEF8: update parts, flash palette and ground projection. */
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
        return -1;                                     /* 0x05EEFC: airborne projection */
    }

    /* 0x05EF6E..0x05F01E: emit four body sprite passes. */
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
        draw_column(m, r, obj, false) != 0 || call_at(m, r, 0x05F386u, Gl_061174) != 0)
        return -1;
    r->a[7] += 4u;                                     /* 0x05F386 rts */
    return 0;
}

int Gl_05E7D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    uint16_t d0w, d1w;
    uint32_t d2;

    push_long(m, r, 0x05E7D8u);                           /* 0x05E7D4 jsr 05E428(pc) */
    if (Gl_05E428(m, r) < 0)
        return -1;

    /* 0x05E7D8 bra.b $5e7e4 */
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
