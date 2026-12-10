/* ROM 0x08945E: initialize a diving enemy and run its first airborne tick. */
#include "gl_auto.h"

/* ROM 0x047DEA: initialize an animation descriptor from the ROM tables. */
static void init_animation(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t animation = r->a[3];
    /* 0x047DEA 0x047DEE 0x047DF6 0x047DFC 0x047E00 0x047E04 0x047E08 */
    wr16(m, animation, 0xFFFFu);
    wr32(m, animation + 12u, rd32(m, 0x047ECCu + (int16_t)r->d[1] * 4));
    r->a[0] = rd32(m, 0x047EECu + (int16_t)r->d[0] * 4);
    wr32(m, animation + 8u, rd32(m, r->a[0]));
    wr16(m, animation + 2u, rd16(m, r->a[0] + 4u));
    r->a[0] += 6u;
    wr32(m, animation + 4u, r->a[0]);
    r->a[7] += 4u;
}

/* ROM 0x009E4E / 0x009E5E: sign-extend a cosine or sine table entry. */
static void lookup_trig(const f3mem_t *m, f3regs_t *r, uint32_t table)
{
    /* 0x009E4E 0x009E52 0x009E56 0x009E5A 0x009E5C
     * 0x009E5E 0x009E62 0x009E66 0x009E6A 0x009E6C */
    r->a[0] = table;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, table + 2u * (uint8_t)r->d[0]);
    r->a[7] += 4u;
}

