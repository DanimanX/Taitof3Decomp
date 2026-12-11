/* ROM 0x043DBE: stage-3 boss volley timer. Decrements A4+0x62; while it is
 * still >= 0 it jumps to the shared boss dispatch tail 0x044304. When it
 * expires and the boss height A4+0x24 is inside [-0x70,0x70] it advances the
 * phase word A4+0x66 (0..5, and 0/3 reload the 0x38-frame idle via 0x044FC4);
 * otherwise it re-arms the volley timer from the difficulty, stores 0xFF in
 * A4+0x6E (the 2-frame weapon selector) and, if the limbs A4+0xC2/A4+0x92 are
 * alive, counts A4+0x64 down and enters the twin-fire body at 0x043E6A.
 *
 * The 0x044304 tail and the 0x0444D4 finish body are not functions.tsv entries,
 * so they are carried here exactly as in src/gl_043E0C.c. */
/* ROM 0x043E0C (helper copy of src/gl_043E0C.c): stage-3 boss phase-1 idle tick: decrement the wait timer at
 * A4+0x62 and then either enter the shared boss dispatch tail 0x044304 (timer
 * still >= 0), switch to the laser sequence 0x0440D2 (phase word A4+0x66 == 3)
 * or hand over to the next handler (0x043F72).
 *
 * The 0x044304 tail and the 0x0444D4 "boss finish" body it falls into belong to
 * the shared boss framework and are not separate functions.tsv entries, so they
 * are carried here as static helpers (same code as src/gl_0440D2.c). */
#include "gl_auto.h"

#define W16(reg, v) do { (reg) = ((reg) & 0xFFFF0000u) | (uint16_t)(v); } while (0)
#define B8(reg, v)  do { (reg) = ((reg) & 0xFFFFFF00u) | (uint8_t)(v); } while (0)

static int16_t boss_dec(const f3mem_t *m, uint32_t addr)
{
    uint16_t value = (uint16_t)(rd16(m, addr) - 1u);
    wr16(m, addr, value);
    return (int16_t)value;
}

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

static int boss_ground_hits(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t hit, hp;
    for (unsigned part = 0; part < 3u; ++part) {
        if (part == 0u) {
            push_long(m, r, 0x00044600u);
            if (Gl_025632(m, r) < 0) return -1;
        } else {
            uint32_t x = rd32(m, a4 + 8u), y = rd32(m, a4 + 12u);
            r->d[2] = part == 1u ? x - 0x1800u : x + 0x800u;
            r->d[3] = part == 1u ? x - 0x800u : x + 0x1800u;
            r->d[4] = y - 0x4800u;
            r->d[5] = y - 0x2000u;
            push_long(m, r, part == 1u ? 0x00044646u : 0x0004468Cu);
            push_long(m, r, 0x0002567Au);
            if (Gl_0256AA(m, r) < 0) return -1;
            if (Gl_025930(m, r) < 0) return -1;
        }
        hit = (uint16_t)r->d[1];
        W16(r->d[0], hit);
        if (hit == 0u) continue;
        W16(r->d[0], hit & 0x3FFFu);
        hp = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]);
        wr16(m, a4 + 0x36u, hp);
        if ((int16_t)hp < 0) return -1;
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
    }
    return 0;
}

