/* ROM 0x043544: stage-3 boss attack-phase arm: on $62(a4) expiry set state 0x0435AA,
 * callback 0x44560 and the $80/$84 aim vectors from the target record, then fall
 * into 0x0435AA; while the timer runs it goes straight to the 0x043976 monitor and
 * the boss tick (0x0444D4). The monitor limb chain only models the paths its
 * captures reach (see the return -1 notes below). */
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

/* ROM 0x0464F4: limb 0x138 tick (airborne path). */

static int sGl_0464F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    if (rd8(m, a4 + 0x174u) != 0u) {                    /* 0x0464F8 bne.b $4652c */
        r->d[0] = rd32(m, a4 + 0x154u);                 /* 0x04652C movem.l $154(a4),d0-d2 */
        r->d[1] = rd32(m, a4 + 0x158u);
        r->d[2] = rd32(m, a4 + 0x15Cu);
        wr32(m, a4 + 0x148u, rd32(m, a4 + 0x148u) + r->d[0]); /* 0x046532 */
        wr32(m, a4 + 0x14Cu, rd32(m, a4 + 0x14Cu) + r->d[1]); /* 0x046536 */
        wr32(m, a4 + 0x150u, rd32(m, a4 + 0x150u) + r->d[2]); /* 0x04653A */
    } else {
        r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0x160u);
        r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0x164u);
        r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0x168u);
        wr32(m, a4 + 0x148u, r->d[0]); wr32(m, a4 + 0x14Cu, r->d[1]); wr32(m, a4 + 0x150u, r->d[2]);
    }
    /* 0x046546 tst.l $150(a4) ; 0x04654A bne.w $4660a. With $150 clear the
       routine runs the 0x04654E limb hit boxes (no capture reaches them yet,
       not counted), so only the $150 != 0 path is modelled. */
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

/* ROM 0x0474E8: limb 0x1E0 tick (airborne path). */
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

/* ROM 0x047764: limb 0x210 tick (airborne path). */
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

static int boss_finish_436(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t height;
    uint32_t fn7c = rd32(m, a4 + 0x7Cu);

    push_long(m, r, 0x000444DAu);
    if (fn7c == 0x00044580u) {
        if (Gl_044580(m, r) < 0) return -1;
    } else if (fn7c == 0x00044560u) {
        if (Gl_044560(m, r) < 0) return -1;
    } else if (fn7c == 0x000445BCu) {
        if (Gl_0445BC(m, r) < 0) return -1;
    } else if (fn7c == 0x0004454Cu) {
        r->d[0] = rd32(m, a4 + 0x18u); r->d[1] = rd32(m, a4 + 0x1Cu);
        r->d[0] -= (uint32_t)((int32_t)r->d[0] >> 4);
        r->d[1] -= (uint32_t)((int32_t)r->d[1] >> 4);
        wr32(m, a4 + 0x18u, r->d[0]); wr32(m, a4 + 0x1Cu, r->d[1]);
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);
        r->a[7] += 4u;
    } else if (fn7c == 0x000445E0u) {
        /* 0x0445E0: plain integrator: add D0/D1 to the position */
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);
        r->a[7] += 4u;                                  /* 0x0445E8 rts */
    } else {
        return -1;
    }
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
        B8(r->d[4], rd8(m, a4 + 0x44u)); W16(r->d[2], 6u);
        push_long(m, r, 0x000447E2u); if (Gl_03058A(m, r) < 0) return -1;
    }

    if (rd16(m, a4 + 0x0F0u) != 0u) { push_long(m, r, 0x000447EEu); if (Gl_045CF8(m, r) < 0) return -1; }
    if (rd16(m, a4 + 0x138u) != 0u) { push_long(m, r, 0x000447FAu); if (sGl_0464F4(m, r) < 0) return -1; }
    if (rd16(m, a4 + 0x180u) != 0u) { push_long(m, r, 0x00044806u); if (Gl_046AE4(m, r) < 0) return -1; }
    if (rd16(m, a4 + 0x1B0u) != 0u) { push_long(m, r, 0x00044812u); if (Gl_0470CE(m, r) < 0) return -1; }
    if (rd16(m, a4 + 0x1E0u) != 0u) { push_long(m, r, 0x0004481Eu); if (sGl_0474E8(m, r) < 0) return -1; }
    if (rd16(m, a4 + 0x210u) != 0u) { push_long(m, r, 0x0004482Au); if (sGl_047764(m, r) < 0) return -1; }
    push_long(m, r, 0x00044830u); if (sGl_047A70(m, r) < 0) return -1;
    push_long(m, r, 0x00044836u); if (sGl_047C96(m, r) < 0) return -1;

    if (rd16(m, a4 + 0x2C0u) | rd16(m, a4 + 0x240u) | rd16(m, a4 + 0x260u) | rd16(m, a4 + 0x280u) | rd16(m, a4 + 0x2A0u))
        return -1;
    r->a[7] += 4u;
    return 0;
}

