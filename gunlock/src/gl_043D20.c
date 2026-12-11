/* ROM 0x043D20: stage-3 boss tracking phase; pursues target X at A4+0x74+8 via 0x00A6C2/0x04B638 or transitions to 0x043DBE, then runs 0x044304/0x0444D4. */
#include "gl_auto.h"

#define W16(reg, v) do { (reg) = ((reg) & 0xFFFF0000u) | (uint16_t)(v); } while (0)
#define B8(reg, v)  do { (reg) = ((reg) & 0xFFFFFF00u) | (uint8_t)(v); } while (0)

static int16_t boss_dec(const f3mem_t *m, uint32_t addr)
{
    uint16_t value = (uint16_t)(rd16(m, addr) - 1u);
    wr16(m, addr, value);
    return (int16_t)value;
}

static int sub_25676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0002567Au);                                       /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0)
        return -1;
    return Gl_025930(m, r);                                             /* 0x02567A bra.w $25930 */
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
    if ((int16_t)rd16(m, a4 + 0x13Au) >= 0) {
        if (rd32(m, a4 + 0x150u) == 0u) {
            if (rd8(m, a4 + 0x142u) == 0u) {
                r->d[2] = rd32(m, a4 + 0x148u) - 0x1200u;
                r->d[3] = rd32(m, a4 + 0x148u) + 0x0800u;
                r->d[4] = rd32(m, a4 + 0x14Cu) - 0x2800u;
                r->d[5] = rd32(m, a4 + 0x14Cu) - 0x1000u;
                push_long(m, r, 0x0004657Eu);
                if (sub_25676(m, r) < 0) return -1;
                W16(r->d[0], (uint16_t)r->d[1]);
                if ((uint16_t)r->d[1] != 0u) {
                    if (rd8(m, a4 + 0x6Fu) == 0u) {
                        W16(r->d[0], (uint16_t)r->d[0] & 0x3FFFu);
                        w = (uint16_t)(rd16(m, a4 + 0x13Au) - (uint16_t)r->d[0]);
                        wr16(m, a4 + 0x13Au, w);
                        if ((int16_t)w < 0) return -1;
                        if ((int16_t)w <= 0x27) return -1;
                    }
                    if ((int16_t)rd16(m, a4 + 0x140u) < 0) wr16(m, a4 + 0x140u, 1u);
                }
            }
            r->d[2] = rd32(m, a4 + 0x148u) - 0x1000u;
            r->d[3] = rd32(m, a4 + 0x148u) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0x14Cu) - 0x1000u;
            r->d[5] = rd32(m, a4 + 0x14Cu) + 0x2600u;
            push_long(m, r, 0x000465D6u);
            if (sub_25676(m, r) < 0) return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                if (rd8(m, a4 + 0x6Fu) == 0u) {
                    W16(r->d[0], (uint16_t)r->d[0] & 0x3FFFu);
                    w = (uint16_t)(rd16(m, a4 + 0x13Au) - (uint16_t)r->d[0]);
                    wr16(m, a4 + 0x13Au, w);
                    if ((int16_t)w < 0) return -1;
                    if (rd8(m, a4 + 0x142u) == 0u && (int16_t)w <= 0x27) return -1;
                }
                if ((int16_t)rd16(m, a4 + 0x140u) < 0) wr16(m, a4 + 0x140u, 1u);
            }
        }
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
    }
    r->a[0] = 0x000C144Au;
    r->d[3] = rd32(m, a4 + 0x150u) == 0u ? 0x002Au : 0x0030u;
    if ((int16_t)rd16(m, a4 + 0x140u) >= 0 && boss_dec(m, a4 + 0x140u) >= 0) r->d[3] = 2u;
    r->d[5] = rd8(m, a4 + 0x142u) == 0u ? 0u : 1u;
    r->d[2] = rd32(m, a4 + 0x150u);
    r->d[0] = rd32(m, a4 + 0x148u); r->d[1] = rd32(m, a4 + 0x14Cu);
    if (r->d[2] == 0u) {
        push_long(m, r, 0x0004667Eu); if (Gl_02DB44(m, r) < 0) return -1;
    } else {
        push_long(m, r, 0x0004667Eu); if (Gl_029BD8(m, r) < 0) return -1;
    }
    wr16(m, a4 + 0x144u, (uint16_t)r->d[0]); wr16(m, a4 + 0x146u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x143u, (uint8_t)r->d[4]);
    W16(r->d[2], rd16(m, a4 + 0x13Au));
    if ((int16_t)(uint16_t)r->d[2] < 0) { r->a[7] += 4u; return 0; }
    r->a[0] = a4 + 0x16Cu;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x144u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x146u);
    r->d[5] = rd32(m, a4 + 0x148u); r->d[6] = rd32(m, a4 + 0x14Cu); r->d[7] = rd32(m, a4 + 0x150u);
    if (r->d[7] == 0u) {
        return Gl_0306E6(m, r);
    }
    r->d[2] = (((r->d[2] << 16) | (r->d[2] >> 16)) & 0xFFFF0000u) | 2u;
    W16(r->d[3], 6u);
    B8(r->d[4], rd8(m, a4 + 0x143u));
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

