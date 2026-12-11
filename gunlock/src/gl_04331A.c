/* ROM 0x04331A: stage-3 boss descent/approach countdown; scrolls Y by A5-0x294C while $62(A4) >= 0, then switches to velocity mode 0x044560 and state 0x04334C, finishing through 0x0444D4. */
#include "gl_auto.h"

#define W16(reg, v) do { (reg) = ((reg) & 0xFFFF0000u) | (uint16_t)(v); } while (0)
#define B8(reg, v)  do { (reg) = ((reg) & 0xFFFFFF00u) | (uint8_t)(v); } while (0)

static int16_t boss_dec(const f3mem_t *m, uint32_t addr)
{
    uint16_t value = (uint16_t)(rd16(m, addr) - 1u);
    wr16(m, addr, value);
    return (int16_t)value;
}

static int sGl_025676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0002567Au);
    if (Gl_0256AA(m, r) < 0) return -1;
    return Gl_025930(m, r);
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

/* ROM 0x0464F4: limb 0x138 tick. */
static int sGl_0464F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    if (rd8(m, a4 + 0x174u) != 0u) return -1;
    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0x160u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0x164u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0x168u);
    wr32(m, a4 + 0x148u, r->d[0]); wr32(m, a4 + 0x14Cu, r->d[1]); wr32(m, a4 + 0x150u, r->d[2]);
    if (rd32(m, a4 + 0x150u) == 0u) return -1;
    r->a[0] = a4 + 0x16Cu;
    push_long(m, r, 0x00046614u); if (Gl_0307F8(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            W16(r->d[0], (uint16_t)r->d[1] & 0x3FFFu);
            w = (uint16_t)(rd16(m, a4 + 0x13Au) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x13Au, w);
            if ((int16_t)w < 0) return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x140u) < 0) wr16(m, a4 + 0x140u, 1u);
    }
    r->a[0] = 0x000C144Au;
    r->d[3] = 0x0030u;
    if ((int16_t)rd16(m, a4 + 0x140u) >= 0 && boss_dec(m, a4 + 0x140u) >= 0) r->d[3] = 2u;
    r->d[5] = rd8(m, a4 + 0x142u) == 0u ? 0u : 1u;
    r->d[2] = rd32(m, a4 + 0x150u);
    r->d[0] = rd32(m, a4 + 0x148u); r->d[1] = rd32(m, a4 + 0x14Cu);
    push_long(m, r, 0x0004667Eu); if (Gl_029BD8(m, r) < 0) return -1;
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