static int sGl_047A70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0xB4u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xB8u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xBCu);
    wr32(m, a4 + 0x9Cu, r->d[0]); wr32(m, a4 + 0xA0u, r->d[1]); wr32(m, a4 + 0xA4u, r->d[2]);
    if (rd32(m, a4 + 0xA4u) == 0u && (int16_t)rd16(m, a4 + 0x36u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0x92u) >= 0) {
            r->d[2] = rd32(m, a4 + 0x9Cu) - 0x1000u; r->d[3] = rd32(m, a4 + 0x9Cu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xA0u) - 0x2000u; r->d[5] = rd32(m, a4 + 0xA0u) + 0x2000u;
            push_long(m, r, 0x00047AC8u); push_long(m, r, 0x0002567Au);
            if (Gl_0256AA(m, r) < 0) return -1;
            if (Gl_025930(m, r) < 0) return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                W16(r->d[0], (uint16_t)r->d[0] & 0x3FFFu);
                w = (uint16_t)(rd16(m, a4 + 0x92u) - (uint16_t)r->d[0]);
                wr16(m, a4 + 0x92u, w);
                if ((int16_t)w < 0) return -1;
                if ((int16_t)rd16(m, a4 + 0x98u) < 0) wr16(m, a4 + 0x98u, 1u);
            }
        } else {
            r->d[2] = rd32(m, a4 + 0x9Cu) - 0x1000u; r->d[3] = rd32(m, a4 + 0x9Cu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xA0u) - 0x0800u; r->d[5] = rd32(m, a4 + 0xA0u) + 0x2000u;
            push_long(m, r, 0x00047B04u); push_long(m, r, 0x0002567Au);
            if (Gl_0256AA(m, r) < 0) return -1;
            if (Gl_025930(m, r) < 0) return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                W16(r->d[0], (uint16_t)r->d[0] & 0x3FFFu);
                w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]);
                wr16(m, a4 + 0x36u, (int16_t)w >= 0 ? w : 0u);
                if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
                if ((int16_t)rd16(m, a4 + 0x98u) < 0) wr16(m, a4 + 0x98u, 1u);
            }
        }
    }
    r->d[3] = rd32(m, a4 + 0xA4u) == 0u ? 0x002Au : 0x0030u;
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
    uint16_t w;
    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0xE4u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xE8u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xECu);
    wr32(m, a4 + 0xCCu, r->d[0]); wr32(m, a4 + 0xD0u, r->d[1]); wr32(m, a4 + 0xD4u, r->d[2]);
    if (rd32(m, a4 + 0xD4u) == 0u && (int16_t)rd16(m, a4 + 0x36u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0xC2u) >= 0) {
            r->d[2] = rd32(m, a4 + 0xCCu) - 0x1000u; r->d[3] = rd32(m, a4 + 0xCCu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xD0u) - 0x2000u; r->d[5] = rd32(m, a4 + 0xD0u) + 0x2000u;
            push_long(m, r, 0x00047CEEu); push_long(m, r, 0x0002567Au);
            if (Gl_0256AA(m, r) < 0) return -1;
            if (Gl_025930(m, r) < 0) return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                W16(r->d[0], (uint16_t)r->d[0] & 0x3FFFu);
                w = (uint16_t)(rd16(m, a4 + 0xC2u) - (uint16_t)r->d[0]);
                wr16(m, a4 + 0xC2u, w);
                if ((int16_t)w < 0) return -1;
                if ((int16_t)rd16(m, a4 + 0xC8u) < 0) wr16(m, a4 + 0xC8u, 1u);
            }
        } else {
            r->d[2] = rd32(m, a4 + 0xCCu) - 0x1000u; r->d[3] = rd32(m, a4 + 0xCCu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xD0u) - 0x0800u; r->d[5] = rd32(m, a4 + 0xD0u) + 0x2000u;
            push_long(m, r, 0x00047D2Au); push_long(m, r, 0x0002567Au);
            if (Gl_0256AA(m, r) < 0) return -1;
            if (Gl_025930(m, r) < 0) return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                W16(r->d[0], (uint16_t)r->d[0] & 0x3FFFu);
                w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]);
                wr16(m, a4 + 0x36u, (int16_t)w >= 0 ? w : 0u);
                if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
                if ((int16_t)rd16(m, a4 + 0xC8u) < 0) wr16(m, a4 + 0xC8u, 1u);
            }
        }
    }
    r->d[3] = rd32(m, a4 + 0xD4u) == 0u ? 0x002Au : 0x0030u;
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

