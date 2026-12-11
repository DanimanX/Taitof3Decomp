/* ROM 0x043368: stage-3 boss descent step; lower altitude A4+0x10 toward 0x2000 while drawing shadows via 0x04589A, then transition to 0x04341E and run shared boss finish 0x0444D4. */
#include "gl_auto.h"

#define W16(reg, v) do { (reg) = ((reg) & 0xFFFF0000u) | (uint16_t)(v); } while (0)
#define B8(reg, v)  do { (reg) = ((reg) & 0xFFFFFF00u) | (uint8_t)(v); } while (0)

static int16_t boss_dec(const f3mem_t *m, uint32_t addr)
{
    uint16_t value = (uint16_t)(rd16(m, addr) - 1u);
    wr16(m, addr, value);
    return (int16_t)value;
}

/* 0x0308A4 (no capture reaches it yet, not counted): set collision flags A5+0x464A / A5+0x544A for slots selected by D0.b. */
static void sGl_0308A4(const f3mem_t *m, f3regs_t *r, uint32_t rts_addr, uint32_t a1, uint16_t d2)
{
    uint16_t d1;

    push_long(m, r, rts_addr);
    for (d1 = 0u; d1 < d2; d1++) {
        r->d[1] = set_word(r->d[1], d1);
        if ((r->d[0] >> (d1 & 0x1Fu)) & 1u) {
            wr8(m, a1, 0xFFu);
        }
        a1 += 0x1C0u;
    }
    r->a[1] = a1;
    r->a[7] += 4u;
}

/* 0x030880 (no capture reaches it yet, not counted): release collision flags at A4+$3C/$3E. */
static void sGl_030880(const f3mem_t *m, f3regs_t *r, uint32_t rts_addr)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[4] + 0x3Cu;
    uint8_t b;

    push_long(m, r, rts_addr);
    r->a[0] = a0;
    r->d[2] = set_word(r->d[2], 8u);
    b = rd8(m, a0);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {
        sGl_0308A4(m, r, 0x00030892u, a5 + 0x464Au, 8u);
    }
    b = rd8(m, a0 + 2u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {
        sGl_0308A4(m, r, 0x000308A0u, a5 + 0x544Au, 8u);
    }
    wr32(m, a0, 0u);
    r->a[7] += 4u;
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
            push_long(m, r, r->d[1]);
            push_long(m, r, r->d[0]);
            r->d[2] = rd32(m, a5 - 0x34E4u);
            r->d[3] = rd32(m, a5 - 0x34E0u);
            push_long(m, r, 0x0003A912u);
            if (Gl_00B7B6(m, r) < 0) return -1;
            W16(r->d[4], r->d[1]);
            r->d[0] = rd32(m, r->a[7]);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            r->d[2] = rd32(m, a5 - 0x33E4u);
            r->d[3] = rd32(m, a5 - 0x33E0u);
            push_long(m, r, 0x0003A924u);
            if (Gl_00B7B6(m, r) < 0) return -1;
            if ((uint16_t)r->d[1] > (uint16_t)r->d[4]) {
                W16(r->d[1], r->d[4]);
                r->a[1] = a5 - 0x34ECu;
            }
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0464F4: limb 0x138 tick (airborne path). */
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
    r->a[0] = 0x000C144Au;
    r->d[3] = 0x0030u;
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

/* ROM 0x0474E8: limb 0x1E0 tick (airborne path). */
static int sGl_0474E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    if (rd8(m, a4 + 0x20Eu) != 0u) return -1;
    r->d[0] = rd32(m, a4 + 0x08u) - 0x2800u;
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u) + 0x100u;
    wr32(m, a4 + 0x1F0u, r->d[0]); wr32(m, a4 + 0x1F4u, r->d[1]); wr32(m, a4 + 0x1F8u, r->d[2]);
    r->a[0] = a4 + 0x208u;
    push_long(m, r, 0x00047542u);
    if (Gl_0307F8(m, r) < 0) return -1;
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
    push_long(m, r, 0x00047630u);
    if (Gl_030446(m, r) < 0) return -1;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x047764: limb 0x210 tick (airborne path). */