/* ROM 0x046B56: limb 0x180 tick (when $20F(A4) == 0). */
static int sGl_046B56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    if (rd8(m, a4 + 0x20Fu) != 0u) {
        r->d[0] = rd32(m, a4 + 0x19Cu);
        r->d[1] = rd32(m, a4 + 0x1A0u);
        r->d[2] = rd32(m, a4 + 0x1A4u);
        wr32(m, a4 + 0x190u, rd32(m, a4 + 0x190u) + r->d[0]);
        wr32(m, a4 + 0x194u, rd32(m, a4 + 0x194u) + r->d[1]);
        wr32(m, a4 + 0x198u, rd32(m, a4 + 0x198u) + r->d[2]);
    } else {
        r->d[0] = rd32(m, a4 + 0x08u) + 0xFFFFBC00u;
        r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0x2D0u);
        r->d[2] = rd32(m, a4 + 0x10u) + 0xFFFFE000u;
        wr32(m, a4 + 0x190u, r->d[0]);
        wr32(m, a4 + 0x194u, r->d[1]);
        wr32(m, a4 + 0x198u, r->d[2]);
    }
    if ((int16_t)rd16(m, a4 + 0x182u) >= 0) {
        if (rd32(m, a4 + 0x198u) == 0u) return -1;
        r->a[0] = a4 + 0x1A8u;
        push_long(m, r, 0x00046C7Au); if (Gl_0307F8(m, r) < 0) return -1;
        if ((uint16_t)r->d[1] != 0u) {
            if (rd8(m, a4 + 0x6Fu) == 0u) {
                W16(r->d[0], (uint16_t)r->d[1] & 0x3FFFu);
                w = (uint16_t)(rd16(m, a4 + 0x182u) - (uint16_t)r->d[0]);
                wr16(m, a4 + 0x182u, w);
                if ((int16_t)w < 0) return -1;
            }
            if ((int16_t)rd16(m, a4 + 0x188u) < 0) wr16(m, a4 + 0x188u, 1u);
        }
    }
    r->d[3] = rd32(m, a4 + 0x198u) != 0u ? 0x30u : 0x2Au;
    if ((int16_t)rd16(m, a4 + 0x188u) >= 0 && boss_dec(m, a4 + 0x188u) >= 0) r->d[3] = 2u;
    r->a[0] = 0x000C1432u;
    r->d[0] = rd32(m, a4 + 0x190u); r->d[1] = rd32(m, a4 + 0x194u); r->d[2] = rd32(m, a4 + 0x198u);
    if (r->d[2] == 0u) {
        push_long(m, r, 0x00046CCCu); if (Gl_02D904(m, r) < 0) return -1;
    } else {
        push_long(m, r, 0x00046CD4u); if (Gl_029AB2(m, r) < 0) return -1;
    }
    r->a[0] = 0x000C141Au;
    r->d[5] = rd8(m, a4 + 0x18Au) != 0u ? 1u : 0u;
    r->d[0] = rd32(m, a4 + 0x190u); r->d[1] = rd32(m, a4 + 0x194u); r->d[2] = rd32(m, a4 + 0x198u);
    if (r->d[2] == 0u) {
        push_long(m, r, 0x00046CF6u); if (Gl_02DB44(m, r) < 0) return -1;
    } else {
        r->d[2] += 0x100u;
        push_long(m, r, 0x00046D04u); if (Gl_029BD8(m, r) < 0) return -1;
    }
    wr16(m, a4 + 0x18Cu, (uint16_t)r->d[0]); wr16(m, a4 + 0x18Eu, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x18Bu, (uint8_t)r->d[4]);
    if ((int16_t)rd16(m, a4 + 0x182u) < 0) { r->a[7] += 4u; return 0; }
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x182u));
    r->a[0] = a4 + 0x01A8u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x18Cu);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x18Eu);
    r->d[5] = rd32(m, a4 + 0x190u); r->d[6] = rd32(m, a4 + 0x194u); r->d[7] = rd32(m, a4 + 0x198u);
    if (r->d[7] == 0u) return Gl_0306E6(m, r);
    r->d[2] = (((r->d[2] << 16) | (r->d[2] >> 16)) & 0xFFFF0000u) | 2u;
    W16(r->d[3], 6u);
    B8(r->d[4], rd8(m, a4 + 0x18Bu));
    return Gl_030446(m, r);
}

