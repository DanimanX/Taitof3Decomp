/* ROM 0x043F50: branch back into stage-3 boss volley loop 0x043E50, decrementing A4+0x64 and running the shared boss dispatch tail 0x044304. */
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
            push_long(m, r, r->d[1]);
            push_long(m, r, r->d[0]);
            r->d[2] = rd32(m, a5 - 0x34E4u);
            r->d[3] = rd32(m, a5 - 0x34E0u);
            push_long(m, r, 0x0003A912u);
            if (Gl_00B7B6(m, r) < 0)
                return -1;
            W16(r->d[4], r->d[1]);
            r->d[0] = rd32(m, r->a[7]);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            r->d[2] = rd32(m, a5 - 0x33E4u);
            r->d[3] = rd32(m, a5 - 0x33E0u);
            push_long(m, r, 0x0003A924u);
            if (Gl_00B7B6(m, r) < 0)
                return -1;
            if ((uint16_t)r->d[1] > (uint16_t)r->d[4]) {
                W16(r->d[1], r->d[4]);
                r->a[1] = a5 - 0x34ECu;
            }
        }
    }
    r->a[7] += 4u;
    return 0;
}

static int sGl_047A70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0xB4u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xB8u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xBCu);
    wr32(m, a4 + 0x9Cu, r->d[0]);
    wr32(m, a4 + 0xA0u, r->d[1]);
    wr32(m, a4 + 0xA4u, r->d[2]);
    if (rd32(m, a4 + 0xA4u) == 0u && (int16_t)rd16(m, a4 + 0x36u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0x92u) >= 0) {
            r->d[2] = rd32(m, a4 + 0x9Cu) - 0x1000u;
            r->d[3] = rd32(m, a4 + 0x9Cu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xA0u) - 0x2000u;
            r->d[5] = rd32(m, a4 + 0xA0u) + 0x2000u;
            push_long(m, r, 0x00047AC8u);
            push_long(m, r, 0x0002567Au);
            if (Gl_0256AA(m, r) < 0 || Gl_025930(m, r) < 0)
                return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                W16(r->d[0], (uint16_t)r->d[0] & 0x3FFFu);
                w = (uint16_t)(rd16(m, a4 + 0x92u) - (uint16_t)r->d[0]);
                wr16(m, a4 + 0x92u, w);
                if ((int16_t)w < 0)
                    return -1;
                if ((int16_t)rd16(m, a4 + 0x98u) < 0)
                    wr16(m, a4 + 0x98u, 1u);
            }
        } else {
            r->d[2] = rd32(m, a4 + 0x9Cu) - 0x1000u;
            r->d[3] = rd32(m, a4 + 0x9Cu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xA0u) - 0x0800u;
            r->d[5] = rd32(m, a4 + 0xA0u) + 0x2000u;
            push_long(m, r, 0x00047B04u);
            push_long(m, r, 0x0002567Au);
            if (Gl_0256AA(m, r) < 0 || Gl_025930(m, r) < 0)
                return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                W16(r->d[0], (uint16_t)r->d[0] & 0x3FFFu);
                w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]);
                wr16(m, a4 + 0x36u, (int16_t)w >= 0 ? w : 0u);
                if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
                    wr16(m, a4 + 0x3Au, 1u);
                if ((int16_t)rd16(m, a4 + 0x98u) < 0)
                    wr16(m, a4 + 0x98u, 1u);
            }
        }
    }
    r->d[3] = rd32(m, a4 + 0xA4u) == 0u ? 0x002Au : 0x0030u;
    r->a[0] = 0x000C13DAu;
    if ((int16_t)rd16(m, a4 + 0x92u) >= 0) {
        r->d[5] = 0u;
        if ((int16_t)rd16(m, a4 + 0x98u) >= 0 && boss_dec(m, a4 + 0x98u) >= 0)
            r->d[3] = 2u;
    } else {
        r->d[5] = 1u;
        if (rd16(m, a4 + 0x3Au) == 0u)
            r->d[3] = 2u;
    }
    r->d[0] = rd32(m, a4 + 0x9Cu) + 0x2000u;
    r->d[1] = rd32(m, a4 + 0xA0u);
    r->d[2] = rd32(m, a4 + 0xA4u);
    if (r->d[2] == 0u)
        return Gl_02DB44(m, r);
    return Gl_029BD8(m, r);
}

