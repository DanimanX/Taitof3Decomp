/* ROM 0x043BDC: decrement stage-3 boss phase timer +0x62; when >= 0 tick 0x0444D4, else arm 0x043BF2 with +0x62=0x10, call 0x04589A and tick 0x0444D4. */
#include "gl_auto.h"

#define W16(reg, v) do { (reg) = ((reg) & 0xFFFF0000u) | (uint16_t)(v); } while (0)
#define B8(reg, v)  do { (reg) = ((reg) & 0xFFFFFF00u) | (uint8_t)(v); } while (0)

static int16_t boss_dec(const f3mem_t *m, uint32_t addr)
{
    uint16_t value = (uint16_t)(rd16(m, addr) - 1u);
    wr16(m, addr, value);
    return (int16_t)value;
}

/* ROM 0x03A8EA: pick player target slot into A1. */
static int sGl_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint8_t active = rd8(m, a5 - 0x34EEu);
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 12u);
    B8(r->d[4], active);
    if ((active & 2u) == 0u) {
        r->a[1] = a5 - 0x34ECu;
    } else {
        r->a[1] = a5 - 0x33ECu;
        if (active & 1u) {
            push_long(m, r, r->d[1]); push_long(m, r, r->d[0]);
            r->d[2] = rd32(m, a5 - 0x34E4u); r->d[3] = rd32(m, a5 - 0x34E0u);
            push_long(m, r, 0x0003A912u); if (Gl_00B7B6(m, r) < 0) return -1;
            W16(r->d[4], r->d[1]);
            r->d[0] = rd32(m, r->a[7]); r->d[1] = rd32(m, r->a[7] + 4u); r->a[7] += 8u;
            r->d[2] = rd32(m, a5 - 0x33E4u); r->d[3] = rd32(m, a5 - 0x33E0u);
            push_long(m, r, 0x0003A924u); if (Gl_00B7B6(m, r) < 0) return -1;
            if ((uint16_t)r->d[1] > (uint16_t)r->d[4]) {
                W16(r->d[1], r->d[4]); r->a[1] = a5 - 0x34ECu;
            }
        }
    }
    r->a[7] += 4u;
    return 0;
}

static void damp3(const f3mem_t *m, uint32_t base)
{
    for (unsigned k = 0; k < 3u; ++k) {
        uint32_t v = rd32(m, base + k * 4u);
        wr32(m, base + k * 4u, v - (uint32_t)((int32_t)v >> 4));
    }
}