static int sGl_047764(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    if (rd8(m, a4 + 0x23Eu) != 0u) return -1;
    r->d[0] = rd32(m, a4 + 0x08u) + 0x2800u;
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u) + 0x100u;
    wr32(m, a4 + 0x220u, r->d[0]); wr32(m, a4 + 0x224u, r->d[1]); wr32(m, a4 + 0x228u, r->d[2]);
    r->a[0] = a4 + 0x238u;
    push_long(m, r, 0x000477BEu);
    if (Gl_0307F8(m, r) < 0) return -1;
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
    push_long(m, r, 0x000478ACu);
    if (Gl_030446(m, r) < 0) return -1;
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
    r->d[3] = 0x0030u;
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
    r->d[3] = 0x0030u;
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
    return Gl_029BD8(m, r);
}

/* ROM 0x046B56 (right=0) / 0x047140 (right=1): shoulder limb tick (airborne path). */
static int sGl_shoulder_tick(const f3mem_t *m, f3regs_t *r, int right)
{
    uint32_t a4 = r->a[4];
    uint32_t base = right ? 0x1B0u : 0x180u;
    uint32_t pos = right ? 0x1C0u : 0x190u;
    uint32_t hit = right ? 0x1D8u : 0x1A8u;
    uint32_t flag = right ? 0x23Fu : 0x20Fu;
    uint32_t yoff = right ? 0x2D4u : 0x2D0u;
    int32_t xoff = right ? 0x4400 : -0x4400;
    uint16_t w;
    uint32_t d0, d1, d2;

    if (rd8(m, a4 + flag) != 0u) return -1;
    d0 = rd32(m, a4 + 8u) + (uint32_t)xoff;
    d1 = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + yoff);
    d2 = rd32(m, a4 + 0x10u) - 0x2000u;
    wr32(m, a4 + pos, d0);
    wr32(m, a4 + pos + 4u, d1);
    wr32(m, a4 + pos + 8u, d2);
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    if ((int16_t)rd16(m, a4 + base + 2u) >= 0) {
        if (d2 == 0u) return -1;
        r->a[0] = a4 + hit;
        push_long(m, r, right ? 0x00047264u : 0x00046C7Au);
        if (Gl_0307F8(m, r) < 0) return -1;
        if ((uint16_t)r->d[1] != 0u) {
            if (rd8(m, a4 + 0x6Fu) == 0u) {
                W16(r->d[0], (uint16_t)r->d[1] & 0x3FFFu);
                w = (uint16_t)(rd16(m, a4 + base + 2u) - (uint16_t)r->d[0]);
                wr16(m, a4 + base + 2u, w);
                if ((int16_t)w < 0) return -1;
            }
            if ((int16_t)rd16(m, a4 + base + 8u) < 0)
                wr16(m, a4 + base + 8u, 1u);
        }
    }
    r->d[3] = rd32(m, a4 + pos + 8u) == 0u ? 0x002Au : 0x0030u;
    if ((int16_t)rd16(m, a4 + base + 8u) >= 0 && boss_dec(m, a4 + base + 8u) >= 0)
        r->d[3] = 2u;
    r->a[0] = right ? 0x000C1438u : 0x000C1432u;
    r->d[0] = rd32(m, a4 + pos);
    r->d[1] = rd32(m, a4 + pos + 4u);
    r->d[2] = rd32(m, a4 + pos + 8u);
    if (r->d[2] == 0u) return -1;
    push_long(m, r, right ? 0x000472BEu : 0x00046CD4u);
    if (Gl_029AB2(m, r) < 0) return -1;
    r->a[0] = right ? 0x000C1426u : 0x000C141Au;
    r->d[5] = rd8(m, a4 + base + 0x0Au) == 0u ? 0u : 1u;
    r->d[0] = rd32(m, a4 + pos);
    r->d[1] = rd32(m, a4 + pos + 4u);
    r->d[2] = rd32(m, a4 + pos + 8u) + 0x100u;
    push_long(m, r, right ? 0x000472EEu : 0x00046D04u);
    if (Gl_029BD8(m, r) < 0) return -1;
    wr16(m, a4 + base + 0x0Cu, (uint16_t)r->d[0]);
    wr16(m, a4 + base + 0x0Eu, (uint16_t)r->d[1]);
    wr8(m, a4 + base + 0x0Bu, (uint8_t)r->d[4]);
    W16(r->d[2], rd16(m, a4 + base + 2u));
    if ((int16_t)(uint16_t)r->d[2] < 0) {
        r->a[7] += 4u;
        return 0;
    }
    r->a[0] = a4 + hit;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + base + 0x0Cu);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + base + 0x0Eu);
    r->d[5] = rd32(m, a4 + pos);
    r->d[6] = rd32(m, a4 + pos + 4u);
    r->d[7] = rd32(m, a4 + pos + 8u);
    if (r->d[7] == 0u) return -1;
    r->d[2] = (((r->d[2] << 16) | (r->d[2] >> 16)) & 0xFFFF0000u) | 2u;
    W16(r->d[3], 6u);
    B8(r->d[4], rd8(m, a4 + base + 0x0Bu));
    return Gl_030446(m, r);
}

