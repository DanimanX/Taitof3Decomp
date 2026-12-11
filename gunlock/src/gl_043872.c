/* ROM 0x043872: stage-3 boss hover/aim phase; counts down +0x62, aims at target, transitions to 0x043666/0x043808 or 0x043936. */
#include "gl_auto.h"

#define W16(reg, v) do { (reg) = ((reg) & 0xFFFF0000u) | (uint16_t)(v); } while (0)
#define B8(reg, v)  do { (reg) = ((reg) & 0xFFFFFF00u) | (uint8_t)(v); } while (0)

static int16_t boss_dec(const f3mem_t *m, uint32_t addr)
{
    uint16_t value = (uint16_t)(rd16(m, addr) - 1u);
    wr16(m, addr, value);
    return (int16_t)value;
}

/* ROM 0x025676: push continuation and tail-call 0x025930 after 0x0256AA. */
static int sGl_025676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x02567Au);
    if (Gl_0256AA(m, r) < 0)
        return -1;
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

/* ROM 0x047A70: boss thruster left update. */
static int sGl_047A70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t z;
    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0xB4u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xB8u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xBCu);
    wr32(m, a4 + 0x9Cu, r->d[0]); wr32(m, a4 + 0xA0u, r->d[1]); wr32(m, a4 + 0xA4u, r->d[2]);
    z = r->d[2];
    if (z == 0u && (int16_t)rd16(m, a4 + 0x36u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0x92u) >= 0) {
            r->d[2] = rd32(m, a4 + 0x9Cu) - 0x1000u; r->d[3] = rd32(m, a4 + 0x9Cu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xA0u) - 0x2000u; r->d[5] = rd32(m, a4 + 0xA0u) + 0x2000u;
            push_long(m, r, 0x00047AC8u); if (sGl_025676(m, r) < 0) return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                uint16_t dmg = (uint16_t)(r->d[0] & 0x3FFFu);
                uint16_t w = (uint16_t)(rd16(m, a4 + 0x92u) - dmg);
                W16(r->d[0], dmg); wr16(m, a4 + 0x92u, w);
                if ((int16_t)w < 0) return -1;
                if ((int16_t)rd16(m, a4 + 0x98u) < 0) wr16(m, a4 + 0x98u, 1u);
            }
        } else {
            r->d[2] = rd32(m, a4 + 0x9Cu) - 0x1000u; r->d[3] = rd32(m, a4 + 0x9Cu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xA0u) - 0x0800u; r->d[5] = rd32(m, a4 + 0xA0u) + 0x2000u;
            push_long(m, r, 0x00047B04u); if (sGl_025676(m, r) < 0) return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                uint16_t dmg = (uint16_t)(r->d[0] & 0x3FFFu);
                int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - dmg);
                W16(r->d[0], dmg); wr16(m, a4 + 0x36u, hp < 0 ? 0u : (uint16_t)hp);
                if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
                if ((int16_t)rd16(m, a4 + 0x98u) < 0) wr16(m, a4 + 0x98u, 1u);
            }
        }
    }
    r->d[3] = z == 0u ? 0x002Au : 0x0030u;
    r->a[0] = 0x000C13DAu;
    if ((int16_t)rd16(m, a4 + 0x92u) >= 0) {
        r->d[5] = 0u;
        if ((int16_t)rd16(m, a4 + 0x98u) >= 0 && boss_dec(m, a4 + 0x98u) >= 0) r->d[3] = 2u;
    } else {
        r->d[5] = 1u;
        if (rd16(m, a4 + 0x3Au) == 0u) r->d[3] = 2u;
    }
    r->d[0] = rd32(m, a4 + 0x9Cu) + 0x2000u; r->d[1] = rd32(m, a4 + 0xA0u); r->d[2] = rd32(m, a4 + 0xA4u);
    if (r->d[2] == 0u) return Gl_02DB44(m, r);
    return Gl_029BD8(m, r);
}