static int sGl_046876(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    if (boss_dec(m, a4 + 0x170u) < 0) return -1;
    damp3(m, a4 + 0x154u);
    wr32(m, a4 + 0x148u, rd32(m, a4 + 0x148u) + rd32(m, a4 + 0x154u));
    wr32(m, a4 + 0x14Cu, rd32(m, a4 + 0x14Cu) + rd32(m, a4 + 0x158u));
    wr32(m, a4 + 0x150u, rd32(m, a4 + 0x150u) + rd32(m, a4 + 0x15Cu));
    if ((int16_t)rd16(m, a4 + 0x13Au) >= 0) {
        if (rd32(m, a4 + 0x150u) == 0u) return -1;
        r->a[0] = a4 + 0x16Cu;
        push_long(m, r, 0x00046614u);
        if (Gl_0307F8(m, r) < 0) return -1;
        if ((uint16_t)r->d[1] != 0u) {
            if (rd8(m, a4 + 0x6Fu) == 0u) {
                W16(r->d[0], (uint16_t)r->d[1] & 0x3FFFu);
                w = (uint16_t)(rd16(m, a4 + 0x13Au) - (uint16_t)r->d[0]);
                wr16(m, a4 + 0x13Au, w);
                if ((int16_t)w < 0) return -1;
            }
            if ((int16_t)rd16(m, a4 + 0x140u) < 0) wr16(m, a4 + 0x140u, 1u);
        }
    }
    r->a[0] = 0x000C144Au;
    r->d[3] = rd32(m, a4 + 0x150u) == 0u ? 0x002Au : 0x0030u;
    if ((int16_t)rd16(m, a4 + 0x140u) >= 0 && boss_dec(m, a4 + 0x140u) >= 0) r->d[3] = 2u;
    r->d[5] = rd8(m, a4 + 0x142u) == 0u ? 0u : 1u;
    r->d[2] = rd32(m, a4 + 0x150u);
    r->d[0] = rd32(m, a4 + 0x148u); r->d[1] = rd32(m, a4 + 0x14Cu);
    push_long(m, r, 0x0004667Eu);
    if (Gl_029BD8(m, r) < 0) return -1;
    wr16(m, a4 + 0x144u, (uint16_t)r->d[0]); wr16(m, a4 + 0x146u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x143u, (uint8_t)r->d[4]);
    W16(r->d[2], rd16(m, a4 + 0x13Au));
    if ((int16_t)(uint16_t)r->d[2] < 0) { r->a[7] += 4u; return 0; }
    r->a[0] = a4 + 0x16Cu;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x144u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x146u);
    r->d[5] = rd32(m, a4 + 0x148u); r->d[6] = rd32(m, a4 + 0x14Cu); r->d[7] = rd32(m, a4 + 0x150u);
    r->d[2] = (((r->d[2] << 16) | (r->d[2] >> 16)) & 0xFFFF0000u) | 2u;
    W16(r->d[3], 6u);
    B8(r->d[4], rd8(m, a4 + 0x143u));
    return Gl_030446(m, r);
}

static int sGl_025676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x02567Au);
    if (Gl_0256AA(m, r) < 0) return -1;
    return Gl_025930(m, r);
}

static int sGl_04719E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    if (rd8(m, a4 + 0x1BAu) == 0u) {
        r->d[2] = rd32(m, a4 + 0x1C0u) - 0x0800u;
        r->d[3] = rd32(m, a4 + 0x1C0u) + 0x0800u;
        r->d[4] = rd32(m, a4 + 0x1C4u) - 0x4800u;
        r->d[5] = rd32(m, a4 + 0x1C4u) - 0x2000u;
        push_long(m, r, 0x000471CEu);
        if (sGl_025676(m, r) < 0) return -1;
        W16(r->d[0], (uint16_t)r->d[1]);
        if ((uint16_t)r->d[1] != 0u) {
            if (rd8(m, a4 + 0x6Fu) == 0u) {
                uint16_t dmg = (uint16_t)r->d[0] & 0x3FFFu;
                W16(r->d[0], dmg);
                w = (uint16_t)(rd16(m, a4 + 0x1B2u) - dmg);
                wr16(m, a4 + 0x1B2u, w);
                if ((int16_t)w < 0) return -1;
                if ((int16_t)w <= 0x23) return -1;
            }
            if ((int16_t)rd16(m, a4 + 0x1B8u) < 0) wr16(m, a4 + 0x1B8u, 1u);
        }
    }
    r->d[2] = rd32(m, a4 + 0x1C0u) - 0x1000u;
    r->d[3] = rd32(m, a4 + 0x1C0u) + 0x1000u;
    r->d[4] = rd32(m, a4 + 0x1C4u) - 0x2000u;
    r->d[5] = rd32(m, a4 + 0x1C4u) + 0x3800u;
    push_long(m, r, 0x00047226u);
    if (sGl_025676(m, r) < 0) return -1;
    W16(r->d[0], (uint16_t)r->d[1]);
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            uint16_t dmg = (uint16_t)r->d[0] & 0x3FFFu;
            W16(r->d[0], dmg);
            w = (uint16_t)(rd16(m, a4 + 0x1B2u) - dmg);
            wr16(m, a4 + 0x1B2u, w);
            if ((int16_t)w < 0) return -1;
            if (rd8(m, a4 + 0x1BAu) == 0u && (int16_t)w <= 0x23) return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x1B8u) < 0) wr16(m, a4 + 0x1B8u, 1u);
    }
    return 0;
}