/* ROM 0x047140: limb 0x1B0 tick (when $23F(A4) == 0). */
static int sGl_047140(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    if (rd8(m, a4 + 0x23Fu) != 0u) {
        r->d[0] = rd32(m, a4 + 0x1CCu);
        r->d[1] = rd32(m, a4 + 0x1D0u);
        r->d[2] = rd32(m, a4 + 0x1D4u);
        wr32(m, a4 + 0x1C0u, rd32(m, a4 + 0x1C0u) + r->d[0]);
        wr32(m, a4 + 0x1C4u, rd32(m, a4 + 0x1C4u) + r->d[1]);
        wr32(m, a4 + 0x1C8u, rd32(m, a4 + 0x1C8u) + r->d[2]);
    } else {
        r->d[0] = rd32(m, a4 + 0x08u) + 0x00004400u;
        r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0x2D4u);
        r->d[2] = rd32(m, a4 + 0x10u) + 0xFFFFE000u;
        wr32(m, a4 + 0x1C0u, r->d[0]);
        wr32(m, a4 + 0x1C4u, r->d[1]);
        wr32(m, a4 + 0x1C8u, r->d[2]);
    }
    if ((int16_t)rd16(m, a4 + 0x1B2u) >= 0) {
        if (rd32(m, a4 + 0x1C8u) == 0u) return -1;
        r->a[0] = a4 + 0x1D8u;
        push_long(m, r, 0x00047264u); if (Gl_0307F8(m, r) < 0) return -1;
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
    r->d[3] = rd32(m, a4 + 0x1C8u) != 0u ? 0x30u : 0x2Au;
    if ((int16_t)rd16(m, a4 + 0x1B8u) >= 0 && boss_dec(m, a4 + 0x1B8u) >= 0) r->d[3] = 2u;
    r->a[0] = 0x000C1438u;
    r->d[0] = rd32(m, a4 + 0x1C0u); r->d[1] = rd32(m, a4 + 0x1C4u); r->d[2] = rd32(m, a4 + 0x1C8u);
    if (r->d[2] == 0u) {
        push_long(m, r, 0x000472B6u); if (Gl_02D904(m, r) < 0) return -1;
    } else {
        push_long(m, r, 0x000472BEu); if (Gl_029AB2(m, r) < 0) return -1;
    }
    r->a[0] = 0x000C1426u;
    r->d[5] = rd8(m, a4 + 0x1BAu) != 0u ? 1u : 0u;
    r->d[0] = rd32(m, a4 + 0x1C0u); r->d[1] = rd32(m, a4 + 0x1C4u); r->d[2] = rd32(m, a4 + 0x1C8u);
    if (r->d[2] == 0u) {
        push_long(m, r, 0x000472E0u); if (Gl_02DB44(m, r) < 0) return -1;
    } else {
        r->d[2] += 0x100u;
        push_long(m, r, 0x000472EEu); if (Gl_029BD8(m, r) < 0) return -1;
    }
    wr16(m, a4 + 0x1BCu, (uint16_t)r->d[0]); wr16(m, a4 + 0x1BEu, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x1BBu, (uint8_t)r->d[4]);
    if ((int16_t)rd16(m, a4 + 0x1B2u) < 0) { r->a[7] += 4u; return 0; }
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x1B2u));
    r->a[0] = a4 + 0x01D8u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1BCu);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1BEu);
    r->d[5] = rd32(m, a4 + 0x1C0u); r->d[6] = rd32(m, a4 + 0x1C4u); r->d[7] = rd32(m, a4 + 0x1C8u);
    if (r->d[7] == 0u) return Gl_0306E6(m, r);
    r->d[2] = (((r->d[2] << 16) | (r->d[2] >> 16)) & 0xFFFF0000u) | 2u;
    W16(r->d[3], 6u);
    B8(r->d[4], rd8(m, a4 + 0x1BBu));
    return Gl_030446(m, r);
}