/* ROM 0x047C96: boss thruster right update. */
static int sGl_047C96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t z;
    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0xE4u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xE8u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xECu);
    wr32(m, a4 + 0xCCu, r->d[0]); wr32(m, a4 + 0xD0u, r->d[1]); wr32(m, a4 + 0xD4u, r->d[2]);
    z = r->d[2];
    if (z == 0u && (int16_t)rd16(m, a4 + 0x36u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0xC2u) >= 0) {
            r->d[2] = rd32(m, a4 + 0xCCu) - 0x1000u; r->d[3] = rd32(m, a4 + 0xCCu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xD0u) - 0x2000u; r->d[5] = rd32(m, a4 + 0xD0u) + 0x2000u;
            push_long(m, r, 0x00047CEEu); if (sGl_025676(m, r) < 0) return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                uint16_t dmg = (uint16_t)(r->d[0] & 0x3FFFu);
                uint16_t w = (uint16_t)(rd16(m, a4 + 0xC2u) - dmg);
                W16(r->d[0], dmg); wr16(m, a4 + 0xC2u, w);
                if ((int16_t)w < 0) return -1;
                if ((int16_t)rd16(m, a4 + 0xC8u) < 0) wr16(m, a4 + 0xC8u, 1u);
            }
        } else {
            r->d[2] = rd32(m, a4 + 0xCCu) - 0x1000u; r->d[3] = rd32(m, a4 + 0xCCu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xD0u) - 0x0800u; r->d[5] = rd32(m, a4 + 0xD0u) + 0x2000u;
            push_long(m, r, 0x00047D2Au); if (sGl_025676(m, r) < 0) return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                uint16_t dmg = (uint16_t)(r->d[0] & 0x3FFFu);
                int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - dmg);
                W16(r->d[0], dmg); wr16(m, a4 + 0x36u, hp < 0 ? 0u : (uint16_t)hp);
                if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
                if ((int16_t)rd16(m, a4 + 0xC8u) < 0) wr16(m, a4 + 0xC8u, 1u);
            }
        }
    }
    r->d[3] = z == 0u ? 0x002Au : 0x0030u;
    r->a[0] = 0x000C13E6u;
    if ((int16_t)rd16(m, a4 + 0xC2u) >= 0) {
        r->d[5] = 0u;
        if ((int16_t)rd16(m, a4 + 0xC8u) >= 0 && boss_dec(m, a4 + 0xC8u) >= 0) r->d[3] = 2u;
    } else {
        r->d[5] = 1u;
        if (rd16(m, a4 + 0x3Au) == 0u) r->d[3] = 2u;
    }
    r->d[0] = rd32(m, a4 + 0xCCu) - 0x2000u; r->d[1] = rd32(m, a4 + 0xD0u); r->d[2] = rd32(m, a4 + 0xD4u);
    if (r->d[2] == 0u) return Gl_02DB44(m, r);
    return Gl_029BD8(m, r);
}