static int sGl_047446(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    if (boss_dec(m, a4 + 0x1DCu) < 0) return -1;
    damp3(m, a4 + 0x1CCu);
    wr32(m, a4 + 0x1C0u, rd32(m, a4 + 0x1C0u) + rd32(m, a4 + 0x1CCu));
    wr32(m, a4 + 0x1C4u, rd32(m, a4 + 0x1C4u) + rd32(m, a4 + 0x1D0u));
    wr32(m, a4 + 0x1C8u, rd32(m, a4 + 0x1C8u) + rd32(m, a4 + 0x1D4u));
    if ((int16_t)rd16(m, a4 + 0x1B2u) >= 0) {
        if (rd32(m, a4 + 0x1C8u) == 0u) {
            if (sGl_04719E(m, r) < 0) return -1;
        }
        r->a[0] = a4 + 0x1D8u;
        push_long(m, r, 0x00047264u);
        if (Gl_0307F8(m, r) < 0) return -1;
        if ((uint16_t)r->d[1] != 0u) {
            if (rd8(m, a4 + 0x6Fu) == 0u) {
                W16(r->d[0], (uint16_t)r->d[1] & 0x3FFFu);
                w = (uint16_t)(rd16(m, a4 + 0x1B2u) - (uint16_t)r->d[0]);
                wr16(m, a4 + 0x1B2u, w);
                if ((int16_t)w < 0) return -1;
                if (rd8(m, a4 + 0x1BAu) == 0u && (int16_t)w <= 0x23) return -1;
            }
            if ((int16_t)rd16(m, a4 + 0x1B8u) < 0) wr16(m, a4 + 0x1B8u, 1u);
        }
    }
    r->d[3] = rd32(m, a4 + 0x1C8u) == 0u ? 0x002Au : 0x0030u;
    if ((int16_t)rd16(m, a4 + 0x1B8u) >= 0 && boss_dec(m, a4 + 0x1B8u) >= 0) r->d[3] = 2u;
    r->a[0] = 0x000C1438u;
    r->d[0] = rd32(m, a4 + 0x1C0u); r->d[1] = rd32(m, a4 + 0x1C4u); r->d[2] = rd32(m, a4 + 0x1C8u);
    if (r->d[2] == 0u) { push_long(m, r, 0x000472B6u); if (Gl_02D904(m, r) < 0) return -1; }
    else { push_long(m, r, 0x000472BEu); if (Gl_029AB2(m, r) < 0) return -1; }
    r->a[0] = 0x000C1426u;
    r->d[5] = rd8(m, a4 + 0x1BAu) == 0u ? 0u : 1u;
    r->d[0] = rd32(m, a4 + 0x1C0u); r->d[1] = rd32(m, a4 + 0x1C4u); r->d[2] = rd32(m, a4 + 0x1C8u);
    if (r->d[2] == 0u) { push_long(m, r, 0x000472E0u); if (Gl_02DB44(m, r) < 0) return -1; }
    else { r->d[2] += 0x100u; push_long(m, r, 0x000472EEu); if (Gl_029BD8(m, r) < 0) return -1; }
    wr16(m, a4 + 0x1BCu, (uint16_t)r->d[0]); wr16(m, a4 + 0x1BEu, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x1BBu, (uint8_t)r->d[4]);
    W16(r->d[2], rd16(m, a4 + 0x1B2u));
    if ((int16_t)(uint16_t)r->d[2] < 0) { r->a[7] += 4u; return 0; }
    r->a[0] = a4 + 0x1D8u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1BCu);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1BEu);
    r->d[5] = rd32(m, a4 + 0x1C0u); r->d[6] = rd32(m, a4 + 0x1C4u); r->d[7] = rd32(m, a4 + 0x1C8u);
    if (r->d[7] == 0u) return Gl_0306E6(m, r);
    r->d[2] = (((r->d[2] << 16) | (r->d[2] >> 16)) & 0xFFFF0000u) | 2u;
    W16(r->d[3], 6u);
    B8(r->d[4], rd8(m, a4 + 0x1BBu));
    return Gl_030446(m, r);
}