static int dispatch_limb(const f3mem_t *m, f3regs_t *r, uint32_t pc)
{
    switch (pc) {
    case 0x04536Eu: return Gl_04536E(m, r);
    case 0x0453C2u: return Gl_0453C2(m, r);
    case 0x0453E0u: return Gl_0453E0(m, r);
    case 0x0454D0u: return Gl_0454D0(m, r);
    case 0x045524u: return Gl_045524(m, r);
    case 0x045542u: return Gl_045542(m, r);
    case 0x045632u: return Gl_045632(m, r);
    case 0x04567Cu: return Gl_04567C(m, r);
    case 0x04569Au: return Gl_04569A(m, r);
    case 0x04578Au: return Gl_04578A(m, r);
    case 0x0457D4u: return Gl_0457D4(m, r);
    case 0x0457F2u: return Gl_0457F2(m, r);
    case 0x04589Au: return Gl_04589A(m, r);
    case 0x045944u: return Gl_045944(m, r);
    case 0x045968u: return Gl_045968(m, r);
    case 0x045CF8u: return Gl_045CF8(m, r);
    case 0x046134u: return Gl_046134(m, r);
    case 0x046158u: return Gl_046158(m, r);
    case 0x0464F4u: return sGl_0464F4(m, r);
    case 0x046AE4u: return Gl_046AE4(m, r);
    case 0x046B56u: return sGl_shoulder_tick(m, r, 0);
    case 0x046F06u: return Gl_046F06(m, r);
    case 0x046F2Au: return Gl_046F2A(m, r);
    case 0x0470CEu: return Gl_0470CE(m, r);
    case 0x047140u: return sGl_shoulder_tick(m, r, 1);
    case 0x0474E8u: return sGl_0474E8(m, r);
    case 0x047764u: return sGl_047764(m, r);
    case 0x047A70u: return sGl_047A70(m, r);
    case 0x047C96u: return sGl_047C96(m, r);
    default: return -1;
    }
}

