/* ROM 0x08AD64: Spawn the projectile pattern selected by the object's low flag bits. */
#include "gl_auto.h"

static void set_byte(uint32_t *reg, uint8_t value)
{
    *reg = (*reg & 0xFFFFFF00u) | value;
}

/* 0x08AD7C–0x08AD8A and corresponding angle calculations in the other patterns. */
static void roll_angle(const f3mem_t *m, f3regs_t *r)
{
    uint32_t rng = r->a[5] - 0x7F0Au;
    set_byte(&r->d[5], rd8(m, rng));
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] + 3u));
    wr8(m, rng, (uint8_t)(rd8(m, rng) + r->d[5]));
    set_byte(&r->d[5], (uint8_t)((r->d[5] & 15u) + rd8(m, r->a[4] + 0x60u)));
}

/* 0x08ADA0–0x08ADB0, repeated before each spawn. */
static void load_projectile(const f3mem_t *m, f3regs_t *r, uint32_t speed)
{
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    r->d[4] = (uint16_t)((int16_t)rd16(m, r->a[5] - 0x5CF0u) >> 1) + speed;
}

int Gl_08AD64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4], a5 = r->a[5];
    uint32_t level = a5 - 0x5CF0u, rng = a5 - 0x7F0Au;
    unsigned pattern = rd8(m, obj + 0x41u) & 3u;
    r->a[1] = 0x08AD54u; /* 0x08AD64 */
    r->d[0] = pattern; /* 0x08AD68 / 0x08AD6A / 0x08AD6E */
    r->a[0] = rd32(m, r->a[1] + pattern * 4u); /* 0x08AD72 */

    if (pattern < 2u) { /* 0x08AD76 jmp: 0x08AD78 or 0x08AF10 */
        static const uint32_t returns[2][4] = {
            {0x08ADC0u, 0x08AE0Au, 0x08AE54u, 0x08AE9Cu},
            {0x08AF54u, 0x08AF98u, 0x08AFDCu, 0x08B020u}
        };
        static const unsigned costs[] = {3u, 5u, 6u};
        if (pattern == 0u)
            r->d[7] = set_word(r->d[7], rd16(m, level)); /* 0x08AD78 */

        for (unsigned i = 0; i < 4u; ++i) {
            /* 0x08AD7C / 0x08ADC6 / 0x08AE10 / 0x08AE58;
             * 0x08AF10 / 0x08AF54 / 0x08AF98 / 0x08AFDC */
            roll_angle(m, r);
            r->a[1] = rd32(m, obj + 0x76u);
            if (rd32(m, obj + 8u) >= rd32(m, r->a[1] + 8u))
                set_byte(&r->d[5], (uint8_t)(r->d[5] - 15u));
            load_projectile(m, r, 0x10024u + i * 2u);
            r->a[0] = obj + 8u;
            push_long(m, r, returns[pattern][i]);
            if (Gl_03C886(m, r) != 0)
                return -1;
            /* 0x08ADC0 / 0x08AE0A / 0x08AE54 */
            if (pattern == 0u && i < 3u) {
                uint16_t remaining = (uint16_t)(r->d[7] - costs[i]);
                r->d[7] = set_word(r->d[7], remaining);
                if ((int16_t)remaining < 0)
                    break;
            }
        }
        if (pattern == 0u) {
            static const uint32_t tail_returns[] = {0x08AEC0u, 0x08AEE6u, 0x08AF0Cu};
            static const int angles[] = {0, -8, 8};
            /* 0x08AE9C / 0x08AEC0 / 0x08AEE6 */
            for (unsigned i = 0; i < 3u; ++i) {
                load_projectile(m, r, i == 0u ? 0x10028u : 0x10026u);
                set_byte(&r->d[5], (uint8_t)(rd8(m, obj + 0x60u) + angles[i]));
                r->a[0] = obj + 8u;
                push_long(m, r, tail_returns[i]);
                if (Gl_03C886(m, r) != 0)
                    return -1;
            }
        }
    } else { /* 0x08B024 / 0x08B0E0 */
        wr32(m, obj + 0x7Cu, 0);
        roll_angle(m, r); /* 0x08B02C / 0x08B0E8 */
        wr8(m, obj + 0x7Cu, (uint8_t)r->d[5]); /* 0x08B03E / 0x08B0FA */
        wr8(m, obj + 0x7Cu, (uint8_t)(r->d[5] - (pattern == 2u ? 8u : 0x48u)));
        /* 0x08B046–0x08B066 / 0x08B104–0x08B11C */
        uint16_t rank = rd16(m, level);
        uint16_t count = pattern == 2u ? (uint16_t)(rank / 3u + 5u) :
                         (uint16_t)(((int16_t)rank >> 2) + 4);
        uint16_t divisor = pattern == 2u ? count : (uint16_t)(count * 2u);
        if (divisor == 0)
            return -1;
        wr8(m, obj + 0x7Eu, (uint8_t)(256u / divisor));
        r->d[7] = set_word(r->d[7], pattern == 2u ? (uint16_t)(count - 1u) : count);

        do {
            /* 0x08B068–0x08B0B8 / 0x08B120–0x08B15C */
            load_projectile(m, r, 0x10028u);
            uint16_t old = rd16(m, rng);
            uint16_t adjust = pattern == 2u ? (uint16_t)((old & 15u) - 7u) : (old & 7u);
            r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + adjust));
            wr16(m, rng, (uint16_t)(old + adjust));
            r->d[5] = rd8(m, obj + 0x7Cu);
            if (pattern == 2u) {
                old = rd16(m, rng);
                adjust = (uint16_t)((old & 63u) - 31u);
                r->d[6] = set_word(r->d[6], adjust);
                set_byte(&r->d[5], (uint8_t)(r->d[5] + adjust));
                wr16(m, rng, (uint16_t)(old + adjust));
            }
            r->a[0] = obj + 8u;
            push_long(m, r, pattern == 2u ? 0x08B0B0u : 0x08B154u);
            if (Gl_03C886(m, r) != 0)
                return -1;
            uint8_t step = rd8(m, obj + 0x7Eu);
            set_byte(&r->d[0], step);
            wr8(m, obj + 0x7Cu, (uint8_t)(rd8(m, obj + 0x7Cu) + step));
            r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));
        } while ((uint16_t)r->d[7] != 0xFFFFu);

        if (pattern == 2u) {
            /* 0x08B0BC–0x08B0DC: use the A0 left by the previous spawn. */
            load_projectile(m, r, 0x10028u);
            set_byte(&r->d[5], rd8(m, obj + 0x6Cu));
            push_long(m, r, 0x08B0DCu);
            if (Gl_03C886(m, r) != 0)
                return -1;
        }
    }
    r->a[7] += 4u; /* 0x08B160 rts */
    return 0;
}