static int sGl_047966(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    if (boss_dec(m, a4 + 0x23Cu) < 0) return -1;
    damp3(m, a4 + 0x22Cu);
    wr32(m, a4 + 0x220u, rd32(m, a4 + 0x220u) + rd32(m, a4 + 0x22Cu));
    wr32(m, a4 + 0x224u, rd32(m, a4 + 0x224u) + rd32(m, a4 + 0x230u));
    wr32(m, a4 + 0x228u, rd32(m, a4 + 0x228u) + rd32(m, a4 + 0x234u));
    r->a[0] = a4 + 0x238u;
    push_long(m, r, 0x000477BEu); if (Gl_0307F8(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            W16(r->d[0], (uint16_t)r->d[1] & 0x3FFFu);
            w = (uint16_t)(rd16(m, a4 + 0x212u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x212u, w);
            if ((int16_t)w < 0) return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x218u) < 0) wr16(m, a4 + 0x218u, 1u);
    }
    r->d[3] = 0x002Au;
    if ((int16_t)rd16(m, a4 + 0x218u) >= 0 && boss_dec(m, a4 + 0x218u) >= 0) r->d[3] = 2u;
    r->a[0] = 0x000C1414u;
    r->d[0] = rd32(m, a4 + 0x220u) + 0x1600u; r->d[1] = rd32(m, a4 + 0x224u) + 0x600u; r->d[2] = rd32(m, a4 + 0x228u) - 0x1800u;
    push_long(m, r, 0x00047814u); if (Gl_029AB2(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x220u) + 0x1400u; r->d[1] = rd32(m, a4 + 0x224u) + 0x400u; r->d[2] = rd32(m, a4 + 0x228u) - 0x1000u;
    push_long(m, r, 0x00047832u); if (Gl_029AB2(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x220u) + 0x1200u; r->d[1] = rd32(m, a4 + 0x224u) + 0x200u; r->d[2] = rd32(m, a4 + 0x228u) - 0x0800u;
    push_long(m, r, 0x00047850u); if (Gl_029AB2(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x220u) - 0x2800u; r->d[1] = rd32(m, a4 + 0x224u); r->d[2] = rd32(m, a4 + 0x228u);
    r->a[0] = 0x000C1406u;
    push_long(m, r, 0x00047868u); if (Gl_029B14(m, r) < 0) return -1;
    wr8(m, a4 + 0x21Bu, (uint8_t)r->d[4]);
    W16(r->d[4], (uint16_t)(((uint16_t)r->d[4] & 0x00FFu) << 6));
    W16(r->d[0], (uint16_t)r->d[0] + rd16(m, 0x00035050u + 0x0Au + (uint32_t)(int16_t)(uint16_t)r->d[4]));
    wr16(m, a4 + 0x21Cu, (uint16_t)r->d[0]); wr16(m, a4 + 0x21Eu, (uint16_t)r->d[1]);
    W16(r->d[2], rd16(m, a4 + 0x212u));
    if ((int16_t)(uint16_t)r->d[2] < 0) { r->a[7] += 4u; return 0; }
    r->a[0] = a4 + 0x238u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x21Cu);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x21Eu);
    r->d[2] = (((r->d[2] << 16) | (r->d[2] >> 16)) & 0xFFFF0000u) | 2u;
    W16(r->d[3], 4u);
    B8(r->d[4], rd8(m, a4 + 0x21Bu));
    r->d[5] = rd32(m, a4 + 0x220u); r->d[6] = rd32(m, a4 + 0x224u); r->d[7] = rd32(m, a4 + 0x228u);
    push_long(m, r, 0x000478ACu); if (Gl_030446(m, r) < 0) return -1;
    r->a[7] += 4u;
    return 0;
}

static int sGl_04745C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    if ((int16_t)rd16(m, a4 + 0x1BEu) <= (int16_t)0xFF20u) {
        wr16(m, a4 + 0x1B0u, 0u);
        r->a[7] += 4u;
        return 0;
    }

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x1DCu));
    r->d[1] = set_word(r->d[1], 0x0400u);
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | 0xC0u;
    push_long(m, r, 0x00047476u);
    if (Gl_03A982(m, r) < 0) return -1;
    wr16(m, a4 + 0x1DCu, (uint16_t)r->d[0]);

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x1DCu);
    r->d[1] = set_word(r->d[1], 0x0180u);
    push_long(m, r, 0x00047488u);
    if (Gl_04B638(m, r) < 0) return -1;
    int32_t dx = (int32_t)(r->d[0] - rd32(m, a4 + 0x1CCu)) >> 4;
    int32_t dy = (int32_t)(r->d[1] - rd32(m, a4 + 0x1D0u)) >> 4;
    wr32(m, a4 + 0x1CCu, rd32(m, a4 + 0x1CCu) + (uint32_t)dx);
    wr32(m, a4 + 0x1D0u, rd32(m, a4 + 0x1D0u) + (uint32_t)dy);

    wr32(m, a4 + 0x1C0u, rd32(m, a4 + 0x1C0u) + rd32(m, a4 + 0x1CCu));
    wr32(m, a4 + 0x1C4u, rd32(m, a4 + 0x1C4u) + rd32(m, a4 + 0x1D0u));
    wr32(m, a4 + 0x1C8u, rd32(m, a4 + 0x1C8u) + rd32(m, a4 + 0x1D4u));
    if ((int16_t)rd16(m, a4 + 0x1B2u) >= 0) {
        if (rd32(m, a4 + 0x1C8u) == 0u) return -1;
        r->a[0] = a4 + 0x1D8u;
        push_long(m, r, 0x00047264u);
        if (Gl_0307F8(m, r) < 0) return -1;
        if ((uint16_t)r->d[1] != 0u) {
            if (rd8(m, a4 + 0x6Fu) == 0u) {
                W16(r->d[0], (uint16_t)r->d[1] & 0x3FFFu);
                w = (uint16_t)(rd16(m, a4 + 0x1B2u) - (uint16_t)r->d[0]);
                wr16(m, a4 + 0x1B2u, w);
                if ((int16_t)w < 0) return -1;
            }
            if ((int16_t)rd16(m, a4 + 0x1B8u) < 0) wr16(m, a4 + 0x1B8u, 1u);
        }
    }
    r->d[3] = rd32(m, a4 + 0x1C8u) == 0u ? 0x002Au : 0x0030u;
    if ((int16_t)rd16(m, a4 + 0x1B8u) >= 0 && boss_dec(m, a4 + 0x1B8u) >= 0) r->d[3] = 2u;
    r->a[0] = 0x000C1438u;
    r->d[0] = rd32(m, a4 + 0x1C0u); r->d[1] = rd32(m, a4 + 0x1C4u); r->d[2] = rd32(m, a4 + 0x1C8u);
    if (r->d[2] == 0u) { push_long(m, r, 0x000472B6u); if (Gl_02D904(m, r) < 0) return -1; }
    else { push_long(m, r, 0x000472BEu); if (Gl_029AB2(m, r) < 0) return -1; }
    r->a[0] = 0x000C1426u;
    r->d[5] = rd8(m, a4 + 0x1BAu) == 0u ? 0u : 1u;
    r->d[0] = rd32(m, a4 + 0x1C0u); r->d[1] = rd32(m, a4 + 0x1C4u); r->d[2] = rd32(m, a4 + 0x1C8u);
    if (r->d[2] == 0u) { push_long(m, r, 0x000472E0u); if (Gl_02DB44(m, r) < 0) return -1; }
    else { r->d[2] += 0x100u; push_long(m, r, 0x000472EEu); if (Gl_029BD8(m, r) < 0) return -1; }
    wr16(m, a4 + 0x1BCu, (uint16_t)r->d[0]); wr16(m, a4 + 0x1BEu, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x1BBu, (uint8_t)r->d[4]);
    W16(r->d[2], rd16(m, a4 + 0x1B2u));
    if ((int16_t)(uint16_t)r->d[2] < 0) { r->a[7] += 4u; return 0; }
    r->a[0] = a4 + 0x1D8u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1BCu);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1BEu);
    r->d[5] = rd32(m, a4 + 0x1C0u); r->d[6] = rd32(m, a4 + 0x1C4u); r->d[7] = rd32(m, a4 + 0x1C8u);
    if (r->d[7] == 0u) return Gl_0306E6(m, r);
    r->d[2] = (((r->d[2] << 16) | (r->d[2] >> 16)) & 0xFFFF0000u) | 2u;
    W16(r->d[3], 6u);
    B8(r->d[4], rd8(m, a4 + 0x1BBu));
    return Gl_030446(m, r);
}