/* ROM 0x047A70: claw 0x90 tick. */
static int sGl_047A70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0xB4u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xB8u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xBCu);
    wr32(m, a4 + 0x9Cu, r->d[0]); wr32(m, a4 + 0xA0u, r->d[1]); wr32(m, a4 + 0xA4u, r->d[2]);
    if (rd32(m, a4 + 0xA4u) == 0u && (int16_t)rd16(m, a4 + 0x36u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0x92u) >= 0) {
            r->d[2] = rd32(m, a4 + 0x9Cu) - 0x1000u; r->d[3] = rd32(m, a4 + 0x9Cu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xA0u) - 0x2000u; r->d[5] = rd32(m, a4 + 0xA0u) + 0x2000u;
            push_long(m, r, 0x00047AC8u);
            if (sub_25676(m, r) < 0) return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                uint16_t w = (uint16_t)(rd16(m, a4 + 0x92u) - ((uint16_t)r->d[0] & 0x3FFFu));
                wr16(m, a4 + 0x92u, w);
                if ((int16_t)w < 0) return -1;
                if ((int16_t)rd16(m, a4 + 0x98u) < 0) wr16(m, a4 + 0x98u, 1u);
            }
        } else {
            r->d[2] = rd32(m, a4 + 0x9Cu) - 0x1000u; r->d[3] = rd32(m, a4 + 0x9Cu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xA0u) - 0x0800u; r->d[5] = rd32(m, a4 + 0xA0u) + 0x2000u;
            push_long(m, r, 0x00047B04u);
            if (sub_25676(m, r) < 0) return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - ((uint16_t)r->d[0] & 0x3FFFu));
                wr16(m, a4 + 0x36u, hp < 0 ? 0u : (uint16_t)hp);
                if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
                if ((int16_t)rd16(m, a4 + 0x98u) < 0) wr16(m, a4 + 0x98u, 1u);
            }
        }
    }
    r->d[3] = rd32(m, a4 + 0xA4u) == 0u ? 0x002Au : 0x0030u;
    r->a[0] = 0x000C13DAu; r->d[5] = 0u;
    if ((int16_t)rd16(m, a4 + 0x92u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0x98u) >= 0 && boss_dec(m, a4 + 0x98u) >= 0) r->d[3] = 2u;
    } else {
        r->d[5] = 1u;
        if (rd16(m, a4 + 0x3Au) == 0u) r->d[3] = 2u;
    }
    r->d[0] = rd32(m, a4 + 0x9Cu) + 0x2000u; r->d[1] = rd32(m, a4 + 0xA0u); r->d[2] = rd32(m, a4 + 0xA4u);
    if (r->d[2] == 0u) return Gl_02DB44(m, r);
    return Gl_029BD8(m, r);
}