static int sGl_047C96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0xE4u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xE8u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xECu);
    wr32(m, a4 + 0xCCu, r->d[0]);
    wr32(m, a4 + 0xD0u, r->d[1]);
    wr32(m, a4 + 0xD4u, r->d[2]);
    if (rd32(m, a4 + 0xD4u) == 0u && (int16_t)rd16(m, a4 + 0x36u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0xC2u) >= 0) {
            r->d[2] = rd32(m, a4 + 0xCCu) - 0x1000u;
            r->d[3] = rd32(m, a4 + 0xCCu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xD0u) - 0x2000u;
            r->d[5] = rd32(m, a4 + 0xD0u) + 0x2000u;
            push_long(m, r, 0x00047CEEu);
            push_long(m, r, 0x0002567Au);
            if (Gl_0256AA(m, r) < 0 || Gl_025930(m, r) < 0)
                return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                W16(r->d[0], (uint16_t)r->d[0] & 0x3FFFu);
                w = (uint16_t)(rd16(m, a4 + 0xC2u) - (uint16_t)r->d[0]);
                wr16(m, a4 + 0xC2u, w);
                if ((int16_t)w < 0)
                    return -1;
                if ((int16_t)rd16(m, a4 + 0xC8u) < 0)
                    wr16(m, a4 + 0xC8u, 1u);
            }
        } else {
            r->d[2] = rd32(m, a4 + 0xCCu) - 0x1000u;
            r->d[3] = rd32(m, a4 + 0xCCu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xD0u) - 0x0800u;
            r->d[5] = rd32(m, a4 + 0xD0u) + 0x2000u;
            push_long(m, r, 0x00047D2Au);
            push_long(m, r, 0x0002567Au);
            if (Gl_0256AA(m, r) < 0 || Gl_025930(m, r) < 0)
                return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                W16(r->d[0], (uint16_t)r->d[0] & 0x3FFFu);
                w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]);
                wr16(m, a4 + 0x36u, (int16_t)w >= 0 ? w : 0u);
                if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
                    wr16(m, a4 + 0x3Au, 1u);
                if ((int16_t)rd16(m, a4 + 0xC8u) < 0)
                    wr16(m, a4 + 0xC8u, 1u);
            }
        }
    }
    r->d[3] = rd32(m, a4 + 0xD4u) == 0u ? 0x002Au : 0x0030u;
    r->a[0] = 0x000C13E6u;
    if ((int16_t)rd16(m, a4 + 0xC2u) >= 0) {
        r->d[5] = 0u;
        if ((int16_t)rd16(m, a4 + 0xC8u) >= 0 && boss_dec(m, a4 + 0xC8u) >= 0)
            r->d[3] = 2u;
    } else {
        r->d[5] = 1u;
        if (rd16(m, a4 + 0x3Au) == 0u)
            r->d[3] = 2u;
    }
    r->d[0] = rd32(m, a4 + 0xCCu) - 0x2000u;
    r->d[1] = rd32(m, a4 + 0xD0u);
    r->d[2] = rd32(m, a4 + 0xD4u);
    if (r->d[2] == 0u)
        return Gl_02DB44(m, r);
    return Gl_029BD8(m, r);
}

static int sub_0444D4_finish(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t height;

    push_long(m, r, 0x000444DAu);                 /* 0x0444D4 jsr ([$7c,a4]) -> 0x044560 */
    if (Gl_044560(m, r) < 0)
        return -1;
    if (rd32(m, a4 + 0x10u) == 0u && (int16_t)rd16(m, a4 + 0x36u) >= 0)
        return -1; /* 0x044600 (no capture reaches it yet, not counted) */

    r->a[0] = a4 + 0x3Cu;
    push_long(m, r, 0x000446AEu);
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if (rd8(m, a4 + 0x3Eu) != 0u)
        r->a[1] = r->a[5] + 0x6248u;
    else if (rd8(m, a4 + 0x3Cu) != 0u)
        r->a[1] = r->a[5] + 0x5448u;
    if ((uint16_t)r->d[1] != 0u && rd8(m, a4 + 0x6Fu) == 0u) {
        uint16_t damage = (uint16_t)r->d[1] & 0x3FFFu;
        if (rd32(m, a4 + 0x10u) == 0u)
            damage >>= 2;
        W16(r->d[0], damage);
        int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - damage);
        wr16(m, a4 + 0x36u, hp < 0x7BB ? 0x7BBu : (uint16_t)hp);
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
            wr16(m, a4 + 0x3Au, 1u);
    }

    push_long(m, r, 0x000446EAu);
    if (sGl_03A8EA(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x74u, r->a[1]);
    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u));
    height = rd32(m, a4 + 0x10u);
    r->d[3] = height == 0u ? 0x2Au : 0x30u;
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0 && boss_dec(m, a4 + 0x3Au) >= 0)
        r->d[3] = 2u;

    if (height == 0u && rd8(m, a4 + 0x6Du) != 0u && (rd8(m, a4 + 0x61u) & 2u)) {
        r->d[0] = rd32(m, a4 + 8u);
        r->d[1] = rd32(m, a4 + 12u);
        r->a[0] = 0x0C13CEu;
        push_long(m, r, 0x04476Cu);
        if (Gl_02D904(m, r) < 0)
            return -1;
        r->d[0] = rd32(m, a4 + 8u);
        r->d[1] = rd32(m, a4 + 12u);
        r->a[0] = 0x0C13D4u;
        push_long(m, r, 0x04477Eu);
        if (Gl_02D904(m, r) < 0)
            return -1;
    }
    for (unsigned side = 0; side < 2u; ++side) {
        W16(r->d[5], (int16_t)rd16(m, a4 + 0x36u) < 0 ? 1u : 0u);
        r->d[0] = rd32(m, a4 + 8u);
        r->d[1] = rd32(m, a4 + 12u);
        r->a[0] = side == 0u ? 0x0C13B6u : 0x0C13C2u;
        if (height != 0u) {
            r->d[2] = height;
            push_long(m, r, side == 0u ? 0x04472Cu : 0x044748u);
            if (Gl_029BD8(m, r) < 0)
                return -1;
        } else {
            push_long(m, r, side == 0u ? 0x04479Au : 0x0447B6u);
            if (Gl_02DB44(m, r) < 0)
                return -1;
        }
    }
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);
    if ((int16_t)rd16(m, a4 + 0x36u) >= 0) {
        if (height == 0u) {
            push_long(m, r, 0x000447D2u);
            if (Gl_030738(m, r) < 0)
                return -1;
        } else {
            B8(r->d[4], rd8(m, a4 + 0x44u));
            W16(r->d[2], 6u);
            push_long(m, r, 0x000447E2u);
            if (Gl_03058A(m, r) < 0)
                return -1;
        }
    }

    if (rd16(m, a4 + 0x0F0u) | rd16(m, a4 + 0x138u) | rd16(m, a4 + 0x180u) |
        rd16(m, a4 + 0x1B0u) | rd16(m, a4 + 0x1E0u) | rd16(m, a4 + 0x210u))
        return -1;

    push_long(m, r, 0x00044830u);
    if (sGl_047A70(m, r) < 0)
        return -1;
    push_long(m, r, 0x00044836u);
    if (sGl_047C96(m, r) < 0)
        return -1;

    if (rd16(m, a4 + 0x2C0u) | rd16(m, a4 + 0x240u) | rd16(m, a4 + 0x260u) |
        rd16(m, a4 + 0x280u) | rd16(m, a4 + 0x2A0u))
        return -1;
    r->a[7] += 4u;                                 /* 0x04487C rts */
    return 0;
}