static int sub_0444D4_finish(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t height;

    push_long(m, r, 0x000444DAu);
    if (Gl_044580(m, r) < 0) return -1;
    if (rd32(m, a4 + 0x10u) == 0u && (int16_t)rd16(m, a4 + 0x36u) >= 0) {
        if (boss_ground_hits(m, r) != 0) return -1;
    }

    r->a[0] = a4 + 0x3Cu;
    push_long(m, r, 0x000446AEu);
    if (Gl_0307F8(m, r) < 0) return -1;
    if (rd8(m, a4 + 0x3Eu) != 0u) r->a[1] = r->a[5] + 0x6248u;
    else if (rd8(m, a4 + 0x3Cu) != 0u) r->a[1] = r->a[5] + 0x5448u;
    if ((uint16_t)r->d[1] != 0u && rd8(m, a4 + 0x6Fu) == 0u) {
        uint16_t damage = (uint16_t)r->d[1] & 0x3FFFu;
        if (rd32(m, a4 + 0x10u) == 0u) damage >>= 2;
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
    r->d[3] = height == 0u ? 0x2Au : 0x30u;
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0 && boss_dec(m, a4 + 0x3Au) >= 0) r->d[3] = 2u;

    if (height == 0u && rd8(m, a4 + 0x6Du) != 0u && (rd8(m, a4 + 0x61u) & 2u)) {
        r->d[0] = rd32(m, a4 + 8u); r->d[1] = rd32(m, a4 + 12u); r->a[0] = 0x0C13CEu;
        push_long(m, r, 0x04476Cu); if (Gl_02D904(m, r) < 0) return -1;
        r->d[0] = rd32(m, a4 + 8u); r->d[1] = rd32(m, a4 + 12u); r->a[0] = 0x0C13D4u;
        push_long(m, r, 0x04477Eu); if (Gl_02D904(m, r) < 0) return -1;
    }
    for (unsigned side = 0; side < 2u; ++side) {
        W16(r->d[5], (int16_t)rd16(m, a4 + 0x36u) < 0 ? 1u : 0u);
        r->d[0] = rd32(m, a4 + 8u); r->d[1] = rd32(m, a4 + 12u);
        r->a[0] = side == 0u ? 0x0C13B6u : 0x0C13C2u;
        if (height != 0u) {
            r->d[2] = height;
            push_long(m, r, side == 0u ? 0x04472Cu : 0x044748u);
            if (Gl_029BD8(m, r) < 0) return -1;
        } else {
            push_long(m, r, side == 0u ? 0x04479Au : 0x0447B6u);
            if (Gl_02DB44(m, r) < 0) return -1;
        }
    }
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]); wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);
    if ((int16_t)rd16(m, a4 + 0x36u) >= 0) {
        if (height == 0u) { push_long(m, r, 0x000447D2u); if (Gl_030738(m, r) < 0) return -1; }
        else { B8(r->d[4], rd8(m, a4 + 0x44u)); W16(r->d[2], 6u); push_long(m, r, 0x000447E2u); if (Gl_03058A(m, r) < 0) return -1; }
    }

    if (rd16(m, a4 + 0x0F0u) | rd16(m, a4 + 0x138u) | rd16(m, a4 + 0x180u) |
        rd16(m, a4 + 0x1B0u) | rd16(m, a4 + 0x1E0u) | rd16(m, a4 + 0x210u)) return -1;
    /* 0x044830 jsr ([$c4,a4]) / 0x04483E jsr ([$2c8,a4]): the boss's two
     * sub-object ticks.  The captured A4+0xC4 / A4+0x2C8 pointers select the
     * 0x047A70 and 0x047C96 step drivers, in that order. */
    push_long(m, r, 0x00044836u);
    if (sGl_047A70(m, r) < 0) return -1;
    push_long(m, r, 0x00044836u);
    if (sGl_047C96(m, r) < 0) return -1;

    if (rd16(m, a4 + 0x2C0u) != 0u) {                    /* 0x044836, 0x04483A */
        uint32_t pc = rd32(m, a4 + 0x2C8u);
        push_long(m, r, 0x00044844u);                    /* 0x04483E jsr ([$2c8,a4]) */
        if (pc == 0x00044FE8u) {
            if (Gl_044FE8(m, r) < 0) return -1;
        } else if (pc == 0x0004508Cu && rd8(m, a4 + 0x6Du) == 0u) {
            wr32(m, a4 + 0x2C8u, 0x000450A2u);
            wr16(m, a4 + 0x2C2u, 0u);
            wr16(m, a4 + 0x2C4u, 0u);
            if (Gl_0450A2(m, r) < 0) return -1;
        } else {
            /* other part handlers (no capture reaches it yet, not counted) */
            return -1;
        }
    }
    /* 0x044844..0x044876: the four optional part ticks, all inactive here */
    if (rd16(m, a4 + 0x240u) | rd16(m, a4 + 0x260u) | rd16(m, a4 + 0x280u) | rd16(m, a4 + 0x2A0u))
        return -1;
    r->a[7] += 4u;                                      /* 0x04487C rts */
    return 0;
}

