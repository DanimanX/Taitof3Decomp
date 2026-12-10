/* ROM 0x08ACE6: Update the score and switch the object to its breakup animation. */
#include "gl_auto.h"

/* ROM 0x03B258: Install the breakup script and process its first frame. */
static int start_breakup(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    wr32(m, obj + 0x60u, 0x03B987u); /* 0x03B258 */
    wr32(m, obj + 0x64u, 0x0C4CA8u); /* 0x03B260 */
    /* 0x03B268 bra.w $3b410 */
    wr32(m, obj + 4u, 0x03B418u); /* 0x03B410 */
    r->a[0] = rd32(m, obj + 0x60u); /* 0x03B418 */
    int8_t step = (int8_t)rd8(m, r->a[0]++); /* 0x03B41C */
    r->d[5] = set_word(r->d[5], (uint16_t)(int16_t)step); /* 0x03B41E */
    /* 0x03B420 bmi */
    if (step < 0) {
        wr16(m, obj, 0); /* 0x03B44C */
        r->a[7] += 4u; /* 0x03B44E */
        return 0;
    }
    wr32(m, obj + 0x60u, r->a[0]); /* 0x03B422 */
    r->d[0] = rd32(m, obj + 8u); /* 0x03B426 */
    r->d[1] = rd32(m, obj + 0xCu); /* 0x03B42A */
    r->d[3] = 10; /* 0x03B42E */
    r->a[0] = rd32(m, obj + 0x64u); /* 0x03B430 */
    push_long(m, r, 0x03B43Au); /* 0x03B434 */
    int status = Gl_02D544(m, r);
    if (status != 0)
        return status;

    r->d[0] = rd32(m, obj + 0x18u); /* 0x03B43A */
    wr32(m, obj + 8u, rd32(m, obj + 8u) + r->d[0]); /* 0x03B43E */
    r->d[0] = rd32(m, obj + 0x1Cu); /* 0x03B442 */
    wr32(m, obj + 0xCu, rd32(m, obj + 0xCu) + r->d[0]); /* 0x03B446 */
    r->a[7] += 4u; /* 0x03B44A */
    return 0;
}

/* ROM 0x0B55EA: copy (A5+0x7122)[0] bytes from A5+0x7122 into sound DPRAM ring buffer A1+D1 (mod 0x400) */
static int sGl_0B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[5] + 0x7122u;
    uint32_t a1 = r->a[1];
    uint16_t d1 = (uint16_t)r->d[1];
    uint8_t cnt = rd8(m, a2++);
    uint16_t d0 = (uint16_t)(cnt - 1u);

    wr8(m, a1 + (uint32_t)(int16_t)d1, cnt);
    goto step;
    for (;;) {
        wr8(m, a1 + (uint32_t)(int16_t)d1, rd8(m, a2++));
step:
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);
        if (d0-- == 0u) {
            break;
        }
    }

    r->d[0] = set_word(0u, 0xFFFFu);
    r->d[1] = set_word(r->d[1], d1);
    r->a[2] = a2;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B574E: queue op-2 sound packet into DPRAM via 0x0B55EA */
