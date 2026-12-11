/* ROM 0x043C14: stage-3 boss landing descent: adjust Z speed $20(A4), call 0x04589A or transition at Z==0, and run boss_finish 0x0444D4. */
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

/* ROM 0x04745C -> 0x04717C..0x04732C (limb 0x1B0 steering + airborne/ground tick). */
static int sGl_04745C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    if ((int16_t)rd16(m, a4 + 0x1BEu) <= (int16_t)0xFF20u) {    /* 0x04745C..0x047462 */
        wr16(m, a4 + 0x1B0u, 0u);                                   /* 0x0474A0 */
        r->a[7] += 4u;                                              /* 0x0474A4 */
        return 0;
    }

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x1DCu));             /* 0x047464 */
    r->d[1] = set_word(r->d[1], 0x0400u);                           /* 0x047468 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | 0xC0u;                      /* 0x04746C */
    push_long(m, r, 0x00047476u);                                   /* 0x047470 jsr $3a982.l */
    if (Gl_03A982(m, r) < 0) return -1;
    wr16(m, a4 + 0x1DCu, (uint16_t)r->d[0]);                        /* 0x047476 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x1DCu);        /* 0x04747A */
    r->d[1] = set_word(r->d[1], 0x0180u);                           /* 0x04747E */
    push_long(m, r, 0x00047488u);                                   /* 0x047482 jsr $4b638.l */
    if (Gl_04B638(m, r) < 0) return -1;
    int32_t dx = (int32_t)(r->d[0] - rd32(m, a4 + 0x1CCu)) >> 4;    /* 0x047488..047490 */
    int32_t dy = (int32_t)(r->d[1] - rd32(m, a4 + 0x1D0u)) >> 4;    /* 0x04748C..047492 */
    wr32(m, a4 + 0x1CCu, rd32(m, a4 + 0x1CCu) + (uint32_t)dx);
    wr32(m, a4 + 0x1D0u, rd32(m, a4 + 0x1D0u) + (uint32_t)dy);

    /* 0x04717C */
    wr32(m, a4 + 0x1C0u, rd32(m, a4 + 0x1C0u) + rd32(m, a4 + 0x1CCu));
    wr32(m, a4 + 0x1C4u, rd32(m, a4 + 0x1C4u) + rd32(m, a4 + 0x1D0u));
    wr32(m, a4 + 0x1C8u, rd32(m, a4 + 0x1C8u) + rd32(m, a4 + 0x1D4u));
    if ((int16_t)rd16(m, a4 + 0x1B2u) >= 0) {
        if (rd32(m, a4 + 0x1C8u) == 0u) {
            if (rd8(m, a4 + 0x1BAu) == 0u) {
                r->d[2] = rd32(m, a4 + 0x1C0u) - 0x800u;
                r->d[3] = rd32(m, a4 + 0x1C0u) + 0x800u;
                r->d[4] = rd32(m, a4 + 0x1C4u) - 0x4800u;
                r->d[5] = rd32(m, a4 + 0x1C4u) - 0x2000u;
                push_long(m, r, 0x000471CEu); push_long(m, r, 0x0002567Au);
                if (Gl_0256AA(m, r) < 0 || Gl_025930(m, r) < 0) return -1;
                W16(r->d[0], (uint16_t)r->d[1]);
                if ((uint16_t)r->d[1] != 0u) {
                    if (rd8(m, a4 + 0x6Fu) == 0u) {
                        W16(r->d[0], (uint16_t)r->d[0] & 0x3FFFu);
                        w = (uint16_t)(rd16(m, a4 + 0x1B2u) - (uint16_t)r->d[0]);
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
            push_long(m, r, 0x00047226u); push_long(m, r, 0x0002567Au);
            if (Gl_0256AA(m, r) < 0 || Gl_025930(m, r) < 0) return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                if (rd8(m, a4 + 0x6Fu) == 0u) {
                    W16(r->d[0], (uint16_t)r->d[0] & 0x3FFFu);
                    w = (uint16_t)(rd16(m, a4 + 0x1B2u) - (uint16_t)r->d[0]);
                    wr16(m, a4 + 0x1B2u, w);
                    if ((int16_t)w < 0) return -1;
                    if (rd8(m, a4 + 0x1BAu) == 0u && (int16_t)w <= 0x23) return -1;
                }
                if ((int16_t)rd16(m, a4 + 0x1B8u) < 0) wr16(m, a4 + 0x1B8u, 1u);
            }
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
            }
            if ((int16_t)rd16(m, a4 + 0x1B8u) < 0) wr16(m, a4 + 0x1B8u, 1u);
        }
    }
    r->d[3] = rd32(m, a4 + 0x1C8u) == 0u ? 0x002Au : 0x0030u;
    if ((int16_t)rd16(m, a4 + 0x1B8u) >= 0 && boss_dec(m, a4 + 0x1B8u) >= 0) r->d[3] = 2u;
    r->a[0] = 0x000C1438u;
    r->d[0] = rd32(m, a4 + 0x1C0u); r->d[1] = rd32(m, a4 + 0x1C4u); r->d[2] = rd32(m, a4 + 0x1C8u);
    if (r->d[2] == 0u) {
        push_long(m, r, 0x000472B6u);
        if (Gl_02D904(m, r) < 0) return -1;
    } else {
        push_long(m, r, 0x000472BEu);
        if (Gl_029AB2(m, r) < 0) return -1;
    }
    r->a[0] = 0x000C1426u;
    r->d[5] = rd8(m, a4 + 0x1BAu) == 0u ? 0u : 1u;
    r->d[0] = rd32(m, a4 + 0x1C0u); r->d[1] = rd32(m, a4 + 0x1C4u);
    r->d[2] = rd32(m, a4 + 0x1C8u);
    if (r->d[2] == 0u) {
        push_long(m, r, 0x000472E0u);
        if (Gl_02DB44(m, r) < 0) return -1;
    } else {
        r->d[2] += 0x100u;
        push_long(m, r, 0x000472EEu);
        if (Gl_029BD8(m, r) < 0) return -1;
    }
    wr16(m, a4 + 0x1BCu, (uint16_t)r->d[0]); wr16(m, a4 + 0x1BEu, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x1BBu, (uint8_t)r->d[4]);
    W16(r->d[2], rd16(m, a4 + 0x1B2u));
    if ((int16_t)(uint16_t)r->d[2] < 0) { r->a[7] += 4u; return 0; }
    r->a[0] = a4 + 0x1D8u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1BCu);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1BEu);
    r->d[5] = rd32(m, a4 + 0x1C0u); r->d[6] = rd32(m, a4 + 0x1C4u); r->d[7] = rd32(m, a4 + 0x1C8u);
    if (r->d[7] == 0u) {
        return Gl_0306E6(m, r);
    }
    r->d[2] = (((r->d[2] << 16) | (r->d[2] >> 16)) & 0xFFFF0000u) | 2u;
    W16(r->d[3], 6u);
    B8(r->d[4], rd8(m, a4 + 0x1BBu));
    return Gl_030446(m, r);
}