static int sGl_047A70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0xB4u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xB8u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xBCu);
    wr32(m, a4 + 0x9Cu, r->d[0]); wr32(m, a4 + 0xA0u, r->d[1]); wr32(m, a4 + 0xA4u, r->d[2]);
    r->d[3] = (r->d[2] == 0u) ? 0x002Au : 0x0030u;
    r->a[0] = 0x000C13DAu;
    r->d[5] = 0u;
    if ((int16_t)rd16(m, a4 + 0x92u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0x98u) >= 0 && boss_dec(m, a4 + 0x98u) >= 0) r->d[3] = 2u;
    } else {
        r->d[5] = 1u;
        if (rd16(m, a4 + 0x3Au) == 0u) r->d[3] = 2u;
    }
    r->d[0] = rd32(m, a4 + 0x9Cu) + 0x2000u;
    r->d[1] = rd32(m, a4 + 0xA0u);
    r->d[2] = rd32(m, a4 + 0xA4u);
    if (r->d[2] == 0u) return Gl_02DB44(m, r);
    return Gl_029BD8(m, r);
}

static int sGl_047C96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0xE4u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xE8u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xECu);
    wr32(m, a4 + 0xCCu, r->d[0]); wr32(m, a4 + 0xD0u, r->d[1]); wr32(m, a4 + 0xD4u, r->d[2]);
    r->d[3] = (r->d[2] == 0u) ? 0x002Au : 0x0030u;
    r->a[0] = 0x000C13E6u;
    r->d[5] = 0u;
    if ((int16_t)rd16(m, a4 + 0xC2u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0xC8u) >= 0 && boss_dec(m, a4 + 0xC8u) >= 0) r->d[3] = 2u;
    } else {
        r->d[5] = 1u;
        if (rd16(m, a4 + 0x3Au) == 0u) r->d[3] = 2u;
    }
    r->d[0] = rd32(m, a4 + 0xCCu) - 0x2000u;
    r->d[1] = rd32(m, a4 + 0xD0u);
    r->d[2] = rd32(m, a4 + 0xD4u);
    if (r->d[2] == 0u) return Gl_02DB44(m, r);
    return Gl_029BD8(m, r);
}