static int sGl_0B574E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint8_t ch = rd8(m, a0);
    uint16_t idx = (uint16_t)((uint16_t)(ch - 1u) << 3);
    uint8_t low = (uint8_t)((uint8_t)idx + rd8(m, a0 + 2u));
    uint16_t off = (uint16_t)((idx & 0xFF00u) | low);
    uint32_t ptr = a5 + 0x7075u + (uint32_t)(int16_t)off;
    uint8_t cur;
    uint32_t a2;

    push_long(m, r, ptr);
    cur = rd8(m, ptr);
    r->d[0] = (uint32_t)cur;
    if (cur != 0u) {
        a2 = a5 + 0x7122u;
        wr16(m, a2, 0x058Fu); a2 += 2u;
        wr8(m, a2++, rd8(m, a0));
        wr8(m, a2++, rd8(m, a0 + 2u));
        wr8(m, a2++, cur);
        r->a[2] = a2;
        push_long(m, r, 0x000B577Eu);
        sGl_0B55EA(m, r);
    }

    a2 = a5 + 0x7122u;
    wr16(m, a2, 0x068Du); a2 += 2u;
    wr8(m, a2++, rd8(m, a0));
    wr8(m, a2++, rd8(m, a0 + 2u));
    wr8(m, a2++, rd8(m, a0 + 3u));
    wr8(m, a2++, rd8(m, a0 + 4u));
    r->a[2] = a2;
    push_long(m, r, 0x000B5798u);
    sGl_0B55EA(m, r);

    a2 = a5 + 0x7122u;
    wr16(m, a2, 0x068Eu); a2 += 2u;
    wr8(m, a2++, rd8(m, a0));
    wr8(m, a2++, rd8(m, a0 + 2u));
    wr8(m, a2++, rd8(m, a0 + 5u));
    wr8(m, a2++, rd8(m, a0 + 1u));
    r->a[2] = a2;
    push_long(m, r, 0x000B57B2u);
    sGl_0B55EA(m, r);

    a2 = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[2] = a2;
    wr8(m, a2, rd8(m, a0 + 5u));
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B562A: queue sound effect ID (word at SP+4) into sound DPRAM */
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, svd0, svd1, svd2, sva0, sva1, sva2;
    int16_t cmd, max_cmd;
    uint32_t a0, a1;
    uint16_t d1;
    uint8_t op;
    int16_t off;

    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) == 0u) {
        if (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u) {
            r->a[7] += 4u;
            return 0;
        }
    }
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }

    sp = r->a[7];
    svd0 = r->d[0]; svd1 = r->d[1]; svd2 = r->d[2];
    sva0 = r->a[0]; sva1 = r->a[1]; sva2 = r->a[2];
    wr32(m, sp - 24u, svd0); wr32(m, sp - 20u, svd1); wr32(m, sp - 16u, svd2);
    wr32(m, sp - 12u, sva0); wr32(m, sp - 8u, sva1); wr32(m, sp - 4u, sva2);
    r->a[7] = sp - 24u;

    if (rd8(m, a5 + 0x70A0u) != 0u) {
        goto out;
    }
    cmd = (int16_t)rd16(m, sp + 4u);
    if (cmd < 0) {
        goto out;
    }
    max_cmd = (int16_t)rd16(m, 0x000B5EB4u);
    if (cmd > max_cmd) {
        goto out;
    }

    a1 = 0x00C00000u;
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    a0 = rd32(m, a5 + 0x709Cu);
    a0 = rd32(m, a0 + (uint32_t)((int32_t)cmd * 4));
    op = rd8(m, a0++);
    off = (int16_t)rd16(m, 0x000B568Eu + (uint32_t)op * 2u);

    r->d[0] = (uint32_t)(uint16_t)off;
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], (uint16_t)max_cmd);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x000B5682u);
    if ((uint32_t)(0x000B568Eu + (int32_t)off) == 0x000B574Eu) {
        sGl_0B574E(m, r);
    } else {
        return -1;
    }

    d1 = (uint16_t)r->d[1];
    d1 = (uint16_t)(d1 + d1);
    wr16(m, a1 + 0x480u, d1);

out:
    r->d[0] = svd0; r->d[1] = svd1; r->d[2] = svd2;
    r->a[0] = sva0; r->a[1] = sva1; r->a[2] = sva2;
    r->a[7] = sp + 4u;
    return 0;
}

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

/* ROM 0x08AD64: Spawn the projectile pattern selected by the object's flags. */
static int spawn_pattern(const f3mem_t *m, f3regs_t *r)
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

int Gl_08ACE6(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x100u; /* 0x08ACE6 */
    push_long(m, r, 0x08ACF2u); /* 0x08ACEC */
    int status = Gl_001F24(m, r);
    if (status != 0)
        return status;

    uint32_t count = r->a[5] - 0x4732u;
    wr16(m, count, (uint16_t)(rd16(m, count) + 1u)); /* 0x08ACF2 */
    uint32_t obj = r->a[4];
    uint8_t flags = rd8(m, obj + 0x41u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | flags; /* 0x08ACF6 */
    if ((int8_t)flags < 0) { /* 0x08ACFA */
        push_word(m, r, 0x31u); /* 0x08ACFC */
        push_long(m, r, 0x08AD06u); /* 0x08AD00 */
        if (sGl_0B562A(m, r) != 0)
            return -1;
        r->a[7] += 2u; /* 0x08AD06 */
        push_long(m, r, 0x08AD0Cu); /* 0x08AD08 */
        if (spawn_pattern(m, r) != 0)
            return -1;
    }

    /* 0x08AD0C asr.w / 0x08AD10 roxr.w */
    wr32(m, obj + 0x18u, (uint32_t)((int32_t)rd32(m, obj + 0x18u) >> 1));
    /* 0x08AD14 asr.w / 0x08AD18 roxr.w */
    wr32(m, obj + 0x1Cu, (uint32_t)((int32_t)rd32(m, obj + 0x1Cu) >> 1));
    r->d[4] = 0; /* 0x08AD1C */
    return start_breakup(m, r); /* 0x08AD1E jmp */
}