/* ROM 0x047C96: claw 0xC0 tick. */
static int sGl_047C96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0xE4u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xE8u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xECu);
    wr32(m, a4 + 0xCCu, r->d[0]); wr32(m, a4 + 0xD0u, r->d[1]); wr32(m, a4 + 0xD4u, r->d[2]);
    if (rd32(m, a4 + 0xD4u) == 0u && (int16_t)rd16(m, a4 + 0x36u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0xC2u) >= 0) {
            r->d[2] = rd32(m, a4 + 0xCCu) - 0x1000u; r->d[3] = rd32(m, a4 + 0xCCu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xD0u) - 0x2000u; r->d[5] = rd32(m, a4 + 0xD0u) + 0x2000u;
            push_long(m, r, 0x00047CEEu);
            if (sub_25676(m, r) < 0) return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                uint16_t w = (uint16_t)(rd16(m, a4 + 0xC2u) - ((uint16_t)r->d[0] & 0x3FFFu));
                wr16(m, a4 + 0xC2u, w);
                if ((int16_t)w < 0) return -1;
                if ((int16_t)rd16(m, a4 + 0xC8u) < 0) wr16(m, a4 + 0xC8u, 1u);
            }
        } else {
            r->d[2] = rd32(m, a4 + 0xCCu) - 0x1000u; r->d[3] = rd32(m, a4 + 0xCCu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xD0u) - 0x0800u; r->d[5] = rd32(m, a4 + 0xD0u) + 0x2000u;
            push_long(m, r, 0x00047D2Au);
            if (sub_25676(m, r) < 0) return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - ((uint16_t)r->d[0] & 0x3FFFu));
                wr16(m, a4 + 0x36u, hp < 0 ? 0u : (uint16_t)hp);
                if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
                if ((int16_t)rd16(m, a4 + 0xC8u) < 0) wr16(m, a4 + 0xC8u, 1u);
            }
        }
    }
    r->d[3] = rd32(m, a4 + 0xD4u) == 0u ? 0x002Au : 0x0030u;
    r->a[0] = 0x000C13E6u; r->d[5] = 0u;
    if ((int16_t)rd16(m, a4 + 0xC2u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0xC8u) >= 0 && boss_dec(m, a4 + 0xC8u) >= 0) r->d[3] = 2u;
    } else {
        r->d[5] = 1u;
        if (rd16(m, a4 + 0x3Au) == 0u) r->d[3] = 2u;
    }
    r->d[0] = rd32(m, a4 + 0xCCu) - 0x2000u; r->d[1] = rd32(m, a4 + 0xD0u); r->d[2] = rd32(m, a4 + 0xD4u);
    if (r->d[2] == 0u) return Gl_02DB44(m, r);
    return Gl_029BD8(m, r);
}

static int hit_ground_44600(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w = (uint16_t)r->d[1];
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {
        d0w &= 0x3FFFu;
        r->d[0] = set_word(r->d[0], d0w);
        uint16_t hp = (uint16_t)(rd16(m, a4 + 0x36u) - d0w);
        wr16(m, a4 + 0x36u, hp);
        if ((int16_t)hp < 0) return -1;
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
    }
    return 0;
}

