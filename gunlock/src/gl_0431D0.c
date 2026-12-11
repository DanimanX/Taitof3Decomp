/* ROM 0x0431D0: initialize stage-3 boss object, limbs, wings, and enter initial descent handler. */
#include "gl_auto.h"

#define W16(reg, v) do { (reg) = ((reg) & 0xFFFF0000u) | (uint16_t)(v); } while (0)
#define B8(reg, v)  do { (reg) = ((reg) & 0xFFFFFF00u) | (uint8_t)(v); } while (0)

static int16_t boss_dec(const f3mem_t *m, uint32_t addr)
{
    uint16_t value = (uint16_t)(rd16(m, addr) - 1u);
    wr16(m, addr, value);
    return (int16_t)value;
}

/* ROM 0x03A3B8: allocate a 0x180 object slot from the 0x414208 / 0x418A08 ring. */
static void sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = 0u;
    uint8_t b;
    uint16_t n;
    int found = 0;

    push_long(m, r, r->d[7]);                       /* 0x03A3B8 move.l d7,-(a7) */
    b = (uint8_t)~rd8(m, a5 + 0x6209u);             /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, b);
    if ((b & 0x80u) != 0u) {
        a1 = 0x00418A08u;
        n = 0x2Fu;
        for (;;) {
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u) { found = 1; break; }
            if (n == 0u) break;
            n--;
        }
    } else {
        a1 = 0x00414208u;
        n = 0x2Fu;
        for (;;) {
            if (rd16(m, a1) == 0u) { found = 1; break; }
            if (n == 0u) break;
            n--;
            a1 += 0x180u;
        }
    }
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    if (!found) {
        a1 = 0u;
    } else {
        wr16(m, a1, (uint16_t)r->d[3]);
        wr32(m, a1 + 4u, rd32(m, 0x0003904Cu + (uint32_t)(int16_t)(uint16_t)r->d[3] * 4u));
        wr32(m, a1 + 8u, r->d[0]);
        wr32(m, a1 + 12u, r->d[1]);
        wr32(m, a1 + 16u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);
        wr32(m, a1 + 0x3Cu, 0u);
        wr16(m, a1 + 0x34u, 0u);
        wr16(m, a1 + 0x3Au, 0u);
        wr16(m, a1 + 0x24u, 0x07FFu);
        wr16(m, a1 + 0x26u, 0x07FFu);
    }
    r->a[1] = a1;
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

/* ROM 0x047DEA: seed an animation descriptor at A3 from tables 0x047ECC (D1) and 0x047EEC (D0). */
static void sGl_047DEA(const f3mem_t *m, f3regs_t *r)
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

/* ROM 0x0455FA: spawn and attach wing/pod 0x280, then run 0x045632. */
static int sGl_0455FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    r->d[0] = rd32(m, a4 + 0x08u) - 0x0000E600u;
    r->d[1] = rd32(m, a4 + 0x0Cu) + 0x00003A00u;
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = 0x0000001Eu;
    r->d[4] = 0x00090001u;
    push_long(m, r, 0x0004561Au);
    sGl_03A3B8(m, r);
    if (r->a[1] == 0u) {
        wr16(m, a4 + 0x280u, 0u);
        r->a[7] += 4u;
        return 0;
    }
    wr32(m, a4 + 0x284u, r->a[1]);
    r->a[0] = a4 + 0x28Cu;
    wr32(m, r->a[1] + 0x3Cu, r->a[0]);
    wr32(m, a4 + 0x288u, 0x00045632u);
    return Gl_045632(m, r);
}