/* ROM 0x047A70: claw 0x90 tick. */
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

/* ROM 0x047C96: claw 0xC0 tick. */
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

/* ROM 0x0444D4..0x04487C: boss_finish. */
static int boss_finish(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t height, cb;

    push_long(m, r, 0x000444DAu);                                  /* 0x0444D4 jsr ([$7c,a4]) */
    cb = rd32(m, a4 + 0x7Cu);
    if (cb == 0x00044580u) {
        if (Gl_044580(m, r) < 0) return -1;
    } else if (cb == 0x00044560u) {
        if (Gl_044560(m, r) < 0) return -1;
    } else if (cb == 0x000445BCu) {
        if (Gl_0445BC(m, r) < 0) return -1;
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
        if ((uint16_t)r->d[1] != 0u) {
            uint16_t dmg = (uint16_t)r->d[1] & 0x3FFFu;
            W16(r->d[0], dmg);
            int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - dmg);
            wr16(m, a4 + 0x36u, (uint16_t)hp);
            if (hp < 0) return -1;
            if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
        }
        r->d[2] = rd32(m, a4 + 0x08u) - 0x1800u;
        r->d[3] = rd32(m, a4 + 0x08u) - 0x0800u;
        r->d[4] = rd32(m, a4 + 0x0Cu) - 0x4800u;
        r->d[5] = rd32(m, a4 + 0x0Cu) - 0x2000u;
        push_long(m, r, 0x00044646u); push_long(m, r, 0x0002567Au);
        if (Gl_0256AA(m, r) < 0 || Gl_025930(m, r) < 0) return -1;
        if ((uint16_t)r->d[1] != 0u) {
            uint16_t dmg = (uint16_t)r->d[1] & 0x3FFFu;
            W16(r->d[0], dmg);
            int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - dmg);
            wr16(m, a4 + 0x36u, (uint16_t)hp);
            if (hp < 0) return -1;
            if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
        }
        r->d[2] = rd32(m, a4 + 0x08u) + 0x0800u;
        r->d[3] = rd32(m, a4 + 0x08u) + 0x1800u;
        r->d[4] = rd32(m, a4 + 0x0Cu) - 0x4800u;
        r->d[5] = rd32(m, a4 + 0x0Cu) - 0x2000u;
        push_long(m, r, 0x0004468Cu); push_long(m, r, 0x0002567Au);
        if (Gl_0256AA(m, r) < 0 || Gl_025930(m, r) < 0) return -1;
        if ((uint16_t)r->d[1] != 0u) {
            uint16_t dmg = (uint16_t)r->d[1] & 0x3FFFu;
            W16(r->d[0], dmg);
            int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - dmg);
            wr16(m, a4 + 0x36u, (uint16_t)hp);
            if (hp < 0) return -1;
            if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
        }
    }

    r->a[0] = a4 + 0x3Cu;                                           /* 0x0446A8 jsr $307f4.l */
    push_long(m, r, 0x000446AEu);
    if (Gl_0307F8(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            uint16_t damage = (uint16_t)r->d[1] & 0x3FFFu;
            if (rd32(m, a4 + 0x10u) == 0u) damage >>= 2;           /* 0x0446BE..0x0446C4 */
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
            r->a[0] = 0x0C13CEu;
            push_long(m, r, 0x0004476Cu);
            if (Gl_02D904(m, r) < 0) return -1;
            r->d[0] = rd32(m, a4 + 8u); r->d[1] = rd32(m, a4 + 12u);
            r->a[0] = 0x0C13D4u;
            push_long(m, r, 0x0004477Eu);
            if (Gl_02D904(m, r) < 0) return -1;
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
        if (rd32(m, a4 + 0x10u) == 0u) {
            push_long(m, r, 0x000447E2u);
            if (Gl_030738(m, r) < 0) return -1;
        } else {
            B8(r->d[4], rd8(m, a4 + 0x44u));
            W16(r->d[2], 6u);
            push_long(m, r, 0x000447E2u);
            if (Gl_03058A(m, r) < 0) return -1;
        }
    }

    if (rd16(m, a4 + 0x0F0u) != 0u) return -1;
    if (rd16(m, a4 + 0x138u) != 0u) {
        if (rd32(m, a4 + 0x13Cu) != 0x0004688Cu) return -1;
        push_long(m, r, 0x000447FAu);
        if (Gl_04688C(m, r) < 0) return -1;
    }
    if (rd16(m, a4 + 0x180u) != 0u) return -1;
    if (rd16(m, a4 + 0x1B0u) != 0u) {
        if (rd32(m, a4 + 0x1B4u) != 0x0004745Cu) return -1;
        push_long(m, r, 0x00044812u);
        if (sGl_04745C(m, r) < 0) return -1;
    }
    if (rd16(m, a4 + 0x1E0u) != 0u) return -1;
    if (rd16(m, a4 + 0x210u) != 0u) return -1;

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

int Gl_043C14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 0x10u);                              /* 0x043C14 move.l $10(a4), d0 */

    r->d[0] = d0;
    if (d0 == 0u) {                                                 /* 0x043C18 beq.b $43c5e */
        wr32(m, a4 + 0x04u, 0x00043C6Cu);                         /* 0x043C5E move.l #$43c6c, $4(a4) */
        wr16(m, a4 + 0x62u, 0x0018u);                               /* 0x043C66 move.w #$18, $62(a4) */
        if (boss_dec(m, a4 + 0x62u) >= 0)                           /* 0x043C6C..0x043C70 */
            return boss_finish(m, r);
        return -1;
    }

    d0 >>= 4;                                                       /* 0x043C1A lsr.l #$4, d0 */
    if (d0 > 0x1C0u) {                                              /* 0x043C1C..0x043C22 */
        d0 = 0x1C0u;                                                /* 0x043C24 move.l #$1c0, d0 */
    } else if (d0 < 0x80u) {                                        /* 0x043C2C..0x043C32 */
        d0 = 0x80u;                                                 /* 0x043C34 move.l #$80, d0 */
    }
    d0 = (uint32_t)(((int32_t)d0 - (int32_t)rd32(m, a4 + 0x20u)) >> 3); /* 0x043C3A..0x043C3E */
    uint32_t v20 = rd32(m, a4 + 0x20u) + d0;                        /* 0x043C40 add.l d0, $20(a4) */
    wr32(m, a4 + 0x20u, v20);
    r->d[0] = v20;                                                  /* 0x043C44 move.l $20(a4), d0 */
    int32_t rem = (int32_t)rd32(m, a4 + 0x10u) - (int32_t)v20;      /* 0x043C48 sub.l d0, $10(a4) */
    wr32(m, a4 + 0x10u, (uint32_t)rem);
    if (rem >= 0) {                                                 /* 0x043C4C bmi.b $43c56 */
        push_long(m, r, 0x00043C52u);                               /* 0x043C4E jsr $4589a(pc) */
        if (Gl_04589A(m, r) < 0) return -1;
    } else {
        wr32(m, a4 + 0x10u, 0u);                                    /* 0x043C56 clr.l $10(a4) */
    }
    return boss_finish(m, r);                                       /* 0x043C52/0x043C5A bra.w $444d4 */
}