static int boss_move(const f3mem_t *m, f3regs_t *r, uint32_t pc)
{
    uint32_t a4 = r->a[4];
    uint32_t vx = rd32(m, a4 + 0x18u), vy = rd32(m, a4 + 0x1Cu);

    if (pc == 0x04454Cu) {                             /* 0x04454C..0x04455E */
        vx -= (uint32_t)((int32_t)vx >> 4);
        vy -= (uint32_t)((int32_t)vy >> 4);
    } else if (pc == 0x044560u || pc == 0x0445BCu) {
        unsigned shift = pc == 0x044560u ? 3u : 5u;
        r->d[2] = rd32(m, a4 + 0x88u);
        r->d[3] = rd32(m, a4 + 0x8Cu);
        vx += (uint32_t)((int32_t)(r->d[2] - vx) >> shift);
        vy += (uint32_t)((int32_t)(r->d[3] - vy) >> shift);
    } else if (pc == 0x044580u) {
        int32_t dx = (int32_t)vx >> 3;
        int32_t dy = (int32_t)vy >> 3;
        if (dx >= -8 && dx <= 8 && dy >= -8 && dy <= 8)
            dx = (int32_t)vx, dy = (int32_t)vy;
        vx -= (uint32_t)dx;
        vy -= (uint32_t)dy;
    } else {
        return -1;
    }
    wr32(m, a4 + 0x18u, vx);
    wr32(m, a4 + 0x1Cu, vy);
    r->d[0] = vx;
    r->d[1] = vy;
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + vx);
    wr32(m, a4 + 12u, rd32(m, a4 + 12u) + vy);
    r->a[7] += 4u;
    return 0;
}

static int boss_finish(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t limb_offsets[6] = { 0x0F0u, 0x138u, 0x180u, 0x1B0u, 0x1E0u, 0x210u };
    static const uint32_t return_pcs[6] = { 0x0447EEu, 0x0447FAu, 0x044806u, 0x044812u, 0x04481Eu, 0x04482Au };
    static const uint16_t wing_flag[5] = { 0x2C0u, 0x240u, 0x260u, 0x280u, 0x2A0u };
    static const uint16_t wing_fn[5]   = { 0x2C8u, 0x248u, 0x268u, 0x288u, 0x2A8u };
    static const uint32_t wing_ret[5]  = { 0x00044844u, 0x00044852u, 0x00044860u, 0x0004486Eu, 0x0004487Cu };
    uint32_t a4 = r->a[4];
    uint32_t height;

    push_long(m, r, 0x000444DAu);                       /* 0x0444D4 jsr ([$7c, a4]) */
    if (boss_move(m, r, rd32(m, a4 + 0x7Cu)) < 0)
        return -1;
    if (rd32(m, a4 + 0x10u) == 0u && (int16_t)rd16(m, a4 + 0x36u) >= 0)
        return -1;                                      /* 0x0445EA..0x0446A2 (no capture reaches it yet, not counted) */

    r->a[0] = a4 + 0x3Cu;                               /* 0x0446A8 jsr $307f4.l */
    push_long(m, r, 0x000446AEu);
    if (Gl_0307F8(m, r) < 0) return -1;
    if (rd8(m, a4 + 0x3Eu) != 0u) r->a[1] = r->a[5] + 0x6248u;
    else if (rd8(m, a4 + 0x3Cu) != 0u) r->a[1] = r->a[5] + 0x5448u;
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            uint16_t damage = (uint16_t)r->d[1] & 0x3FFFu;
            if (rd32(m, a4 + 0x10u) == 0u)
                damage >>= 2;
            W16(r->d[0], damage);
            int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - damage);
            wr16(m, a4 + 0x36u, hp < 0x7BB ? 0x7BBu : (uint16_t)hp);
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
            wr16(m, a4 + 0x3Au, 1u);
    }

    push_long(m, r, 0x000446EAu);                       /* 0x0446E6 jsr $3a8ea */
    if (sGl_03A8EA(m, r) < 0) return -1;
    wr32(m, a4 + 0x74u, r->a[1]);
    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u));
    height = rd32(m, a4 + 0x10u);
    r->d[3] = height == 0u ? 0x2Au : 0x30u;
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0 && boss_dec(m, a4 + 0x3Au) >= 0)
        r->d[3] = 2u;

    for (unsigned side = 0; side < 2u; ++side) {
        W16(r->d[5], (int16_t)rd16(m, a4 + 0x36u) < 0 ? 1u : 0u);
        r->d[0] = rd32(m, a4 + 8u);
        r->d[1] = rd32(m, a4 + 12u);
        r->a[0] = side == 0u ? 0x000C13B6u : 0x000C13C2u;
        r->d[2] = height;
        push_long(m, r, side == 0u ? 0x0004472Cu : 0x00044748u);
        if (Gl_029BD8(m, r) < 0) return -1;
    }
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);
    if ((int16_t)rd16(m, a4 + 0x36u) >= 0) {
        B8(r->d[4], rd8(m, a4 + 0x44u));
        W16(r->d[2], 6u);
        push_long(m, r, 0x000447E2u);
        if (Gl_03058A(m, r) < 0) return -1;
    }

    for (unsigned i = 0; i < 6u; ++i) {
        uint32_t limb = a4 + limb_offsets[i];
        if (rd16(m, limb) != 0u) {
            push_long(m, r, return_pcs[i]);
            if (dispatch_limb(m, r, rd32(m, limb + 4u)) < 0)
                return -1;
        }
    }
    push_long(m, r, 0x00044830u);
    if (dispatch_limb(m, r, rd32(m, a4 + 0x94u)) < 0) return -1;
    push_long(m, r, 0x00044836u);
    if (dispatch_limb(m, r, rd32(m, a4 + 0xC4u)) < 0) return -1;

    for (int i = 0; i < 5; ++i) {
        if (rd16(m, a4 + wing_flag[i]) != 0u) {
            push_long(m, r, wing_ret[i]);
            if (dispatch_limb(m, r, rd32(m, a4 + wing_fn[i])) < 0)
                return -1;
        }
    }

    r->a[7] += 4u;
    return 0;
}