static int sub_044304(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    wr16(m, a4 + 0x068u, (uint16_t)(rd16(m, a4 + 0x068u) + 1u)); /* 0x044304 addq.w #1,$68(a4) */
    push_long(m, r, 0x0004430Cu);                  /* 0x044308 jsr $444de(pc) */
    if (Gl_0444DE(m, r) < 0)
        return -1;
    w = (uint16_t)r->d[0] & 0x00C0u;               /* 0x04430C andi.w #$c0,d0 */
    W16(r->d[0], w);
    if (w != 0u) {                                 /* 0x044310 beq.w $444d4 */
        w = (uint16_t)((w >> 6) - 1u);
        W16(r->d[0], w);
        r->a[0] = 0x00044326u;
        wr32(m, a4 + 4u, rd32(m, r->a[0] + (uint32_t)(int16_t)w * 4u));
    }
    return sub_0444D4_finish(m, r);                /* 0x0444D4 */
}

int Gl_043F50(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w, d0;

    /* 0x043F50 bra.w $43e50 */
    w = (uint16_t)(rd16(m, a4 + 0x64u) - 1u);      /* 0x043E50 subq.w #$1,$64(a4) */
    wr16(m, a4 + 0x64u, w);
    if ((w & 0x8000u) != 0u)                       /* 0x043E54 bmi.w $4418a */
        return -1;                                 /* 0x04418A (no capture reaches it yet, not counted) */

    d0 = (uint16_t)(rd16(m, a5 - 0x5CF0u) + 1u);   /* 0x043E58..0x043E5C */
    d0 = (uint16_t)(d0 >> 2);                      /* 0x043E5E lsr.w #$2,d0 */
    d0 = (uint16_t)(0u - d0);                      /* 0x043E60 neg.w d0 */
    d0 = (uint16_t)(d0 + 8u);                      /* 0x043E62 addi.w #$8,d0 */
    W16(r->d[0], d0);
    wr16(m, a4 + 0x62u, d0);                       /* 0x043E66 move.w d0,$62(a4) */

    if ((int16_t)rd16(m, a4 + 0x24u) <= (int16_t)0xFF90u) /* 0x043E6A ble.w $43f54 */
        return -1;                                 /* 0x043F54 (no capture reaches it yet, not counted) */
    if ((int16_t)rd16(m, a4 + 0x24u) >= 0x0070)    /* 0x043E74 bge.w $43f54 */
        return -1;                                 /* 0x043F54 (no capture reaches it yet, not counted) */

    w = (uint16_t)(rd16(m, a4 + 0x62u) - 1u);      /* 0x043E7E subq.w #$1,$62(a4) */
    wr16(m, a4 + 0x62u, w);
    if ((w & 0x8000u) == 0u)                       /* 0x043E82 bpl.w $44304 */
        return sub_044304(m, r);

    /* 0x043E86 (no capture reaches it yet, not counted) */
    return -1;
}