static int boss_finish_43bdc(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t height, cb;

    push_long(m, r, 0x000444DAu);
    cb = rd32(m, a4 + 0x7Cu);
    if (cb == 0x0004454Cu) {
        r->d[0] = rd32(m, a4 + 0x18u); r->d[1] = rd32(m, a4 + 0x1Cu);
        r->d[0] -= (uint32_t)((int32_t)r->d[0] >> 4);
        r->d[1] -= (uint32_t)((int32_t)r->d[1] >> 4);
        wr32(m, a4 + 0x18u, r->d[0]); wr32(m, a4 + 0x1Cu, r->d[1]);
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);
        r->a[7] += 4u;
    } else if (cb == 0x00044580u) {
        if (Gl_044580(m, r) < 0) return -1;
    } else {
        return -1;
    }

    if (rd32(m, a4 + 0x10u) == 0u) return -1;

    r->a[0] = a4 + 0x3Cu;
    push_long(m, r, 0x000446AEu);
    if (Gl_0307F8(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            uint16_t damage = (uint16_t)r->d[1] & 0x3FFFu;
            W16(r->d[0], damage);
            int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - damage);
            wr16(m, a4 + 0x36u, hp < 0x7BB ? 0x7BBu : (uint16_t)hp);
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
    }

    push_long(m, r, 0x000446EAu);
    if (sGl_03A8EA(m, r) < 0) return -1;
    wr32(m, a4 + 0x74u, r->a[1]);
    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u));
    height = rd32(m, a4 + 0x10u);
    r->d[3] = 0x30u;
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0 && boss_dec(m, a4 + 0x3Au) >= 0) r->d[3] = 2u;

    for (unsigned side = 0; side < 2u; ++side) {
        W16(r->d[5], (int16_t)rd16(m, a4 + 0x36u) < 0 ? 1u : 0u);
        r->d[0] = rd32(m, a4 + 8u); r->d[1] = rd32(m, a4 + 12u);
        r->a[0] = side == 0u ? 0x0C13B6u : 0x0C13C2u;
        r->d[2] = height;
        push_long(m, r, side == 0u ? 0x04472Cu : 0x044748u);
        if (Gl_029BD8(m, r) < 0) return -1;
    }
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]); wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);
    if ((int16_t)rd16(m, a4 + 0x36u) >= 0) {
        B8(r->d[4], rd8(m, a4 + 0x44u));
        W16(r->d[2], 6u);
        push_long(m, r, 0x000447E2u);
        if (Gl_03058A(m, r) < 0) return -1;
    }

    if (rd16(m, a4 + 0x0F0u) != 0u) return -1;
    if (rd16(m, a4 + 0x138u) != 0u) {
        uint32_t fn = rd32(m, a4 + 0x13Cu);
        push_long(m, r, 0x000447FAu);
        if (fn == 0x00046852u) {
            wr8(m, a4 + 0x174u, 0xFFu);
            r->d[0] = rd32(m, a4 + 0x18u) + 0x180u; r->d[1] = rd32(m, a4 + 0x1Cu); r->d[2] = rd32(m, a4 + 0x20u);
            wr32(m, a4 + 0x154u, r->d[0]); wr32(m, a4 + 0x158u, r->d[1]); wr32(m, a4 + 0x15Cu, r->d[2]);
            wr32(m, a4 + 0x13Cu, 0x00046876u);
            wr16(m, a4 + 0x170u, 0x0034u);
            if (sGl_046876(m, r) < 0) return -1;
        } else if (fn == 0x00046876u) {
            if (sGl_046876(m, r) < 0) return -1;
        } else if (fn == 0x0004688Cu) {
            if (Gl_04688C(m, r) < 0) return -1;
        } else return -1;
    }
    if (rd16(m, a4 + 0x180u) != 0u) return -1;
    if (rd16(m, a4 + 0x1B0u) != 0u) {
        uint32_t fn = rd32(m, a4 + 0x1B4u);
        push_long(m, r, 0x00044812u);
        if (fn == 0x00047422u) {
            wr8(m, a4 + 0x23Fu, 0xFFu);
            r->d[0] = rd32(m, a4 + 0x18u) + 0x180u; r->d[1] = rd32(m, a4 + 0x1Cu); r->d[2] = rd32(m, a4 + 0x20u);
            wr32(m, a4 + 0x1CCu, r->d[0]); wr32(m, a4 + 0x1D0u, r->d[1]); wr32(m, a4 + 0x1D4u, r->d[2]);
            wr32(m, a4 + 0x1B4u, 0x00047446u);
            wr16(m, a4 + 0x1DCu, 0x0034u);
            if (sGl_047446(m, r) < 0) return -1;
        } else if (fn == 0x00047446u) {
            if (sGl_047446(m, r) < 0) return -1;
        } else if (fn == 0x0004745Cu) {
            if (sGl_04745C(m, r) < 0) return -1;
        } else return -1;
    }
    if (rd16(m, a4 + 0x1E0u) != 0u) return -1;
    if (rd16(m, a4 + 0x210u) != 0u) {
        uint32_t fn = rd32(m, a4 + 0x214u);
        push_long(m, r, 0x0004482Au);
        if (fn == 0x00047936u) {
            r->a[0] = a4 + 0x238u;
            push_long(m, r, 0x00047940u);
            if (Gl_030884(m, r) < 0) return -1;
            wr16(m, a4 + 0x212u, 0xFFFFu);
            r->d[0] = rd32(m, a4 + 0x18u) + 0x180u; r->d[1] = rd32(m, a4 + 0x1Cu); r->d[2] = rd32(m, a4 + 0x20u);
            wr32(m, a4 + 0x22Cu, r->d[0]); wr32(m, a4 + 0x230u, r->d[1]); wr32(m, a4 + 0x234u, r->d[2]);
            wr32(m, a4 + 0x214u, 0x00047966u);
            wr16(m, a4 + 0x23Cu, 0x0030u);
            if (sGl_047966(m, r) < 0) return -1;
        } else if (fn == 0x00047966u) {
            if (sGl_047966(m, r) < 0) return -1;
        } else return -1;
    }

    push_long(m, r, 0x00044830u); if (sGl_047A70(m, r) < 0) return -1;
    push_long(m, r, 0x00044836u); if (sGl_047C96(m, r) < 0) return -1;

    if (rd16(m, a4 + 0x2C0u) != 0u) return -1;
    if (rd16(m, a4 + 0x240u) != 0u) { push_long(m, r, 0x00044852u); if (Gl_0453E0(m, r) < 0) return -1; }
    if (rd16(m, a4 + 0x260u) != 0u) { push_long(m, r, 0x00044860u); if (Gl_045542(m, r) < 0) return -1; }
    if (rd16(m, a4 + 0x280u) != 0u) { push_long(m, r, 0x0004486Eu); if (Gl_04569A(m, r) < 0) return -1; }
    if (rd16(m, a4 + 0x2A0u) != 0u) { push_long(m, r, 0x0004487Cu); if (Gl_0457F2(m, r) < 0) return -1; }
    r->a[7] += 4u;
    return 0;
}

int Gl_043BDC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (boss_dec(m, a4 + 0x62u) >= 0) {                /* 0x043BDC subq.w #$1,$62(a4) ; 0x043BE0 bpl.w $444d4 */
        return boss_finish_43bdc(m, r);
    }

    wr32(m, a4 + 0x04u, 0x00043BF2u);                   /* 0x043BE4 move.l #$43bf2,$4(a4) */
    wr16(m, a4 + 0x62u, 0x0010u);                       /* 0x043BEC move.w #$10,$62(a4) */
    boss_dec(m, a4 + 0x62u);                            /* 0x043BF2 subq.w #$1,$62(a4) ; 0x043BF6 bmi */
    push_long(m, r, 0x00043BFCu);                       /* 0x043BF8 jsr $4589a(pc) */
    if (Gl_04589A(m, r) < 0) return -1;
    return boss_finish_43bdc(m, r);                     /* 0x043BFC bra.w $444d4 */
}