int Gl_043368(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int32_t d0;

    d0 = (int32_t)(rd32(m, a4 + 0x10u) - 0x2000u) >> 5; /* 0x043368..0x043372 */
    if (d0 > 0x380)                                     /* 0x043374..0x04337A */
        d0 = 0x380;                                     /* 0x04337C */
    else if (d0 < 0xC0)                                 /* 0x043384..0x04338A */
        d0 = 0xC0;                                      /* 0x04338C */
    d0 = (int32_t)((uint32_t)d0 - rd32(m, a4 + 0x20u)) >> 3; /* 0x043392..0x043396 */
    wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + (uint32_t)d0); /* 0x043398 */
    r->d[0] = rd32(m, a4 + 0x20u);                      /* 0x04339C */
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) - r->d[0]); /* 0x0433A0 */
    if ((int32_t)rd32(m, a4 + 0x10u) > 0x2000) {        /* 0x0433A4..0x0433AC */
        push_long(m, r, 0x000433B2u);                   /* 0x0433AE jsr $4589a(pc) */
        if (Gl_04589A(m, r) < 0) return -1;
        return boss_finish(m, r);                       /* 0x0433B2 bra.w $444d4 */
    }

    wr32(m, a4 + 0x04u, 0x0004341Eu);                   /* 0x0433B6 */
    wr32(m, a4 + 0x7Cu, 0x0004454Cu);                   /* 0x0433BE */
    wr16(m, a4 + 0x62u, 0x000Cu);                       /* 0x0433C6 */
    wr32(m, a4 + 0x10u, 0x00002000u);                   /* 0x0433CC */
    wr32(m, a4 + 0x20u, 0u);                            /* 0x0433D4 */
    wr8(m, a4 + 0x6Fu, 0u);                             /* 0x0433D8 */
    sGl_030880(m, r, 0x000433E2u);                      /* 0x0433DC jsr $30880.l */
    {
        static const uint16_t offs[6] = { 0x124u, 0x16Cu, 0x1A8u, 0x1D8u, 0x208u, 0x238u };
        static const uint32_t pcs[6] = { 0x433ECu, 0x433F6u, 0x43400u, 0x4340Au, 0x43414u, 0x4341Eu };
        for (int i = 0; i < 6; ++i) {
            r->a[0] = a4 + offs[i];
            push_long(m, r, pcs[i]);
            if (Gl_030884(m, r) < 0) return -1;
        }
    }
    boss_dec(m, a4 + 0x62u);                            /* 0x04341E..0x043422 (bpl.w $444d4 always taken since +0x62 == 0xC) */
    return boss_finish(m, r);
}