/* ROM 0x044304..0x04487C: shared boss phase tick tail. */
static int boss_tick_44304(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t height, fn7c;
    uint16_t w;

    wr16(m, a4 + 0x68u, (uint16_t)(rd16(m, a4 + 0x68u) + 1u)); /* 0x044304 */
    push_long(m, r, 0x0004430Cu);                           /* 0x044308 jsr $444de(pc) */
    if (Gl_0444DE(m, r) < 0) return -1;
    w = (uint16_t)r->d[0] & 0x00C0u;                        /* 0x04430C andi.w #$c0, d0 */
    W16(r->d[0], w);
    if (w != 0u) {                                          /* 0x044310 beq.w $444d4 */
        w = (uint16_t)((w >> 6) - 1u);                      /* 0x044314..0x04431A */
        W16(r->d[0], w);
        r->a[0] = 0x00044326u;                              /* 0x044316 lea.l $44326(pc), a0 */
        wr32(m, a4 + 4u, rd32(m, r->a[0] + (uint32_t)(int16_t)w * 4u)); /* 0x04431C */
    }

    fn7c = rd32(m, a4 + 0x7Cu);                             /* 0x0444D4 jsr ([$7c, a4]) */
    push_long(m, r, 0x000444DAu);
    if (fn7c == 0x00044580u) {
        if (Gl_044580(m, r) < 0) return -1;
    } else if (fn7c == 0x00044560u) {
        if (Gl_044560(m, r) < 0) return -1;
    } else {
        return -1;
    }

    if (rd32(m, a4 + 0x10u) == 0u && (int16_t)rd16(m, a4 + 0x36u) >= 0) {
        push_long(m, r, 0x00044600u);
        if (Gl_025632(m, r) < 0) return -1;
        if (hit_ground_44600(m, r) < 0) return -1;

        r->d[2] = rd32(m, a4 + 0x08u) - 0x1800u; r->d[3] = rd32(m, a4 + 0x08u) - 0x0800u;
        r->d[4] = rd32(m, a4 + 0x0Cu) - 0x4800u; r->d[5] = rd32(m, a4 + 0x0Cu) - 0x2000u;
        push_long(m, r, 0x00044646u);
        if (sub_25676(m, r) < 0) return -1;
        if (hit_ground_44600(m, r) < 0) return -1;

        r->d[2] = rd32(m, a4 + 0x08u) + 0x0800u; r->d[3] = rd32(m, a4 + 0x08u) + 0x1800u;
        r->d[4] = rd32(m, a4 + 0x0Cu) - 0x4800u; r->d[5] = rd32(m, a4 + 0x0Cu) - 0x2000u;
        push_long(m, r, 0x0004468Cu);
        if (sub_25676(m, r) < 0) return -1;
        if (hit_ground_44600(m, r) < 0) return -1;
    }

    r->a[0] = a4 + 0x3Cu;
    push_long(m, r, 0x000446AEu);
    if (Gl_0307F8(m, r) < 0) return -1;
    if (rd8(m, a4 + 0x3Eu) != 0u) r->a[1] = r->a[5] + 0x6248u;
    else if (rd8(m, a4 + 0x3Cu) != 0u) r->a[1] = r->a[5] + 0x5448u;
    if ((uint16_t)r->d[1] != 0u && rd8(m, a4 + 0x6Fu) == 0u) {
        uint16_t damage = (uint16_t)r->d[1] & 0x3FFFu;
        W16(r->d[0], damage);
        if (rd32(m, a4 + 0x10u) == 0u) {
            damage >>= 2;
            W16(r->d[0], damage);
        }
        int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - damage);
        wr16(m, a4 + 0x36u, hp < 0x7BB ? 0x7BBu : (uint16_t)hp);
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
    }

    push_long(m, r, 0x000446EAu);
    if (sGl_03A8EA(m, r) < 0) return -1;
    wr32(m, a4 + 0x74u, r->a[1]);
    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u));
    height = rd32(m, a4 + 0x10u);
    r->d[3] = height == 0u ? 0x2Au : 0x30u;
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0 && boss_dec(m, a4 + 0x3Au) >= 0) r->d[3] = 2u;

    if (height != 0u) {
        for (unsigned side = 0; side < 2u; ++side) {
            W16(r->d[5], (int16_t)rd16(m, a4 + 0x36u) < 0 ? 1u : 0u);
            r->d[0] = rd32(m, a4 + 8u); r->d[1] = rd32(m, a4 + 12u);
            r->a[0] = side == 0u ? 0x0C13B6u : 0x0C13C2u;
            r->d[2] = height;
            push_long(m, r, side == 0u ? 0x04472Cu : 0x044748u);
            if (Gl_029BD8(m, r) < 0) return -1;
        }
    } else {
        if (rd8(m, a4 + 0x6Du) != 0u && (rd8(m, a4 + 0x61u) & 2u) != 0u) {
            r->d[0] = rd32(m, a4 + 8u); r->d[1] = rd32(m, a4 + 12u); r->a[0] = 0x000C13CEu;
            push_long(m, r, 0x0004476Cu); if (Gl_02D904(m, r) < 0) return -1;
            r->d[0] = rd32(m, a4 + 8u); r->d[1] = rd32(m, a4 + 12u); r->a[0] = 0x000C13D4u;
            push_long(m, r, 0x0004477Eu); if (Gl_02D904(m, r) < 0) return -1;
        }
        W16(r->d[5], (int16_t)rd16(m, a4 + 0x36u) < 0 ? 1u : 0u);
        r->d[0] = rd32(m, a4 + 8u); r->d[1] = rd32(m, a4 + 12u); r->a[0] = 0x000C13B6u;
        push_long(m, r, 0x0004479Au); if (Gl_02DB44(m, r) < 0) return -1;
        W16(r->d[5], (int16_t)rd16(m, a4 + 0x36u) < 0 ? 1u : 0u);
        r->d[0] = rd32(m, a4 + 8u); r->d[1] = rd32(m, a4 + 12u); r->a[0] = 0x000C13C2u;
        push_long(m, r, 0x000447B6u); if (Gl_02DB44(m, r) < 0) return -1;
    }

    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]); wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);
    if ((int16_t)rd16(m, a4 + 0x36u) >= 0) {
        if (rd32(m, a4 + 0x10u) == 0u) {
            push_long(m, r, 0x000447E2u);
            if (Gl_030738(m, r) < 0) return -1;
        } else {
            B8(r->d[4], rd8(m, a4 + 0x44u)); W16(r->d[2], 6u);
            push_long(m, r, 0x000447E2u); if (Gl_03058A(m, r) < 0) return -1;
        }
    }

    if (rd16(m, a4 + 0x0F0u) != 0u) {
        uint32_t fn = rd32(m, a4 + 0x0F4u);
        push_long(m, r, 0x000447EEu);
        if (fn == 0x00045CF8u) { if (Gl_045CF8(m, r) < 0) return -1; }
        else if (fn == 0x00045944u) { if (Gl_045944(m, r) < 0) return -1; }
        else return -1;
    }
    if (rd16(m, a4 + 0x138u) != 0u) {
        uint32_t fn = rd32(m, a4 + 0x13Cu);
        push_long(m, r, 0x000447FAu);
        if (fn == 0x000464F4u) { if (sGl_0464F4(m, r) < 0) return -1; }
        else if (fn == 0x00046134u) { if (Gl_046134(m, r) < 0) return -1; }
        else return -1;
    }
    if (rd16(m, a4 + 0x180u) != 0u) {
        uint32_t fn = rd32(m, a4 + 0x184u);
        push_long(m, r, 0x00044806u);
        if (fn == 0x00046AE4u) { if (Gl_046AE4(m, r) < 0) return -1; }
        else if (fn == 0x00046B56u) { if ((rd8(m, a4 + 0x6Cu) & 0x40u) != 0u || Gl_046AE4(m, r) < 0) return -1; }
        else return -1;
    }
    if (rd16(m, a4 + 0x1B0u) != 0u) {
        uint32_t fn = rd32(m, a4 + 0x1B4u);
        push_long(m, r, 0x00044812u);
        if (fn == 0x000470CEu) { if (Gl_0470CE(m, r) < 0) return -1; }
        else if (fn == 0x00047140u) { if ((rd8(m, a4 + 0x6Cu) & 0x80u) != 0u || Gl_0470CE(m, r) < 0) return -1; }
        else return -1;
    }
    if (rd16(m, a4 + 0x1E0u) != 0u) { push_long(m, r, 0x0004481Eu); if (sGl_0474E8(m, r) < 0) return -1; }
    if (rd16(m, a4 + 0x210u) != 0u) { push_long(m, r, 0x0004482Au); if (sGl_047764(m, r) < 0) return -1; }
    push_long(m, r, 0x00044830u); if (sGl_047A70(m, r) < 0) return -1;
    push_long(m, r, 0x00044836u); if (sGl_047C96(m, r) < 0) return -1;

    if (rd16(m, a4 + 0x2C0u) | rd16(m, a4 + 0x240u) | rd16(m, a4 + 0x260u) | rd16(m, a4 + 0x280u) | rd16(m, a4 + 0x2A0u))
        return -1;
    r->a[7] += 4u;
    return 0;
}