/* ROM 0x045752: spawn and attach wing/pod 0x2A0, then run 0x04578A. */
static int sGl_045752(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    r->d[0] = rd32(m, a4 + 0x08u) + 0x0000E600u;
    r->d[1] = rd32(m, a4 + 0x0Cu) + 0x00003A00u;
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = 0x0000001Eu;
    r->d[4] = 0x00090000u;
    push_long(m, r, 0x00045772u);
    sGl_03A3B8(m, r);
    if (r->a[1] == 0u) {
        wr16(m, a4 + 0x2A0u, 0u);
        r->a[7] += 4u;
        return 0;
    }
    wr32(m, a4 + 0x2A4u, r->a[1]);
    r->a[0] = a4 + 0x2ACu;
    wr32(m, r->a[1] + 0x3Cu, r->a[0]);
    wr32(m, a4 + 0x2A8u, 0x0004578Au);
    return Gl_04578A(m, r);
}

/* ROM 0x0464F4: limb 0x138 tick (airborne init path). */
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

/* ROM 0x0474E8: limb 0x1E0 tick (airborne init path). */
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

/* ROM 0x047764: limb 0x210 tick (airborne init path). */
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

/* ROM 0x0444D4..0x04487C: boss_finish for 0431D0. */
static int boss_finish_431d0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t height;

    /* 0x0444D4 jsr ([$7c,a4]) -> 0x044540 */
    push_long(m, r, 0x000444DAu);
    if (rd32(m, a4 + 0x7Cu) != 0x00044540u) return -1;
    wr32(m, a4 + 0x7Cu, 0x000445DAu);
    r->d[0] = rd32(m, a4 + 0x18u); r->d[1] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);
    r->a[7] += 4u;

    if (rd32(m, a4 + 0x10u) == 0u) return -1;       /* 0x0445EA..0x0445F6 (height != 0 on init) */

    r->a[0] = a4 + 0x3Cu;
    push_long(m, r, 0x000446AEu);
    if (Gl_0307F8(m, r) < 0) return -1;
    if (rd8(m, a4 + 0x3Eu) != 0u) r->a[1] = r->a[5] + 0x6248u;
    else if (rd8(m, a4 + 0x3Cu) != 0u) r->a[1] = r->a[5] + 0x5448u;
    if ((uint16_t)r->d[1] != 0u && rd8(m, a4 + 0x6Fu) == 0u) return -1;

    push_long(m, r, 0x000446EAu);
    if (sGl_03A8EA(m, r) < 0) return -1;
    wr32(m, a4 + 0x74u, r->a[1]);
    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u));
    height = rd32(m, a4 + 0x10u);
    r->d[3] = height == 0u ? 0x2Au : 0x30u;
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0 && boss_dec(m, a4 + 0x3Au) >= 0) r->d[3] = 2u;

    for (unsigned side = 0; side < 2u; ++side) {
        W16(r->d[5], (int16_t)rd16(m, a4 + 0x36u) < 0 ? 1u : 0u);
        r->d[0] = rd32(m, a4 + 8u); r->d[1] = rd32(m, a4 + 12u);
        r->a[0] = side == 0u ? 0x0C13B6u : 0x0C13C2u;
        r->d[2] = rd32(m, a4 + 0x10u);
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

    push_long(m, r, 0x000447EEu); if (Gl_045CF8(m, r) < 0) return -1;
    push_long(m, r, 0x000447FAu); if (sGl_0464F4(m, r) < 0) return -1;
    push_long(m, r, 0x00044806u); if (Gl_046AE4(m, r) < 0) return -1;
    push_long(m, r, 0x00044812u); if (Gl_0470CE(m, r) < 0) return -1;
    push_long(m, r, 0x0004481Eu); if (sGl_0474E8(m, r) < 0) return -1;
    push_long(m, r, 0x0004482Au); if (sGl_047764(m, r) < 0) return -1;
    push_long(m, r, 0x00044830u); if (sGl_047A70(m, r) < 0) return -1;
    push_long(m, r, 0x00044836u); if (sGl_047C96(m, r) < 0) return -1;

    if (rd16(m, a4 + 0x2C0u) != 0u) return -1;
    if (rd16(m, a4 + 0x240u) != 0u) {
        push_long(m, r, 0x00044852u);
        r->d[0] = rd32(m, a4 + 0x08u) - 0x0000C200u;
        r->d[1] = rd32(m, a4 + 0x0Cu) - 0x0000D000u;
        r->d[2] = rd32(m, a4 + 0x10u);
        r->d[3] = 0x1Eu; r->d[4] = 0x000C0001u;
        push_long(m, r, 0x00045356u); sGl_03A3B8(m, r);
        if (r->a[1] == 0u) { wr16(m, a4 + 0x240u, 0u); r->a[7] += 4u; }
        else {
            wr32(m, a4 + 0x244u, r->a[1]);
            r->a[0] = a4 + 0x24Cu; wr32(m, r->a[1] + 0x3Cu, r->a[0]);
            wr32(m, a4 + 0x248u, 0x0004536Eu);
            if (Gl_04536E(m, r) < 0) return -1;
        }
    }
    if (rd16(m, a4 + 0x260u) != 0u) {
        push_long(m, r, 0x00044860u);
        r->d[0] = rd32(m, a4 + 0x08u) + 0x0000C200u;
        r->d[1] = rd32(m, a4 + 0x0Cu) - 0x0000D000u;
        r->d[2] = rd32(m, a4 + 0x10u);
        r->d[3] = 0x1Eu; r->d[4] = 0x000C0000u;
        push_long(m, r, 0x000454B8u); sGl_03A3B8(m, r);
        if (r->a[1] == 0u) { wr16(m, a4 + 0x260u, 0u); r->a[7] += 4u; }
        else {
            wr32(m, a4 + 0x264u, r->a[1]);
            r->a[0] = a4 + 0x26Cu; wr32(m, r->a[1] + 0x3Cu, r->a[0]);
            wr32(m, a4 + 0x268u, 0x000454D0u);
            if (Gl_0454D0(m, r) < 0) return -1;
        }
    }
    if (rd16(m, a4 + 0x280u) != 0u) {
        push_long(m, r, 0x0004486Eu);
        if (sGl_0455FA(m, r) < 0) return -1;
    }
    if (rd16(m, a4 + 0x2A0u) != 0u) {
        push_long(m, r, 0x0004487Cu);
        if (sGl_045752(m, r) < 0) return -1;
    }
    r->a[7] += 4u;
    return 0;
}