/* ROM 0x0474E8: limb 0x1E0 tick. */
static int sGl_0474E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    if (rd8(m, a4 + 0x20Eu) != 0u) return -1;
    r->d[0] = rd32(m, a4 + 0x08u) - 0x2800u; r->d[1] = rd32(m, a4 + 0x0Cu); r->d[2] = rd32(m, a4 + 0x10u) + 0x100u;
    wr32(m, a4 + 0x1F0u, r->d[0]); wr32(m, a4 + 0x1F4u, r->d[1]); wr32(m, a4 + 0x1F8u, r->d[2]);
    r->a[0] = a4 + 0x208u;
    push_long(m, r, 0x00047542u); if (Gl_0307F8(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            W16(r->d[0], (uint16_t)r->d[1] & 0x3FFFu);
            w = (uint16_t)(rd16(m, a4 + 0x1E2u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x1E2u, w);
            if ((int16_t)w < 0) return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x1E8u) < 0) wr16(m, a4 + 0x1E8u, 1u);
    }
    r->d[3] = 0x002Au;
    if ((int16_t)rd16(m, a4 + 0x1E8u) >= 0 && boss_dec(m, a4 + 0x1E8u) >= 0) r->d[3] = 2u;
    r->a[0] = 0x000C1400u;
    r->d[0] = rd32(m, a4 + 0x1F0u) - 0x1600u; r->d[1] = rd32(m, a4 + 0x1F4u) + 0x600u; r->d[2] = rd32(m, a4 + 0x1F8u) - 0x1800u;
    push_long(m, r, 0x00047598u); if (Gl_029AB2(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x1F0u) - 0x1400u; r->d[1] = rd32(m, a4 + 0x1F4u) + 0x400u; r->d[2] = rd32(m, a4 + 0x1F8u) - 0x1000u;
    push_long(m, r, 0x000475B6u); if (Gl_029AB2(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x1F0u) - 0x1200u; r->d[1] = rd32(m, a4 + 0x1F4u) + 0x200u; r->d[2] = rd32(m, a4 + 0x1F8u) - 0x0800u;
    push_long(m, r, 0x000475D4u); if (Gl_029AB2(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x1F0u) + 0x2800u; r->d[1] = rd32(m, a4 + 0x1F4u); r->d[2] = rd32(m, a4 + 0x1F8u);
    r->a[0] = 0x000C13F2u;
    push_long(m, r, 0x000475ECu); if (Gl_029B14(m, r) < 0) return -1;
    wr8(m, a4 + 0x1EBu, (uint8_t)r->d[4]);
    W16(r->d[4], (uint16_t)(((uint16_t)r->d[4] & 0x00FFu) << 6));
    W16(r->d[0], (uint16_t)r->d[0] - rd16(m, 0x00035050u + 0x0Au + (uint32_t)(int16_t)(uint16_t)r->d[4]));
    wr16(m, a4 + 0x1ECu, (uint16_t)r->d[0]); wr16(m, a4 + 0x1EEu, (uint16_t)r->d[1]);
    W16(r->d[2], rd16(m, a4 + 0x1E2u));
    if ((int16_t)(uint16_t)r->d[2] < 0) { r->a[7] += 4u; return 0; }
    r->a[0] = a4 + 0x208u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1ECu);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1EEu);
    r->d[2] = (((r->d[2] << 16) | (r->d[2] >> 16)) & 0xFFFF0000u) | 2u;
    W16(r->d[3], 4u);
    B8(r->d[4], rd8(m, a4 + 0x1EBu));
    r->d[5] = rd32(m, a4 + 0x1F0u); r->d[6] = rd32(m, a4 + 0x1F4u); r->d[7] = rd32(m, a4 + 0x1F8u);
    push_long(m, r, 0x00047630u); if (Gl_030446(m, r) < 0) return -1;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x047764: limb 0x210 tick. */
static int sGl_047764(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    if (rd8(m, a4 + 0x23Eu) != 0u) return -1;
    r->d[0] = rd32(m, a4 + 0x08u) + 0x2800u; r->d[1] = rd32(m, a4 + 0x0Cu); r->d[2] = rd32(m, a4 + 0x10u) + 0x100u;
    wr32(m, a4 + 0x220u, r->d[0]); wr32(m, a4 + 0x224u, r->d[1]); wr32(m, a4 + 0x228u, r->d[2]);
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

/* ROM 0x047A70: claw 0x90 tick (airborne path). */
static int sGl_047A70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0xB4u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xB8u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xBCu);
    wr32(m, a4 + 0x9Cu, r->d[0]); wr32(m, a4 + 0xA0u, r->d[1]); wr32(m, a4 + 0xA4u, r->d[2]);
    if (rd32(m, a4 + 0xA4u) == 0u) return -1;
    r->d[3] = 0x0030u; r->a[0] = 0x000C13DAu; r->d[5] = 0u;
    if ((int16_t)rd16(m, a4 + 0x92u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0x98u) >= 0 && boss_dec(m, a4 + 0x98u) >= 0) r->d[3] = 2u;
    } else {
        r->d[5] = 1u;
        if (rd16(m, a4 + 0x3Au) == 0u) r->d[3] = 2u;
    }
    r->d[0] = rd32(m, a4 + 0x9Cu) + 0x2000u; r->d[1] = rd32(m, a4 + 0xA0u); r->d[2] = rd32(m, a4 + 0xA4u);
    return Gl_029BD8(m, r);
}

/* ROM 0x047C96: claw 0xC0 tick (airborne path). */
static int sGl_047C96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0xE4u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xE8u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xECu);
    wr32(m, a4 + 0xCCu, r->d[0]); wr32(m, a4 + 0xD0u, r->d[1]); wr32(m, a4 + 0xD4u, r->d[2]);
    if (rd32(m, a4 + 0xD4u) == 0u) return -1;
    r->d[3] = 0x0030u; r->a[0] = 0x000C13E6u; r->d[5] = 0u;
    if ((int16_t)rd16(m, a4 + 0xC2u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0xC8u) >= 0 && boss_dec(m, a4 + 0xC8u) >= 0) r->d[3] = 2u;
    } else {
        r->d[5] = 1u;
        if (rd16(m, a4 + 0x3Au) == 0u) r->d[3] = 2u;
    }
    r->d[0] = rd32(m, a4 + 0xCCu) - 0x2000u; r->d[1] = rd32(m, a4 + 0xD0u); r->d[2] = rd32(m, a4 + 0xD4u);
    return Gl_029BD8(m, r);
}