int Gl_043544(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t w;

    /* 0x043544 subq.w #$1,$62(a4) ; 0x043548 bpl.w $43976 */
    w = (uint16_t)(rd16(m, a4 + 0x62u) - 1u);
    wr16(m, a4 + 0x62u, w);
    if ((int16_t)w >= 0)
        goto monitor;

    wr32(m, a4 + 0x04u, 0x000435AAu);                   /* 0x04354C move.l #$435aa,$4(a4) */
    wr32(m, a4 + 0x7Cu, 0x00044560u);                   /* 0x043554 move.l #$44560,$7c(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                      /* 0x04355C movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    /* 0x043562 move.l ([$74,a4],$8),d2 : target pointer from +0x74, then +8 */
    r->d[2] = rd32(m, rd32(m, a4 + 0x74u) + 8u);
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 1);        /* 0x04356A asr.l #$1,d2 */
    wr32(m, a4 + 0x80u, r->d[2]);                       /* 0x04356C move.l d2,$80(a4) */
    r->d[3] = 0u;                                       /* 0x043570 moveq #$0,d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a5 - 0x5CF0u); /* 0x043572 move.w -$5cf0(a5),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)r->d[3] << 8);       /* 0x043576 lsl.w #$8,d3 */
    r->d[3] = 0u - r->d[3];                             /* 0x043578 neg.l d3 */
    r->d[3] += 0x00007000u;                             /* 0x04357A addi.l #$7000,d3 */
    if (rd16(m, a4 + 0x66u) == 2u)                      /* 0x043580 cmpi.w #$2,$66(a4) ; bne */
        r->d[3] += 0x00001000u;                         /* 0x043588 addi.l #$1000,d3 */
    wr32(m, a4 + 0x84u, r->d[3]);                       /* 0x04358E move.l d3,$84(a4) */
    push_long(m, r, 0x00043598u);                       /* 0x043592 jsr $afa4.l */
    if (Gl_00AFA4(m, r) < 0) return -1;
    r->d[1] = 0x00000100u;                              /* 0x043598 move.l #$100,d1 */
    push_long(m, r, 0x000435A4u);                       /* 0x04359E jsr $4b638.l */
    if (Gl_04B638(m, r) < 0) return -1;
    wr32(m, a4 + 0x88u, r->d[0]);                       /* 0x0435A4 movem.l d0-d1,$88(a4) */
    wr32(m, a4 + 0x8Cu, r->d[1]);

    return Gl_0435AA(m, r);                             /* falls into 0x0435AA */

monitor:
    /* 0x043976 monitor */
    push_long(m, r, 0x0004397Au);
    if (Gl_0444DE(m, r) < 0) return -1;
    if ((uint8_t)r->d[0] != 0u) {
        r->a[0] = 0x0439C0u;
        uint16_t mask = (uint16_t)r->d[0] >> 2;
        W16(r->d[2], mask >> 2);
        W16(r->d[1], (mask | (mask >> 2)) & 3u);
        if ((uint16_t)r->d[1] != 0u) {
            W16(r->d[1], r->d[1] - 1u);
            wr32(m, a4 + 4u, rd32(m, r->a[0] + 4u * (uint16_t)r->d[1]));
        } else {
            r->a[0] = 0x0439B4u;
            W16(r->d[0], r->d[0] & 3u);
            if ((uint16_t)r->d[0] != 0u) {
                W16(r->d[0], r->d[0] - 1u);
                wr32(m, a4 + 4u, rd32(m, r->a[0] + 4u * (uint16_t)r->d[0]));
            }
        }
    } else if ((int16_t)rd16(m, a4 + 0x68u) >= 0) {
        w = (uint16_t)(rd16(m, a4 + 0x68u) + 1u);
        wr16(m, a4 + 0x68u, w);
        if (w >= 0x780u) {
            if ((int16_t)rd16(m, a4 + 0x36u) > 0x923)
                wr16(m, a4 + 0x36u, 0x923u);
            wr32(m, a4 + 4u, 0x043B5Cu);
        } else if ((int16_t)rd16(m, a4 + 0x36u) <= 0x86F) {
            wr32(m, a4 + 4u, 0x043B5Cu);
        }
    }
    return boss_finish_436(m, r);
}