int Gl_0431D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    wr16(m, a4 + 0x046u, 0x002Au);                  /* 0x0431D0 move.w #$2a,$46(a4) */
    wr16(m, a4 + 0x036u, 0x104Fu);                  /* 0x0431D6 move.w #$104f,$36(a4) */
    wr8(m, a4 + 0x06Fu, 0xFFu);                     /* 0x0431DC st.b $6f(a4) */
    wr16(m, a4 + 0x03Au, 0xFFFFu);                  /* 0x0431E0 move.w #$ffff,$3a(a4) */
    r->d[0] = 0u;
    wr16(m, a4 + 0x066u, 0u);
    wr16(m, a4 + 0x068u, 0u);
    wr8(m, a4 + 0x06Au, 0u);
    wr8(m, a4 + 0x06Bu, 0u);
    wr8(m, a4 + 0x06Cu, 0u);
    wr8(m, a4 + 0x06Du, 0u);
    wr16(m, a4 + 0x2C0u, 0u);

    r->d[0] = rd32(m, a5 - 0x2964u) + rd32(m, a4 + 0x0Cu);
    wr32(m, a4 + 0x014u, r->d[0]);
    wr32(m, a4 + 0x010u, 0x00008000u);
    wr32(m, a4 + 0x028u, 0x00001800u);
    wr32(m, a4 + 0x02Cu, 0x00002000u);
    wr32(m, a4 + 0x080u, 0u);
    wr32(m, a4 + 0x084u, 0u);

    push_long(m, r, 0x00043236u);
    if (sGl_03A8EA(m, r) < 0) return -1;
    wr32(m, a4 + 0x074u, r->a[1]);

    r->d[0] = 2u; r->d[1] = 6u; r->a[3] = a4 + 0x2E0u;
    push_long(m, r, 0x00043248u); sGl_047DEA(m, r);
    r->d[0] = 2u; r->d[1] = 6u; r->a[3] = a4 + 0x2F0u;
    push_long(m, r, 0x00043256u); sGl_047DEA(m, r);

    /* 0x043256..0x043272 limb inits */
    push_long(m, r, 0x0004325Au);
    wr32(m, a4 + 0x0F4u, 0x00045CF8u); wr16(m, a4 + 0x0F0u, 1u); wr16(m, a4 + 0x0F2u, 0x0275u);
    wr16(m, a4 + 0x0F8u, 0xFFFFu); wr8(m, a4 + 0x0FAu, 0u); wr8(m, a4 + 0x12Cu, 0u);
    wr32(m, a4 + 0x10Cu, 0u); wr32(m, a4 + 0x110u, 0u); wr32(m, a4 + 0x114u, 0u); wr32(m, a4 + 0x124u, 0u);
    wr32(m, a4 + 0x118u, 0xFFFFB400u); wr32(m, a4 + 0x11Cu, 0xFFFFB000u); wr32(m, a4 + 0x120u, 0xFFFFE000u);
    r->a[7] += 4u;

    push_long(m, r, 0x0004325Eu);
    wr32(m, a4 + 0x184u, 0x00046B56u); wr16(m, a4 + 0x180u, 0xFFFFu); wr16(m, a4 + 0x182u, 0x0239u);
    wr16(m, a4 + 0x188u, 0xFFFFu); wr8(m, a4 + 0x18Au, 0u); wr8(m, a4 + 0x20Fu, 0u);
    wr32(m, a4 + 0x19Cu, 0u); wr32(m, a4 + 0x1A0u, 0u); wr32(m, a4 + 0x1A4u, 0u); wr32(m, a4 + 0x1A8u, 0u);
    wr32(m, a4 + 0x2D0u, 0x00001000u);
    r->a[7] += 4u;

    push_long(m, r, 0x00043262u);
    wr32(m, a4 + 0x13Cu, 0x000464F4u); wr16(m, a4 + 0x138u, 1u); wr16(m, a4 + 0x13Au, 0x0275u);
    wr16(m, a4 + 0x140u, 0xFFFFu); wr8(m, a4 + 0x142u, 0u); wr8(m, a4 + 0x174u, 0u);
    wr32(m, a4 + 0x154u, 0u); wr32(m, a4 + 0x158u, 0u); wr32(m, a4 + 0x15Cu, 0u); wr32(m, a4 + 0x16Cu, 0u);
    wr32(m, a4 + 0x160u, 0x00004C00u); wr32(m, a4 + 0x164u, 0xFFFFB000u); wr32(m, a4 + 0x168u, 0xFFFFE000u);
    r->a[7] += 4u;

    push_long(m, r, 0x00043266u);
    wr32(m, a4 + 0x1B4u, 0x00047140u); wr16(m, a4 + 0x1B0u, 0xFFFFu); wr16(m, a4 + 0x1B2u, 0x0239u);
    wr16(m, a4 + 0x1B8u, 0xFFFFu); wr8(m, a4 + 0x1BAu, 0u); wr8(m, a4 + 0x23Fu, 0u);
    wr32(m, a4 + 0x1CCu, 0u); wr32(m, a4 + 0x1D0u, 0u); wr32(m, a4 + 0x1D4u, 0u); wr32(m, a4 + 0x1D8u, 0u);
    wr32(m, a4 + 0x2D4u, 0x00001000u);
    r->a[7] += 4u;

    push_long(m, r, 0x0004326Au);
    wr32(m, a4 + 0x1E4u, 0x000474E8u); wr16(m, a4 + 0x1E0u, 0xFFFFu); wr16(m, a4 + 0x1E2u, 0x061Fu);
    wr16(m, a4 + 0x1E8u, 0xFFFFu); wr8(m, a4 + 0x1EAu, 0u); wr8(m, a4 + 0x20Eu, 0u);
    wr32(m, a4 + 0x1FCu, 0u); wr32(m, a4 + 0x200u, 0u); wr32(m, a4 + 0x204u, 0u); wr32(m, a4 + 0x208u, 0u);
    r->a[7] += 4u;

    push_long(m, r, 0x0004326Eu);
    wr32(m, a4 + 0x214u, 0x00047764u); wr16(m, a4 + 0x210u, 0xFFFFu); wr16(m, a4 + 0x212u, 0x061Fu);
    wr16(m, a4 + 0x218u, 0xFFFFu); wr8(m, a4 + 0x21Au, 0u); wr8(m, a4 + 0x23Eu, 0u);
    wr32(m, a4 + 0x22Cu, 0u); wr32(m, a4 + 0x230u, 0u); wr32(m, a4 + 0x234u, 0u); wr32(m, a4 + 0x238u, 0u);
    r->a[7] += 4u;

    push_long(m, r, 0x00043272u);
    wr32(m, a4 + 0x094u, 0x00047A70u); wr16(m, a4 + 0x090u, 1u); wr16(m, a4 + 0x092u, 0x021Bu);
    wr16(m, a4 + 0x098u, 0xFFFFu);
    wr32(m, a4 + 0x0A8u, 0u); wr32(m, a4 + 0x0ACu, 0u); wr32(m, a4 + 0x0B0u, 0u);
    wr32(m, a4 + 0x0B4u, 0xFFFFE000u); wr32(m, a4 + 0x0B8u, 0u); wr32(m, a4 + 0x0BCu, 0x00000800u);
    r->a[7] += 4u;

    push_long(m, r, 0x00043276u);
    wr32(m, a4 + 0x0C4u, 0x00047C96u); wr16(m, a4 + 0x0C0u, 1u); wr16(m, a4 + 0x0C2u, 0x021Bu);
    wr16(m, a4 + 0x0C8u, 0xFFFFu);
    wr32(m, a4 + 0x0D8u, 0u); wr32(m, a4 + 0x0DCu, 0u); wr32(m, a4 + 0x0E0u, 0u);
    wr32(m, a4 + 0x0E4u, 0x00002000u); wr32(m, a4 + 0x0E8u, 0u); wr32(m, a4 + 0x0ECu, 0x00000800u);
    r->d[0] = 0u;
    r->a[7] += 4u;

    /* 0x043276..0x043282 wing/pod inits */
    push_long(m, r, 0x0004327Au); wr32(m, a4 + 0x248u, 0x00045336u); wr16(m, a4 + 0x240u, 0xFFFFu); r->a[7] += 4u;
    push_long(m, r, 0x0004327Eu); wr32(m, a4 + 0x268u, 0x00045498u); wr16(m, a4 + 0x260u, 0xFFFFu); r->a[7] += 4u;
    push_long(m, r, 0x00043282u); wr32(m, a4 + 0x288u, 0x000455FAu); wr16(m, a4 + 0x280u, 0xFFFFu); r->a[7] += 4u;
    push_long(m, r, 0x00043286u); wr32(m, a4 + 0x2A8u, 0x00045752u); wr16(m, a4 + 0x2A0u, 0xFFFFu); r->a[7] += 4u;

    wr32(m, a4 + 0x004u, 0x000432A6u);
    wr32(m, a4 + 0x07Cu, 0x00044540u);
    wr32(m, a4 + 0x018u, 0u); wr32(m, a4 + 0x01Cu, 0u); wr32(m, a4 + 0x020u, 0u);
    wr8(m, a4 + 0x070u, 0u);

    if ((int32_t)rd32(m, a4 + 0x0Cu) > 0x00002000) {
        r->d[0] = rd32(m, a5 - 0x294Cu);
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);
        return boss_finish_431d0(m, r);
    }
    return -1;                                      /* 0x0432BC (no capture reaches it yet, not counted) */
}