/* ROM 0x0B55EA: copy a length-prefixed packet into the sound DPRAM ring. */
static void queue_packet(const f3mem_t *m, f3regs_t *r, uint16_t header,
                         const uint8_t *payload, uint32_t ret)
{
    const uint32_t packet = r->a[5] + 0x7122u;
    const unsigned length = header >> 8;
    wr16(m, packet, header);
    for (unsigned i = 2; i < length; ++i)
        wr8(m, packet + i, payload[i - 2u]);
    push_long(m, r, ret);
    uint16_t cursor = (uint16_t)r->d[1];
    for (unsigned i = 0; i < length; ++i) {
        wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)cursor, rd8(m, packet + i));
        cursor = (cursor + 1u) & 0x03FFu;
    }
    r->d[1] = set_word(r->d[1], cursor);
    r->a[7] += 4u;
}

/* ROM 0x0B574E: start a sound on the descriptor's channel. */
static void start_channel(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t descriptor = r->a[0];
    const uint8_t channel = rd8(m, descriptor);
    const uint8_t slot = rd8(m, descriptor + 2u);
    uint16_t index = (uint16_t)((channel - 1u) * 8u);
    index = (index & 0xFF00u) | (uint8_t)(index + slot);
    const uint32_t cache = r->a[5] + 0x7075u + (uint32_t)(int32_t)(int16_t)index;
    push_long(m, r, cache);
    const uint8_t previous = rd8(m, cache);
    if (previous != 0u) {
        const uint8_t stop[] = {channel, slot, previous};
        queue_packet(m, r, 0x058Fu, stop, 0x0B577Eu);
    }
    const uint8_t start[] = {channel, slot, rd8(m, descriptor + 3u), rd8(m, descriptor + 4u)};
    queue_packet(m, r, 0x068Du, start, 0x0B5798u);
    const uint8_t level = rd8(m, descriptor + 5u);
    const uint8_t volume[] = {channel, slot, level, rd8(m, descriptor + 1u)};
    queue_packet(m, r, 0x068Eu, volume, 0x0B57B2u);
    wr8(m, rd32(m, r->a[7]), level);
    r->a[7] += 8u;
}

/* ROM 0x0B562A: queue sound command word at SP+4 into DPRAM ring. */
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t svd0 = r->d[0], svd1 = r->d[1], svd2 = r->d[2];
    uint32_t sva0 = r->a[0], sva1 = r->a[1], sva2 = r->a[2];
    int16_t cmd, max_cmd;
    uint32_t a0, a1;
    uint16_t d1;
    uint8_t op;
    int16_t off;

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0) {
        if (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u) {
            r->a[7] += 4u;
            return 0;
        }
    }
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
        r->a[7] += 4u;
        return 0;
    }
    wr32(m, sp - 24u, svd0); wr32(m, sp - 20u, svd1); wr32(m, sp - 16u, svd2);
    wr32(m, sp - 12u, sva0); wr32(m, sp - 8u, sva1); wr32(m, sp - 4u, sva2);
    r->a[7] = sp - 24u;
    if (rd8(m, a5 + 0x70A0u) != 0u) goto out;
    cmd = (int16_t)rd16(m, sp + 4u);
    if (cmd < 0) goto out;
    max_cmd = (int16_t)rd16(m, 0x000B5EB4u);
    if (cmd > max_cmd) goto out;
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
        start_channel(m, r);
    } else {
        return -1;
    }
    d1 = (uint16_t)r->d[1];
    wr16(m, a1 + 0x480u, (uint16_t)(d1 + d1));
out:
    r->d[0] = svd0; r->d[1] = svd1; r->d[2] = svd2;
    r->a[0] = sva0; r->a[1] = sva1; r->a[2] = sva2;
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x0453C2: weapon block 0x240 countdown tick. */
static int sGl_0453C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w = (uint16_t)(rd16(m, a4 + 0x242u) - 1u);
    wr16(m, a4 + 0x242u, w);
    if ((int16_t)w >= 0) {
        r->d[0] = rd32(m, a4 + 0x08u) - 0x1800u;
        r->d[1] = rd32(m, a4 + 0x0Cu) - 0x3200u;
        wr32(m, a4 + 0x24Cu, r->d[0]);
        wr32(m, a4 + 0x250u, r->d[1]);
        r->a[7] += 4u;
        return 0;
    }
    wr32(m, a4 + 0x248u, 0x000453E0u);
    wr16(m, a4 + 0x242u, 0u);
    push_word(m, r, 0x0031u);
    push_long(m, r, 0x000453DEu);
    if (sGl_0B562A(m, r) < 0) return -1;
    r->a[7] += 2u;
    return Gl_0453E0(m, r);
}