/* ROM 0x04B65C: convert angle and radius into X and Y offsets. */
static void animation_offset(const f3mem_t *m, f3regs_t *r)
{
    /* 0x04B65C 0x04B65E 0x04B660 0x04B666 0x04B668 0x04B66A 0x04B66C 0x04B672 0x04B674 0x04B676 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)r->d[0];
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[1]);
    push_long(m, r, 0x04B666u);
    lookup_trig(m, r, 0x009EF6u);
    r->d[1] = (uint32_t)(((int16_t)r->d[0] * (int16_t)r->d[1]) >> 6);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[2];
    push_long(m, r, 0x04B672u);
    lookup_trig(m, r, 0x009F76u);
    r->d[0] = (uint32_t)(((int16_t)r->d[0] * (int16_t)r->d[3]) >> 6);
    r->a[7] += 4u;
}

/* ROM 0x047E0A: apply an angular sprite offset before advancing its animation. */
static int animate_at_offset(const f3mem_t *m, f3regs_t *r)
{
    /* 0x047E0A 0x047E10 0x047E14 0x047E18 0x047E1C 0x047E20 */
    push_long(m, r, 0x047E10u);
    animation_offset(m, r);
    r->d[0] += rd32(m, r->a[4] + 8u);
    r->d[1] += rd32(m, r->a[4] + 12u);
    r->d[2] = rd32(m, r->a[4] + 16u);
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    return Gl_047E32(m, r);
}

/* ROM 0x0899A0: update the airborne object's damage flash, sprite and lock-on bounds. */
static int airborne_tick(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[4];
    uint16_t sprite;
    uint8_t angle;
    uint8_t bank;
    uint32_t table;

    /* 0x0899A0 0x0899A4 0x0899AA 0x0899AC 0x0899B0 */
    wr16(m, object + 0x60u, rd16(m, object + 0x60u) + 1u);
    push_long(m, r, 0x0899AAu);
    if (Gl_030798(m, r))
        return -1;
    if ((uint16_t)r->d[1]) {
        uint16_t health = rd16(m, object + 0x36u) - (uint16_t)r->d[1];
        wr16(m, object + 0x36u, health);
        if (health & 0x8000u)
            return -1; /* 0x089B52 (no capture reaches it yet, not counted) */
    }
    /* 0x0899B4 0x0899B8 0x0899BA 0x0899BE 0x0899C2 0x0899C6 0x0899C8 0x0899CA 0x0899CE */
    sprite = rd16(m, object + 0x46u);
    if ((uint16_t)r->d[1] && !rd8(m, object + 0x3Au)) {
        wr8(m, object + 0x3Au, 0xFFu);
        sprite = (sprite & 0xC0u) + 2u;
    } else {
        wr8(m, object + 0x3Au, 0);
    }
    r->d[3] = set_word(r->d[3], sprite);
    /* 0x0899D2 0x0899D8 0x0899DA 0x0899DE 0x0899E0 0x0899E2 0x0899E6
     * 0x0899E8 0x0899EA 0x0899EE 0x0899F2 0x0899F4 0x0899F6 0x0899F8 0x0899FE */
    for (unsigned i = 0; i < 3; ++i)
        r->d[i] = rd32(m, object + 8u + i * 4u);
    bank = (uint8_t)(rd8(m, object + 0x74u) + 8u) >> 4;
    angle = rd8(m, object + 0x38u);
    r->d[6] = bank;
    table = 0x089A58u + 4u * bank;
    r->d[5] = (uint16_t)(rd16(m, table) + ((uint8_t)(angle + rd8(m, table + 3u) + 8u) >> 4));
    r->a[0] = 0x0C24F2u;
    push_long(m, r, 0x089A04u);
    if (Gl_029BD8(m, r))
        return -1;
    /* 0x089A04 0x089A0A 0x089A0E 0x089A10 0x089A14 0x089A16 0x089A18 0x089A1C
     * 0x089A1E 0x089A22 0x089A24 0x089A26 0x089A2A 0x089A2C 0x089A2E 0x089A32
     * 0x089A34 0x089A36 0x089A38 0x089A3A 0x089A3C 0x089A3E 0x089A40 0x089A44 */
    wr16(m, object + 0x24u, (uint16_t)r->d[0]);
    wr16(m, object + 0x26u, (uint16_t)r->d[1]);
    wr16(m, object + 0x44u, (uint16_t)r->d[4]);
    r->d[1] = rd16(m, 0x089A98u + bank * 2u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | angle;
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | bank;
    r->d[6] = (bank * 3u) >> 2;
    r->d[5] = set_word(r->d[5], (uint16_t)((((uint8_t)(angle + 8u) & 0xF0u) << 8) | r->d[6]));
    r->a[3] = object + 0xE0u;
    push_long(m, r, 0x089A4Au);
    if (animate_at_offset(m, r))
        return -1;
    /* 0x089A4A 0x089A4E 0x089A52 */
    r->d[4] = set_word(r->d[4], rd16(m, object + 0x44u));
    r->d[2] = set_word(r->d[2], 4u);
    return Gl_03058A(m, r);
}


int Gl_08945E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[4];
    static const uint32_t return_pc[] = {0x089486u, 0x0894AEu};
    static const uint32_t table[] = {0x009F76u, 0x009EF6u};

    /* 0x08945E 0x089460 0x089462 0x089466 0x08946C 0x089470 0x089476 */
    r->d[0] = 5u;
    r->d[1] = 6u;
    r->a[3] = object + 0xE0u;
    push_long(m, r, 0x08946Cu);
    init_animation(m, r);
    wr8(m, object + 0x62u, 0);
    r->d[2] = rd32(m, object + 8u);
    r->d[3] = rd32(m, object + 12u);
    wr32(m, object + 0x64u, r->d[2]);
    wr32(m, object + 0x68u, r->d[3]);

    for (unsigned i = 0; i < 2; ++i) {
        /* 0x08947C through 0x0894A0 / 0x0894A4 through 0x0894C8 */
        int32_t component;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, object + 0x42u);
        push_long(m, r, return_pc[i]);
        lookup_trig(m, r, table[i]);
        component = (int32_t)r->d[0];
        r->d[1] = (uint32_t)(component * 8);
        wr32(m, object + 8u + 4u * i, r->d[i + 2u] + (uint32_t)(component * 24));
        component >>= 3;
        r->d[0] = (uint32_t)(component >> 3);
        r->d[4] = (uint32_t)((component >> 3) - component);
        wr32(m, object + 0x18u + 4u * i, r->d[4]);
    }
    /* 0x0894CC 0x0894D4 0x0894DC 0x0894E2 0x0894E4 0x0894E8 0x0894EA
     * 0x0894EC 0x0894F0 0x0894F6 0x0894FE 0x089506 0x08950A 0x08950E 0x089512 0x089518 0x08951E */
    wr32(m, object + 0x10u, 0x68000u);
    wr32(m, object + 0x20u, 0xFFFFF900u);
    wr16(m, object + 0x60u, rd16(m, object + 2u));
    wr16(m, object + 0x46u, rd8(m, object + 0x40u) ? 0x3Eu : 0x2Eu);
    wr16(m, object + 0x36u, 0x2Bu);
    wr32(m, object + 0x28u, 0xD00u);
    wr32(m, object + 0x2Cu, 0xD00u);
    wr8(m, object + 0x38u, rd8(m, object + 0x42u) + 0x80u);
    wr8(m, object + 0x39u, 0x80u);
    wr16(m, object + 0x74u, 0x2080u);
    wr32(m, object + 4u, 0x089526u);
    /* 0x089526 0x08952E 0x089530 0x089536 0x08953A 0x08953E 0x089542 0x089548 */
    for (unsigned i = 0; i < 3; ++i) {
        r->d[i] = rd32(m, object + 8u + 4u * i) + rd32(m, object + 0x18u + 4u * i);
        wr32(m, object + 8u + 4u * i, r->d[i]);
    }
    return airborne_tick(m, r);
}
