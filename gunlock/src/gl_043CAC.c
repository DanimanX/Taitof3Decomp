/* ROM 0x043CAC: decrement stage-3 boss phase timer +0x62; when >= 0 tick 0x0444D4, else reset phase counters and transition via 0x043D8E into 0x043DBE. */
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
    push_long(m, r, 0x02567Au);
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

static int boss_finish_43cac(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t height, cb;

    push_long(m, r, 0x000444DAu);
    cb = rd32(m, a4 + 0x7Cu);
    if (cb == 0x00044580u) {
        if (Gl_044580(m, r) < 0) return -1;
    } else if (cb == 0x000445DAu) {
        r->d[0] = rd32(m, a4 + 0x18u); r->d[1] = rd32(m, a4 + 0x1Cu);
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
        r->d[2] = rd32(m, a4 + 8u) - 0x1800u; r->d[3] = rd32(m, a4 + 8u) - 0x0800u;
        r->d[4] = rd32(m, a4 + 12u) - 0x4800u; r->d[5] = rd32(m, a4 + 12u) - 0x2000u;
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
        r->d[2] = rd32(m, a4 + 8u) + 0x0800u; r->d[3] = rd32(m, a4 + 8u) + 0x1800u;
        r->d[4] = rd32(m, a4 + 12u) - 0x4800u; r->d[5] = rd32(m, a4 + 12u) - 0x2000u;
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
            if (rd32(m, a4 + 0x10u) == 0u) damage >>= 2;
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
        if (height == 0u) { push_long(m, r, 0x000447E2u); if (Gl_030738(m, r) < 0) return -1; }
        else { B8(r->d[4], rd8(m, a4 + 0x44u)); W16(r->d[2], 6u); push_long(m, r, 0x000447E2u); if (Gl_03058A(m, r) < 0) return -1; }
    }

    if (rd16(m, a4 + 0x0F0u) != 0u) return -1;
    if (rd16(m, a4 + 0x138u) != 0u) {
        uint32_t fn = rd32(m, a4 + 0x13Cu);
        if (fn != 0x0004688Cu) return -1;
        push_long(m, r, 0x000447F4u);
        if (Gl_04688C(m, r) < 0) return -1;
    }
    if (rd16(m, a4 + 0x180u) != 0u) return -1;
    if (rd16(m, a4 + 0x1B0u) != 0u) {
        uint32_t fn = rd32(m, a4 + 0x1B4u);
        if (fn != 0x0004745Cu) return -1;
        push_long(m, r, 0x0004480Au);
        if (Gl_04745C(m, r) < 0) return -1;
    }
    if (rd16(m, a4 + 0x1E0u) | rd16(m, a4 + 0x210u))
        return -1;
    {
        uint32_t fn = rd32(m, a4 + 0x94u);
        push_long(m, r, 0x00044830u);
        if (fn != 0x00047A70u) return -1;
        if (sGl_047A70(m, r) < 0) return -1;
    }
    {
        uint32_t fn = rd32(m, a4 + 0xC4u);
        push_long(m, r, 0x00044836u);
        if (fn == 0x00047C6Cu) {
            uint32_t e4 = rd32(m, a4 + 0xE4u) + 0xFFFFFF40u;
            wr32(m, a4 + 0xE4u, e4);
            if ((int32_t)e4 <= 0x2800) {
                wr32(m, a4 + 0xE4u, 0x2800u);
                wr32(m, a4 + 0xC4u, 0x00047C96u);
                wr16(m, a4 + 0xC0u, 2u);
            }
            if (sGl_047C96(m, r) < 0) return -1;
        } else if (fn == 0x00047C96u) {
            if (sGl_047C96(m, r) < 0) return -1;
        } else {
            return -1;
        }
    }

    if (rd16(m, a4 + 0x2C0u) != 0u) return -1;
    if (rd16(m, a4 + 0x240u) != 0u) { push_long(m, r, 0x00044852u); if (Gl_0453E0(m, r) < 0) return -1; }
    if (rd16(m, a4 + 0x260u) != 0u) { push_long(m, r, 0x00044860u); if (Gl_045542(m, r) < 0) return -1; }
    if (rd16(m, a4 + 0x280u) != 0u) { push_long(m, r, 0x0004486Eu); if (Gl_04569A(m, r) < 0) return -1; }
    if (rd16(m, a4 + 0x2A0u) != 0u) { push_long(m, r, 0x0004487Cu); if (Gl_0457F2(m, r) < 0) return -1; }
    r->a[7] += 4u;
    return 0;
}

int Gl_043CAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    if (boss_dec(m, a4 + 0x62u) >= 0) {                /* 0x043CAC subq.w #$1,$62(a4) ; 0x043CB0 bpl.w $444d4 */
        return boss_finish_43cac(m, r);
    }

    wr16(m, a4 + 0x68u, 0u);                            /* 0x043CB4 clr.w $68(a4) */
    wr16(m, a4 + 0x66u, 0xFFFFu);                       /* 0x043CB8 move.w #$ffff,$66(a4) */

    /* 0x043CBE bra.w $43d8e */
    wr32(m, a4 + 4u, 0x00043DBEu);                      /* 0x043D8E */
    wr32(m, a4 + 0x7Cu, 0x00044580u);                   /* 0x043D96 */
    int32_t v0 = (int32_t)rd32(m, a4 + 0x18u) >> 2;     /* 0x043D9E..0x043DA4 */
    int32_t v1 = (int32_t)rd32(m, a4 + 0x1Cu) >> 2;     /* 0x043DA6 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) - (uint32_t)v0); /* 0x043DA8 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) - (uint32_t)v1); /* 0x043DAC */
    r->d[1] = (uint32_t)v1;
    uint16_t d0w = (uint16_t)(0u - rd16(m, a5 - 0x5CF0u) + 0x28u); /* 0x043DB0..0x043DB6 */
    W16(r->d[0], d0w);
    wr16(m, a4 + 0x62u, d0w);                           /* 0x043DBA */
    return Gl_043DBE(m, r);                             /* 0x043DBE fall-through */
}