/* ROM 0x045524: weapon block 0x260 countdown tick. */
static int sGl_045524(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w = (uint16_t)(rd16(m, a4 + 0x262u) - 1u);
    wr16(m, a4 + 0x262u, w);
    if ((int16_t)w >= 0) {
        r->d[0] = rd32(m, a4 + 0x08u) + 0x1800u;
        r->d[1] = rd32(m, a4 + 0x0Cu) - 0x3200u;
        wr32(m, a4 + 0x26Cu, r->d[0]);
        wr32(m, a4 + 0x270u, r->d[1]);
        r->a[7] += 4u;
        return 0;
    }
    wr32(m, a4 + 0x268u, 0x00045542u);
    wr16(m, a4 + 0x262u, 0u);
    push_word(m, r, 0x0031u);
    push_long(m, r, 0x00045540u);
    if (sGl_0B562A(m, r) < 0) return -1;
    r->a[7] += 2u;
    return Gl_045542(m, r);
}

/* ROM 0x047110: limb 0x1B0 ramp + 0x047140 frame body. */
static int sGl_047110(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    if (boss_dec(m, a4 + 0x1DCu) >= 0) {
        int32_t d0 = (int32_t)(rd32(m, a4 + 0x2D4u) - 0x1000u) >> 3;
        wr32(m, a4 + 0x2D4u, rd32(m, a4 + 0x2D4u) - (uint32_t)d0);
        return sGl_047140(m, r);
    }
    wr32(m, a4 + 0x1B4u, 0x00047140u);
    wr8(m, a4 + 0x6Cu, (uint8_t)(rd8(m, a4 + 0x6Cu) & (uint8_t)~(1u << 7)));
    wr32(m, a4 + 0x2D4u, 0x00001000u);
    return sGl_047140(m, r);
}

/* ROM 0x045632: weapon block 0x280 init/tick. */
static int sGl_045632(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0w, w;

    if (rd8(m, a4 + 0x70u) == 0u) {
        r->d[0] = rd32(m, a4 + 0x08u) - 0x2800u;
        r->d[1] = rd32(m, a4 + 0x0Cu) + 0x0E00u;
        wr32(m, a4 + 0x28Cu, r->d[0]);
        wr32(m, a4 + 0x290u, r->d[1]);
        r->a[7] += 4u;
        return 0;
    }

    wr32(m, a4 + 0x288u, 0x0004567Cu);
    wr32(m, a4 + 0x298u, 0xFFFFFE10u);
    wr32(m, a4 + 0x29Cu, 0x00000380u);
    d0w = (uint16_t)(rd8(m, a5 - 0x7F08u) & 0x07u); /* wait: 04566E andi.w #3,d0 */
    d0w = (uint16_t)(0x20u - (d0w & 0x03u));
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a4 + 0x282u, d0w);

    w = (uint16_t)(rd16(m, a4 + 0x282u) - 1u);
    wr16(m, a4 + 0x282u, w);
    if ((int16_t)w >= 0) {
        r->d[0] = rd32(m, a4 + 0x08u) - 0x2800u;
        r->d[1] = rd32(m, a4 + 0x0Cu) + 0x0E00u;
        wr32(m, a4 + 0x28Cu, r->d[0]);
        wr32(m, a4 + 0x290u, r->d[1]);
        r->a[7] += 4u;
        return 0;
    }
    return -1;
}