/* ROM 0x044304: shared boss dispatch tail entered by a jmp from the phase
 * handlers: bump A4+0x68, sample the boss state via 0x0444DE and, when the
 * sampled bits are clear, run the sub-object at A4+0x7C (0x044580) and the
 * shared finish body. */
static int sub_044304(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    wr16(m, a4 + 0x068u, (uint16_t)(rd16(m, a4 + 0x068u) + 1u)); /* 0x044304 addq.w #1,$68(a4) */
    push_long(m, r, 0x0004430Cu);                   /* 0x044308 jsr $444de(pc) */
    if (Gl_0444DE(m, r) < 0) return -1;
    w = (uint16_t)r->d[0] & 0x00C0u;                /* 0x04430C andi.w #$c0,d0 */
    W16(r->d[0], w);
    if (w != 0u) {                                  /* 0x044310 beq.w $444d4 (not counted) */
        w = (uint16_t)((w >> 6) - 1u);
        W16(r->d[0], w);
        r->a[0] = 0x00044326u;
        wr32(m, a4 + 4u, rd32(m, r->a[0] + (uint32_t)(int16_t)w * 4u));
    }
    return sub_0444D4_finish(m, r);                 /* 0x0444D4 */
}

static int sub_043E0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    w = (uint16_t)(rd16(m, a4 + 0x62u) - 1u);       /* 0x043E0C subq.w #1,$62(a4) */
    wr16(m, a4 + 0x62u, w);

    if ((w & 0x8000u) == 0u) {                      /* 0x043E10 bpl.w $44304 */
        return sub_044304(m, r);                    /* tail-jump, no return address pushed */
    }

    if (rd16(m, a4 + 0x66u) == 3u) {                /* 0x043E14, 0x043E1A beq.w $440d2 */
        return Gl_0440D2(m, r);                     /* 0x0440D2 is its own function entry */
    }

    if ((int16_t)rd16(m, a4 + 0xC2u) < 0) {         /* 0x043E1E, 0x043E22 bmi.w $43f72 */
        return Gl_043F72(m, r);                     /* 0x043F72 is its own function entry */
    }

    if ((int16_t)rd16(m, a4 + 0x92u) < 0) {         /* 0x043E26, 0x043E2A bmi.w $43f72 */
        return Gl_043F72(m, r);
    }

    /* 0x043E2E onward (re-arm timer + 0x04418A): no capture reaches it yet, not counted */
    return -1;
}

int Gl_043DBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t w, d0;

    w = (uint16_t)(rd16(m, a4 + 0x62u) - 1u);            /* 0x043DBE subq.w #$1, $62(a4) */
    wr16(m, a4 + 0x62u, w);
    if ((w & 0x8000u) == 0u)                             /* 0x043DC2 bpl.w $44304 */
        return sub_044304(m, r);

    if ((int16_t)rd16(m, a4 + 0x24u) < (int16_t)0xFF90u)  /* 0x043DC6 cmpi.w #$ff90, $24(a4) ; blt.w $43cc2 */
        return -1;                                       /* 0x043CC2 (no capture reaches it yet, not counted) */
    if ((int16_t)rd16(m, a4 + 0x24u) > 0x0070)            /* 0x043DD0 cmpi.w #$70, $24(a4) ; bgt.w $43cc2 */
        return -1;                                       /* 0x043CC2 (no capture reaches it yet, not counted) */

    w = (uint16_t)(rd16(m, a4 + 0x66u) + 1u);            /* 0x043DDA addq.w #$1, $66(a4) */
    wr16(m, a4 + 0x66u, w);
    if ((int16_t)w >= 6) {                               /* 0x043DDE cmpi.w #$6, $66(a4) ; blt.b $43dea */
        w = 0u;
        wr16(m, a4 + 0x66u, 0u);                         /* 0x043DE6 clr.w $66(a4) */
    }
    d0 = w;                                              /* 0x043DEA move.w $66(a4), d0 */
    if (d0 != 0u && d0 != 3u)                            /* 0x043DEE beq / 0x043DF0 cmpi.w #$3, d0 ; bne $43e1e */
        goto volley;

    wr32(m, a4 + 0x04u, 0x00043E0Cu);                    /* 0x043DF6 move.l #$43e0c, $4(a4) */
    wr8(m, a4 + 0x6Du, 0xFFu);                           /* 0x043DFE st.b $6d(a4) */
    push_long(m, r, 0x00043E06u);                        /* 0x043E02 jsr $44fc4(pc) */
    if (Gl_044FC4(m, r) < 0) return -1;
    wr16(m, a4 + 0x62u, 0x0038u);                        /* 0x043E06 move.w #$38, $62(a4) */
    return sub_043E0C(m, r);                             /* 0x043E0C (fall-through into 0x043E0C) */