int Gl_043D20(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d2 = rd32(m, rd32(m, a4 + 0x74u) + 8u);         /* 0x043D20 move.l ([$74, a4], $8), d2 */
    int32_t diff = (int32_t)d2 - (int32_t)rd32(m, a4 + 8u); /* 0x043D28..0x043D2A */
    r->d[2] = d2;
    if (diff < 0)                                           /* 0x043D2E bpl.b $43d32 */
        diff = -diff;                                       /* 0x043D30 neg.l d0 */
    r->d[0] = (uint32_t)diff;

    if ((uint32_t)diff <= 0x00000600u)                      /* 0x043D32..0x043D38 bls.b $43d8e */
        goto phase_43d8e;

    int16_t sx = (int16_t)rd16(m, a4 + 0x24u);              /* 0x043D3A..0x043D48 */
    if (sx > -0x70 && sx < 0x70) {
        if (boss_dec(m, a4 + 0x62u) < 0)                    /* 0x043D4A..0x043D4E bmi.b $43d8e */
            goto phase_43d8e;
    }

    r->d[0] = rd32(m, a4 + 8u);                             /* 0x043D50 movem.l $8(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0xCu);
    r->d[3] = rd32(m, a4 + 0x84u);                          /* 0x043D56 move.l $84(a4), d3 */
    push_long(m, r, 0x00043D60u);                           /* 0x043D5A jsr $a6c2.l */
    if (Gl_00A6C2(m, r) < 0)
        return -1;

    uint16_t d1w = (uint16_t)((uint16_t)r->d[1] << 2);      /* 0x043D60 lsl.w #$2, d1 */
    uint16_t d2w = (uint16_t)(d1w + d1w);                   /* 0x043D62..0x043D64 */
    d1w = (uint16_t)(d1w + d2w);                            /* 0x043D66 add.w d2, d1 */
    if (d1w > 0x01C0u) {                                    /* 0x043D68..0x043D6C */
        d1w = 0x01C0u;                                      /* 0x043D6E */
    } else if (d1w < 0x0140u) {                             /* 0x043D74..0x043D78 */
        d1w = 0x0140u;                                      /* 0x043D7A */
    }
    W16(r->d[1], d1w);
    W16(r->d[2], d2w);
    push_long(m, r, 0x00043D84u);                           /* 0x043D7E jsr $4b638.l */
    if (Gl_04B638(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x88u, r->d[0]);                           /* 0x043D84 movem.l d0-d1, $88(a4) */
    wr32(m, a4 + 0x8Cu, r->d[1]);
    return boss_tick_44304(m, r);                           /* 0x043D8A bra.w $44304 */

phase_43d8e:
    wr32(m, a4 + 4u, 0x00043DBEu);                          /* 0x043D8E */
    wr32(m, a4 + 0x7Cu, 0x00044580u);                       /* 0x043D96 */
    int32_t v0 = (int32_t)rd32(m, a4 + 0x18u) >> 2;         /* 0x043D9E..0x043DA4 */
    int32_t v1 = (int32_t)rd32(m, a4 + 0x1Cu) >> 2;         /* 0x043DA6 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) - (uint32_t)v0); /* 0x043DA8 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) - (uint32_t)v1); /* 0x043DAC */
    r->d[1] = (uint32_t)v1;
    uint16_t d0w = (uint16_t)(0u - rd16(m, a5 - 0x5CF0u) + 0x28u); /* 0x043DB0..0x043DB6 */
    W16(r->d[0], d0w);
    wr16(m, a4 + 0x62u, d0w);                               /* 0x043DBA */
    if (boss_dec(m, a4 + 0x62u) < 0)                        /* 0x043DBE..0x043DC2 bpl.w $44304 */
        return -1;                                          /* 0x043DC6 (no capture reaches it yet, not counted) */
    return boss_tick_44304(m, r);
}