/* ROM 0x04578A: weapon block 0x2A0 init/tick. */
static int sGl_04578A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0w, w;

    if (rd8(m, a4 + 0x70u) == 0u) {
        r->d[0] = rd32(m, a4 + 0x08u) + 0x2800u;
        r->d[1] = rd32(m, a4 + 0x0Cu) + 0x0E00u;
        wr32(m, a4 + 0x2ACu, r->d[0]);
        wr32(m, a4 + 0x2B0u, r->d[1]);
        r->a[7] += 4u;
        return 0;
    }

    wr32(m, a4 + 0x2A8u, 0x000457D4u);
    wr32(m, a4 + 0x2B8u, 0x000001F0u);
    wr32(m, a4 + 0x2BCu, 0x00000380u);
    d0w = (uint16_t)(0x20u - (rd8(m, a5 - 0x7F07u) & 0x07u));
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a4 + 0x2A2u, d0w);

    w = (uint16_t)(rd16(m, a4 + 0x2A2u) - 1u);
    wr16(m, a4 + 0x2A2u, w);
    if ((int16_t)w >= 0) {
        r->d[0] = rd32(m, a4 + 0x08u) + 0x2800u;
        r->d[1] = rd32(m, a4 + 0x0Cu) + 0x0E00u;
        wr32(m, a4 + 0x2ACu, r->d[0]);
        wr32(m, a4 + 0x2B0u, r->d[1]);
        r->a[7] += 4u;
        return 0;
    }
    return -1;
}