volley:
    if ((int16_t)rd16(m, a4 + 0xC2u) < 0)                /* 0x043E1E tst.w $c2(a4) ; bmi.w $43f72 */
        return Gl_043F72(m, r);
    if ((int16_t)rd16(m, a4 + 0x92u) < 0)                /* 0x043E26 tst.w $92(a4) ; bmi.w $43f72 */
        return Gl_043F72(m, r);

    wr32(m, a4 + 0x04u, 0x00043E6Au);                    /* 0x043E2E move.l #$43e6a, $4(a4) */
    d0 = (uint16_t)(rd16(m, a5 - 0x5CF0u) + 1u);         /* 0x043E36..0x043E3A */
    d0 = (uint16_t)(d0 >> 1);                            /* 0x043E3C lsr.w #$1, d0 */
    d0 = (uint16_t)(d0 & 0x000Cu);                       /* 0x043E3E andi.w #$c, d0 */
    d0 = (uint16_t)(d0 + 0x000Cu);                       /* 0x043E42 addi.w #$c, d0 */
    wr16(m, a4 + 0x64u, d0);                             /* 0x043E46 move.w d0, $64(a4) */
    wr8(m, a4 + 0x6Eu, 0xFFu);                           /* 0x043E4A move.b #$ff, $6e(a4) */

    /* 0x043E50 */
    w = (uint16_t)(rd16(m, a4 + 0x64u) - 1u);            /* 0x043E50 subq.w #$1, $64(a4) */
    wr16(m, a4 + 0x64u, w);
    if ((w & 0x8000u) != 0u)                             /* 0x043E54 bmi.w $4418a */
        return -1;                                       /* 0x04418A (no capture reaches it yet, not counted) */
    d0 = (uint16_t)(rd16(m, a5 - 0x5CF0u) + 1u);         /* 0x043E58..0x043E5C */
    d0 = (uint16_t)(d0 >> 2);                            /* 0x043E5E lsr.w #$2, d0 */
    d0 = (uint16_t)(0u - d0);                            /* 0x043E60 neg.w d0 */
    d0 = (uint16_t)(d0 + 8u);                            /* 0x043E62 addi.w #$8, d0 */
    wr16(m, a4 + 0x62u, d0);                             /* 0x043E66 move.w d0, $62(a4) */

    /* 0x043E6A */
    if ((int16_t)rd16(m, a4 + 0x24u) <= (int16_t)0xFF90u) /* 0x043E6A cmpi.w #$ff90 ; ble.w $43f54 */
        return -1;                                       /* 0x043F54 (no capture reaches it yet, not counted) */
    if ((int16_t)rd16(m, a4 + 0x24u) >= 0x0070)          /* 0x043E74 cmpi.w #$70 ; bge.w $43f54 */
        return -1;                                       /* 0x043F54 (no capture reaches it yet, not counted) */
    w = (uint16_t)(rd16(m, a4 + 0x62u) - 1u);            /* 0x043E7E subq.w #$1, $62(a4) */
    wr16(m, a4 + 0x62u, w);
    if ((w & 0x8000u) == 0u)                             /* 0x043E82 bpl.w $44304 */
        return sub_044304(m, r);

    /* 0x043E86: jump table on (++A4+0x6E)&3, not reached by the captures yet */
    return -1;
}