static int boss_finish(const f3mem_t *m, f3regs_t *r)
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
    } else {
        return -1;
    }

    if (rd32(m, a4 + 0x10u) == 0u && (int16_t)rd16(m, a4 + 0x36u) >= 0) {
        push_long(m, r, 0x00044600u);
        if (Gl_025632(m, r) < 0) return -1;
        W16(r->d[0], (uint16_t)r->d[1]);
        if ((uint16_t)r->d[1] != 0u) {
            uint16_t dmg = (uint16_t)(r->d[0] & 0x3FFFu);
            uint16_t hp = (uint16_t)(rd16(m, a4 + 0x36u) - dmg);
            W16(r->d[0], dmg); wr16(m, a4 + 0x36u, hp);
            if ((int16_t)hp < 0) return -1;
            if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
        }

        r->d[2] = rd32(m, a4 + 8u) - 0x1800u;
        r->d[3] = rd32(m, a4 + 8u) - 0x0800u;
        r->d[4] = rd32(m, a4 + 12u) - 0x4800u;
        r->d[5] = rd32(m, a4 + 12u) - 0x2000u;
        push_long(m, r, 0x00044646u);
        if (sGl_025676(m, r) < 0) return -1;
        W16(r->d[0], (uint16_t)r->d[1]);
        if ((uint16_t)r->d[1] != 0u) {
            uint16_t dmg = (uint16_t)(r->d[0] & 0x3FFFu);
            uint16_t hp = (uint16_t)(rd16(m, a4 + 0x36u) - dmg);
            W16(r->d[0], dmg); wr16(m, a4 + 0x36u, hp);
            if ((int16_t)hp < 0) return -1;
            if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
        }

        r->d[2] = rd32(m, a4 + 8u) + 0x0800u;
        r->d[3] = rd32(m, a4 + 8u) + 0x1800u;
        r->d[4] = rd32(m, a4 + 12u) - 0x4800u;
        r->d[5] = rd32(m, a4 + 12u) - 0x2000u;
        push_long(m, r, 0x0004468Cu);
        if (sGl_025676(m, r) < 0) return -1;
        W16(r->d[0], (uint16_t)r->d[1]);
        if ((uint16_t)r->d[1] != 0u) {
            uint16_t dmg = (uint16_t)(r->d[0] & 0x3FFFu);
            uint16_t hp = (uint16_t)(rd16(m, a4 + 0x36u) - dmg);
            W16(r->d[0], dmg); wr16(m, a4 + 0x36u, hp);
            if ((int16_t)hp < 0) return -1;
            if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
        }
    }

    r->a[0] = a4 + 0x3Cu;
    push_long(m, r, 0x000446AEu);
    if (Gl_0307F8(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            uint16_t damage = (uint16_t)r->d[1] & 0x3FFFu;
            if (rd32(m, a4 + 0x10u) == 0u)
                damage >>= 2;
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
            r->d[0] = rd32(m, a4 + 8u); r->d[1] = rd32(m, a4 + 12u);
            r->a[0] = 0x000C13CEu;
            push_long(m, r, 0x0004476Cu); if (Gl_02D904(m, r) < 0) return -1;
            r->d[0] = rd32(m, a4 + 8u); r->d[1] = rd32(m, a4 + 12u);
            r->a[0] = 0x000C13D4u;
            push_long(m, r, 0x0004477Eu); if (Gl_02D904(m, r) < 0) return -1;
        }
        for (unsigned side = 0; side < 2u; ++side) {
            W16(r->d[5], (int16_t)rd16(m, a4 + 0x36u) < 0 ? 1u : 0u);
            r->d[0] = rd32(m, a4 + 8u); r->d[1] = rd32(m, a4 + 12u);
            r->a[0] = side == 0u ? 0x0C13B6u : 0x0C13C2u;
            push_long(m, r, side == 0u ? 0x04479Au : 0x0447B6u);
            if (Gl_02DB44(m, r) < 0) return -1;
        }
    }
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]); wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);
    if ((int16_t)rd16(m, a4 + 0x36u) >= 0) {
        if (height == 0u) {
            push_long(m, r, 0x000447E2u); if (Gl_030738(m, r) < 0) return -1;
        } else {
            B8(r->d[4], rd8(m, a4 + 0x44u)); W16(r->d[2], 6u);
            push_long(m, r, 0x000447E2u); if (Gl_03058A(m, r) < 0) return -1;
        }
    }

    if (rd16(m, a4 + 0x0F0u) | rd16(m, a4 + 0x138u) | rd16(m, a4 + 0x180u) | rd16(m, a4 + 0x1B0u) | rd16(m, a4 + 0x1E0u) | rd16(m, a4 + 0x210u))
        return -1;                                           /* 0x0447E2..0x04482A (no capture reaches it yet, not counted) */
    push_long(m, r, 0x00044830u); if (sGl_047A70(m, r) < 0) return -1;
    push_long(m, r, 0x00044836u); if (sGl_047C96(m, r) < 0) return -1;

    if (rd16(m, a4 + 0x2C0u) | rd16(m, a4 + 0x240u) | rd16(m, a4 + 0x260u) | rd16(m, a4 + 0x280u) | rd16(m, a4 + 0x2A0u))
        return -1;                                           /* 0x044838.. (no capture reaches it yet, not counted) */
    r->a[7] += 4u;
    return 0;
}

static void s_046914(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t a4 = r->a[4];
    push_long(m, r, ret_pc);
    if ((int16_t)rd16(m, a4 + 0x182u) >= 0)
        wr32(m, a4 + 0x184u, r->a[0]);
    r->a[7] += 4u;
}

static void s_046EFA(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t a4 = r->a[4];
    push_long(m, r, ret_pc);
    if ((int16_t)rd16(m, a4 + 0x1B2u) >= 0)
        wr32(m, a4 + 0x1B4u, r->a[0]);
    r->a[7] += 4u;
}