static int boss_finish_4331a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t height;
    uint32_t vfn = rd32(m, a4 + 0x7Cu);

    /* 0x0444D4 jsr ([$7c,a4]) */
    push_long(m, r, 0x000444DAu);
    if (vfn == 0x00044560u) {
        uint32_t tx = rd32(m, a4 + 0x88u);
        uint32_t ty = rd32(m, a4 + 0x8Cu);
        r->d[2] = tx; r->d[3] = ty;
        r->d[0] = (uint32_t)((int32_t)(tx - rd32(m, a4 + 0x18u)) >> 3);
        r->d[1] = (uint32_t)((int32_t)(ty - rd32(m, a4 + 0x1Cu)) >> 3);
        wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);
        wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[1]);
        r->d[0] = rd32(m, a4 + 0x18u); r->d[1] = rd32(m, a4 + 0x1Cu);
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);
    } else {
        return -1;
    }
    r->a[7] += 4u;

    if (rd32(m, a4 + 0x10u) == 0u) return -1;

    r->a[0] = a4 + 0x3Cu;
    push_long(m, r, 0x000446AEu);
    if (Gl_0307F8(m, r) < 0) return -1;
    if (rd8(m, a4 + 0x3Eu) != 0u) r->a[1] = r->a[5] + 0x6248u;
    else if (rd8(m, a4 + 0x3Cu) != 0u) r->a[1] = r->a[5] + 0x5448u;
    if ((uint16_t)r->d[1] != 0u && rd8(m, a4 + 0x6Fu) == 0u) {
        uint16_t damage = (uint16_t)r->d[1] & 0x3FFFu;
        W16(r->d[0], damage);
        int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - damage);
        wr16(m, a4 + 0x36u, hp < 0x7BB ? 0x7BBu : (uint16_t)hp);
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

    if (rd16(m, a4 + 0x0F0u) != 0u) {
        uint32_t lfn = rd32(m, a4 + 0x0F4u);
        push_long(m, r, 0x000447EEu);
        if (lfn == 0x00045CF8u) { if (Gl_045CF8(m, r) < 0) return -1; }
        else return -1;
    }
    if (rd16(m, a4 + 0x138u) != 0u) {
        uint32_t lfn = rd32(m, a4 + 0x13Cu);
        push_long(m, r, 0x000447FAu);
        if (lfn == 0x000464F4u) { if (sGl_0464F4(m, r) < 0) return -1; }
        else return -1;
    }
    if (rd16(m, a4 + 0x180u) != 0u) {
        uint32_t lfn = rd32(m, a4 + 0x184u);
        push_long(m, r, 0x00044806u);
        if (lfn == 0x00046B56u) { if (sGl_046B56(m, r) < 0) return -1; }
        else if (lfn == 0x00046B26u) { if (Gl_046B26(m, r) < 0) return -1; }
        else if (lfn == 0x00046AE4u) { if (Gl_046AE4(m, r) < 0) return -1; }
        else return -1;
    }
    if (rd16(m, a4 + 0x1B0u) != 0u) {
        uint32_t lfn = rd32(m, a4 + 0x1B4u);
        push_long(m, r, 0x00044812u);
        if (lfn == 0x00047140u) { if (sGl_047140(m, r) < 0) return -1; }
        else if (lfn == 0x00047110u) { if (sGl_047110(m, r) < 0) return -1; }
        else if (lfn == 0x000470CEu) { if (Gl_0470CE(m, r) < 0) return -1; }
        else return -1;
    }
    if (rd16(m, a4 + 0x1E0u) != 0u) {
        uint32_t lfn = rd32(m, a4 + 0x1E4u);
        push_long(m, r, 0x0004481Eu);
        if (lfn == 0x000474E8u) { if (sGl_0474E8(m, r) < 0) return -1; }
        else return -1;
    }
    if (rd16(m, a4 + 0x210u) != 0u) {
        uint32_t lfn = rd32(m, a4 + 0x214u);
        push_long(m, r, 0x0004482Au);
        if (lfn == 0x00047764u) { if (sGl_047764(m, r) < 0) return -1; }
        else return -1;
    }
    if (rd32(m, a4 + 0x94u) != 0x00047A70u) return -1;
    push_long(m, r, 0x00044830u); if (sGl_047A70(m, r) < 0) return -1;
    if (rd32(m, a4 + 0xC4u) != 0x00047C96u) return -1;
    push_long(m, r, 0x00044836u); if (sGl_047C96(m, r) < 0) return -1;

    if (rd16(m, a4 + 0x2C0u) != 0u) return -1;
    if (rd16(m, a4 + 0x240u) != 0u) {
        uint32_t wfn = rd32(m, a4 + 0x248u);
        push_long(m, r, 0x00044852u);
        if (wfn == 0x0004536Eu) { if (Gl_04536E(m, r) < 0) return -1; }
        else if (wfn == 0x000453C2u) { if (sGl_0453C2(m, r) < 0) return -1; }
        else if (wfn == 0x000453E0u) { if (Gl_0453E0(m, r) < 0) return -1; }
        else return -1;
    }
    if (rd16(m, a4 + 0x260u) != 0u) {
        uint32_t wfn = rd32(m, a4 + 0x268u);
        push_long(m, r, 0x00044860u);
        if (wfn == 0x000454D0u) { if (Gl_0454D0(m, r) < 0) return -1; }
        else if (wfn == 0x00045524u) { if (sGl_045524(m, r) < 0) return -1; }
        else if (wfn == 0x00045542u) { if (Gl_045542(m, r) < 0) return -1; }
        else return -1;
    }
    if (rd16(m, a4 + 0x280u) != 0u) {
        uint32_t wfn = rd32(m, a4 + 0x288u);
        push_long(m, r, 0x0004486Eu);
        if (wfn == 0x00045632u) { if (sGl_045632(m, r) < 0) return -1; }
        else if (wfn == 0x0004567Cu) { if (Gl_04567C(m, r) < 0) return -1; }
        else if (wfn == 0x0004569Au) { if (Gl_04569A(m, r) < 0) return -1; }
        else return -1;
    }
    if (rd16(m, a4 + 0x2A0u) != 0u) {
        uint32_t wfn = rd32(m, a4 + 0x2A8u);
        push_long(m, r, 0x0004487Cu);
        if (wfn == 0x0004578Au) { if (sGl_04578A(m, r) < 0) return -1; }
        else if (wfn == 0x000457D4u) { if (Gl_0457D4(m, r) < 0) return -1; }
        else if (wfn == 0x000457F2u) { if (Gl_0457F2(m, r) < 0) return -1; }
        else return -1;
    }
    r->a[7] += 4u;
    return 0;
}

int Gl_04331A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    (void)sGl_025676;
    if (boss_dec(m, a4 + 0x62u) >= 0) {                /* 0x04331A..0x04331E */
        r->d[0] = rd32(m, a5 - 0x294Cu);                /* 0x043320 */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]); /* 0x043324 */
        return boss_finish_4331a(m, r);                 /* 0x043328 bra.w $444d4 */
    }
    /* 0x04332C..0x04334C (no capture reaches it yet, not counted) */
    wr32(m, a4 + 0x7Cu, 0x00044560u);
    wr32(m, a4 + 0x1Cu, 0x00000140u);
    wr32(m, a4 + 0x04u, 0x0004334Cu);
    wr32(m, a4 + 0x8Cu, 0x000000C0u);
    if ((int32_t)rd32(m, a4 + 0x0Cu) < 0x4800)
        return boss_finish_4331a(m, r);
    return -1;
}