int Gl_043872(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t difficulty = rd16(m, a5 - 0x5CF0u);

    if (boss_dec(m, a4 + 0x62u) < 0) {                       /* 0x043872..0x043876 */
        uint16_t ph = (uint16_t)(rd16(m, a4 + 0x66u) + 1u);  /* 0x043902 addq.w #1, $66(a4) */
        wr16(m, a4 + 0x66u, ph);
        if ((int16_t)rd16(m, a4 + 0xF2u) < 0 ||              /* 0x043906..0x04390A */
            (int16_t)rd16(m, a4 + 0x13Au) < 0 ||             /* 0x04390E..0x043912 */
            ph < 3u) {                                       /* 0x043916..0x04391C */
            if (rd8(m, a4 + 0x18Au) != 0u && rd8(m, a4 + 0x1BAu) != 0u) { /* 0x043666..0x043670 */
                /* 0x043808 */
                wr32(m, a4 + 0x04u, 0x00043838u);            /* 0x043808 */
                wr32(m, a4 + 0x7Cu, 0x00044580u);            /* 0x043810 */
                r->a[0] = 0x00046A5Au;                       /* 0x043818 */
                s_046914(m, r, 0x00043820u);                 /* 0x04381C */
                r->a[0] = 0x00047042u;                       /* 0x043820 */
                s_046EFA(m, r, 0x00043828u);                 /* 0x043824 */
                uint16_t t = (uint16_t)(-(int16_t)(difficulty >> 2) + 0x18); /* 0x043828..0x043830 */
                W16(r->d[0], t);
                wr16(m, a4 + 0x62u, t);                      /* 0x043834 */
                /* 0x043838 subq.w #1, $62(a4) ; bpl.b $4387a */
                if (boss_dec(m, a4 + 0x62u) < 0)
                    return -1;
                goto aim;
            }
            wr32(m, a4 + 0x04u, 0x000436A4u);                /* 0x043674 */
            wr32(m, a4 + 0x7Cu, 0x000445BCu);                /* 0x04367C */
            r->a[0] = 0x00046920u;                           /* 0x043684 */
            s_046914(m, r, 0x0004368Cu);                     /* 0x043688 */
            r->a[0] = 0x00046F06u;                           /* 0x04368C */
            s_046EFA(m, r, 0x00043694u);                     /* 0x043690 */
            uint16_t t = (uint16_t)(-(int16_t)(difficulty >> 1) + 0x20); /* 0x043694..0x04369C */
            W16(r->d[0], t);
            wr16(m, a4 + 0x62u, t);                          /* 0x0436A0 */
            return Gl_0436A4(m, r);                          /* 0x0436A4 */
        }
        wr32(m, a4 + 0x04u, 0x00043936u);                    /* 0x043920 */
        wr32(m, a4 + 0x7Cu, 0x0004454Cu);                    /* 0x043928 */
        wr16(m, a4 + 0x62u, 0x0018u);                        /* 0x043930 */
        boss_dec(m, a4 + 0x62u);                             /* 0x043936 */
        goto monitor;
    }

aim:
    {
        uint32_t dist = rd32(m, a4 + 0x80u) + rd32(m, a5 - 0x2968u) - rd32(m, a4 + 8u);
        if ((int32_t)dist < 0) dist = 0u - dist;
        if (dist <= 0x800u) {
            uint32_t target = rd32(m, a4 + 0x74u);
            uint32_t dy = (uint32_t)((int32_t)(int16_t)rd16(m, a5 - 0x7F0Au) >> 6);
            uint16_t d1w = (uint16_t)(difficulty << 8);
            uint8_t side = (uint8_t)(rd8(m, a4 + 0x78u) + 1u);
            dy += (uint32_t)(-(int32_t)d1w);
            dy += (uint32_t)((int32_t)rd32(m, target + 12u) >> 2) + 0x6000u;
            wr32(m, a4 + 0x84u, dy);
            wr8(m, a4 + 0x78u, side);
            wr32(m, a4 + 0x80u, (side & 1u) ? 0xFFFFE200u : 0x1E00u);
        }
        r->d[0] = rd32(m, a4 + 8u);
        r->d[1] = rd32(m, a4 + 12u);
        r->d[2] = rd32(m, a4 + 0x80u) + rd32(m, a5 - 0x2968u);
        r->d[3] = rd32(m, a4 + 0x84u);
        push_long(m, r, 0x000438EEu);
        if (Gl_00AFA4(m, r) < 0) return -1;
        W16(r->d[1], 0x100u);
        push_long(m, r, 0x000438F8u);
        if (Gl_04B638(m, r) < 0) return -1;
        wr32(m, a4 + 0x88u, r->d[0]);
        wr32(m, a4 + 0x8Cu, r->d[1]);
    }

monitor:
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
        uint16_t w = (uint16_t)(rd16(m, a4 + 0x68u) + 1u);
        wr16(m, a4 + 0x68u, w);
        if (w >= 0x780u) {
            if ((int16_t)rd16(m, a4 + 0x36u) > 0x923)
                wr16(m, a4 + 0x36u, 0x923u);
            wr32(m, a4 + 4u, 0x043B5Cu);
        } else if ((int16_t)rd16(m, a4 + 0x36u) <= 0x86F) {
            wr32(m, a4 + 4u, 0x043B5Cu);
        }
    }
    return boss_finish(m, r);
}
