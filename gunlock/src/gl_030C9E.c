/* ROM 0x030C9E: update player lock-on laser homing trajectory, trail ring buffer, and sprite draw */
#include "gl_auto.h"

/* ROM 0x009E4E: sine lookup (index & 0xFF, 16-bit signed scaled). */
static int32_t rom_009E4E(const f3mem_t *m, uint8_t angle)
{
    return (int32_t)(int16_t)rd16(m, 0x009EF6u + (uint32_t)angle * 2u);
}

/* ROM 0x009E5E: cosine lookup (index & 0xFF, 16-bit signed scaled). */
static int32_t rom_009E5E(const f3mem_t *m, uint8_t angle)
{
    return (int32_t)(int16_t)rd16(m, 0x009F76u + (uint32_t)angle * 2u);
}

/* 0x0B562A (no capture reaches it yet, not counted): submit a conditional sound command */
static void write_sound_packet(const f3mem_t *m, f3regs_t *r, uint32_t return_pc,
                               uint16_t *index, uint16_t header, const uint8_t *payload)
{
    uint32_t staging = r->a[5] + 0x7122u;
    unsigned count = header >> 8;

    wr16(m, staging, header);
    for (unsigned i = 0; i < count - 2u; ++i)
        wr8(m, staging + 2u + i, payload[i]);
    push_long(m, r, return_pc);

    for (unsigned i = 0; i < count; ++i) {
        wr8(m, 0xC00000u + *index, rd8(m, staging + i));
        *index = (uint16_t)((*index + 1u) & 0x3FFu);
    }
    r->a[7] += 4u;
}

static void queue_sound_effect(const f3mem_t *m, f3regs_t *r,
                               uint16_t *index, uint32_t effect)
{
    uint8_t bank = rd8(m, effect);
    uint8_t channel = rd8(m, effect + 2u);
    uint16_t slot_offset = (uint16_t)((bank - 1u) * 8u);
    slot_offset = (slot_offset & 0xFF00u) | (uint8_t)(slot_offset + channel);
    uint32_t slot = r->a[5] + 0x7075u + (uint32_t)(int16_t)slot_offset;
    push_long(m, r, slot);
    uint8_t current = rd8(m, slot);
    uint8_t replacement = rd8(m, effect + 5u);
    if (current != 0u) {
        const uint8_t payload[] = {bank, channel, current};
        write_sound_packet(m, r, 0x0B577Eu, index, 0x058Fu, payload);
    }

    const uint8_t setup[] = {bank, channel, rd8(m, effect + 3u), rd8(m, effect + 4u)};
    write_sound_packet(m, r, 0x0B5798u, index, 0x068Du, setup);

    const uint8_t start[] = {bank, channel, replacement, rd8(m, effect + 1u)};
    write_sound_packet(m, r, 0x0B57B2u, index, 0x068Eu, start);

    wr8(m, rd32(m, r->a[7]), replacement);
    r->a[7] += 8u;
}

static int rom_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t entry_sp = r->a[7];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0 &&
        (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u)) {
        r->a[7] += 4u;
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
        r->a[7] += 4u;
        return 0;
    }

    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->a[i]);
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->d[i]);

    int16_t command = (int16_t)rd16(m, entry_sp + 4u);
    if (rd8(m, a5 + 0x70A0u) == 0u && command >= 0 &&
        command <= (int16_t)rd16(m, 0x0B5EB4u)) {
        uint16_t index = rd16(m, 0xC00480u) >> 1;
        uint32_t table = rd32(m, a5 + 0x709Cu);
        uint32_t descriptor = rd32(m, table + (uint32_t)command * 4u);
        uint8_t kind = rd8(m, descriptor);
        if (kind != 2u)
            return -1;
        push_long(m, r, 0x0B5682u);
        queue_sound_effect(m, r, &index, descriptor + 1u);
        wr16(m, 0xC00480u, (uint16_t)(index * 2u));
    }

    r->a[7] = entry_sp + 4u;
    return 0;
}

/* Shared trail ring buffer update (0x030D7E..0x030E00 and 0x030FE2..0x031064). */
static void update_trail_slot(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    uint32_t a3 = rd32(m, a4 + 0x14u);
    uint32_t a2 = a4 + 0x1A8u;
    a3 += 0x0Cu;
    if (a3 >= a2)
        a3 = a4 + 0x118u;
    r->a[3] = a3;
    r->a[2] = a2;
    wr32(m, a4 + 0x14u, a3);
    wr32(m, a3, rd32(m, a4 + 0x08u));

    uint16_t d2w = (uint16_t)(rd16(m, a4 + 0x11u) + 0x100u);
    if (d2w == 0u) {
        r->d[2] = 1u;
        d2w = 1u;
        wr32(m, a4 + 0x10u, 0xFFFF0100u);
    } else if (d2w < 0x1EC0u) {
        r->d[2] = set_word(r->d[2], d2w);
    } else if ((int16_t)d2w < 0x1EC0) {
        r->d[2] = 1u;
        d2w = 1u;
        wr32(m, a4 + 0x10u, 0xFFFF0100u);
    } else {
        d2w = 0x1EBFu;
        r->d[2] = set_word(r->d[2], d2w);
        wr32(m, a4 + 0x10u, 0x001DBF00u);
    }

    wr16(m, a3 + 4u, d2w);
    int32_t dividend = (int32_t)rd32(m, a4 + 0x0Cu);
    int16_t divisor = (int16_t)d2w;
    int32_t quot = dividend / divisor;
    int32_t rem = dividend % divisor;
    uint32_t d0 = (uint32_t)dividend;
    if (quot >= -32768 && quot <= 32767)
        d0 = ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)quot;
    wr16(m, a3 + 6u, (uint16_t)d0);

    if ((int16_t)d2w >= 0x0900) {
        d0 = set_word(d0, 0x00D0u);
    } else {
        uint16_t b = rd8(m, 0x02EE74u + (uint32_t)(int32_t)(int16_t)d2w);
        int16_t adj = (int16_t)b - 0x14;
        if (adj < 0)
            d0 = 0u;
        else
            d0 = (uint32_t)(uint16_t)adj & 0x00F0u;
    }

    uint16_t d1w = (uint16_t)d0;
    uint16_t d0w = (uint16_t)((uint16_t)d0 + 1u);
    d0 = set_word(d0, d0w);
    wr8(m, a3 + 0x0Au, (uint8_t)d0w);
    wr8(m, a3 + 0x0Bu, (uint8_t)d0w);
    d1w >>= 4;
    wr16(m, a3 + 8u, d1w);

    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);
}

int Gl_030C9E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    /* 0x030C9E..0x030CFE */
    if ((int16_t)rd16(m, a4 + 0x1Au) >= 0) {
        uint16_t d7w = (uint16_t)(rd16(m, a4 + 0x1Au) - 1u);
        r->d[7] = set_word(r->d[7], d7w);
        if ((int8_t)rd8(m, a4 + 0x22u) >= 0 && rd8(m, a4 + 0x4Au) == 0u) {
            uint16_t d0w = (uint16_t)((d7w + 2u) & 3u);
            r->d[0] = set_word(r->d[0], d0w);
            if (d0w == 0u) {
                push_word(m, r, 0x0030u);                  /* 0x030CC0 move.w #$30, -(a7) */
                push_long(m, r, 0x00030CCAu);               /* 0x030CC4 jsr $b562a.l */
                if (rom_0B562A(m, r) < 0)
                    return -1;
                r->a[7] += 2u;                              /* 0x030CCA addq.l #$2, a7 */
            }
            d0w = (uint16_t)((d7w + 2u) & 1u);
            r->d[0] = set_word(r->d[0], d0w);
            if (d0w == 0u) {
                push_long(m, r, 0x00030CDAu);               /* 0x030CD6 jsr $31de2(pc) */
                if (Gl_031DE2(m, r) < 0)
                    return -1;
            }
        }
        d7w = (uint16_t)r->d[7];
        wr16(m, a4 + 0x1Au, d7w);                           /* 0x030CDA move.w d7, $1a(a4) */
        if (d7w == 0u) {
L_30CE0:
            r->a[3] = rd32(m, a4 + 0x54u);                  /* 0x030CE0 movea.l $54(a4), a3 */
            if ((int8_t)rd8(m, a4 + 0x22u) >= 0 && rd8(m, a4 + 0x4Au) == 0u) {
                uint32_t a0 = rd32(m, a4 + 0x34u);          /* 0x030CF4 movea.l $34(a4), a0 */
                uint16_t d0w = rd16(m, a4 + 0x52u);         /* 0x030CF8 move.w $52(a4), d0 */
                r->a[0] = a0;
                r->d[0] = set_word(r->d[0], d0w);
                wr8(m, a0, (uint8_t)(rd8(m, a0) & ~(1u << (d0w & 7u)))); /* 0x030CFC bclr d0, (a0) */
            }
            return Gl_0309AA(m, r);                         /* 0x030CFE bra.w $309aa */
        }
    }

    /* 0x030D02..0x030E04 */
    if ((int16_t)rd16(m, a4 + 0x1Au) >= 0) {
        int32_t d0 = (int32_t)(rd32(m, a4 + 0x3Cu) - rd32(m, a4 + 0x08u)) >> 1;
        int32_t d1 = (int32_t)rd32(m, a4 + 0x24u);
        d0 = (int32_t)(d0 - d1) >> 1;
        d1 += d0;
        wr32(m, a4 + 0x24u, (uint32_t)d1);
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + (uint32_t)d1);

        d0 = (int32_t)(rd32(m, a4 + 0x40u) - rd32(m, a4 + 0x0Cu)) >> 1;
        d1 = (int32_t)rd32(m, a4 + 0x28u);
        d0 = (int32_t)(d0 - d1) >> 1;
        d1 += d0;
        wr32(m, a4 + 0x28u, (uint32_t)d1);
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + (uint32_t)d1);

        d0 = (int32_t)rd32(m, a4 + 0x44u);
        if (d0 < -0x8000)
            d0 = -0x8000;
        d0 = (int32_t)(d0 - (int32_t)rd32(m, a4 + 0x10u)) >> 1;
        d1 = (int32_t)rd32(m, a4 + 0x2Cu);
        d0 = (int32_t)(d0 - d1) >> 1;
        d1 += d0;
        if (d1 < -0x8000) {
            d0 = (int32_t)rd32(m, a4 + 0x2Cu);
            if (d0 < 0) {
                d0 >>= 2;
                d1 -= d0;
            }
        }
        r->d[0] = (uint32_t)d0;
        r->d[1] = (uint32_t)d1;
        wr32(m, a4 + 0x2Cu, (uint32_t)d1);
        wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + (uint32_t)d1);

        update_trail_slot(m, r, a4);                       /* 0x030D7E..0x030E00 */
        goto L_31068;
    }

    /* 0x030E08..0x030F0C */
    uint32_t d5 = r->d[5];
    uint32_t d6 = r->d[6];
    if (rd8(m, a4 + 0x5Cu) == 0u) {
        r->a[3] = rd32(m, a4 + 0x54u);                      /* 0x030E0E */
        if (rd8(m, r->a[3] + 0x29u) != 0u || rd8(m, a4 + 0x4Au) != 0u) {
            wr8(m, a4 + 0x5Cu, 0xFFu);                      /* 0x030E1E st.b $5c(a4) */
            uint8_t b0 = rd8(m, a4 + 0x1Eu);
            b0 = (uint8_t)((b0 >> 5) | (b0 << 3));          /* 0x030E26 ror.b #5, d0 */
            b0 = (uint8_t)(b0 + rd8(m, a5 - 0x7F08u));
            wr8(m, a4 + 0x1Eu, b0);

            int8_t s1 = (int8_t)rd8(m, a4 + 0x1Fu);
            if (s1 >= 0)
                s1 = (int8_t)(-s1);
            if (s1 < (int8_t)0xD0 && s1 > (int8_t)0xB0) {
                if (s1 < (int8_t)0xC0)
                    r->d[0] = 0xFFFFFFB0u;                  /* 0x030E4A moveq #$b0, d0 */
                else
                    r->d[0] = 0xFFFFFFD0u;                  /* 0x030E4E moveq #$d0, d0 */
            } else {
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)s1;
            }
            wr8(m, a4 + 0x1Fu, (uint8_t)r->d[0]);
            goto L_30E54;
        }

        /* 0x030E66..0x030F0C */
        r->d[0] = rd32(m, a4 + 0x08u);
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a4 + 0x3Cu);
        r->d[3] = rd32(m, a4 + 0x40u);
        push_long(m, r, 0x00030E7Cu);                       /* 0x030E76 jsr $a6c2.l */
        if (Gl_00A6C2(m, r) < 0)
            return -1;
        wr8(m, a4 + 0x1Eu, (uint8_t)r->d[0]);

        r->d[2] = ((uint32_t)(uint16_t)r->d[1]) << 8;       /* 0x030E80..0x030E84 */
        r->d[0] = 0u;
        r->d[1] = rd32(m, a4 + 0x10u);
        {
            int32_t d3 = (int32_t)rd32(m, a4 + 0x44u);
            if (d3 < -0x8000)
                d3 = -0x8000;
            r->d[3] = (uint32_t)d3;
        }
        push_long(m, r, 0x00030EA4u);                       /* 0x030E9E jsr $a6c2.l */
        if (Gl_00A6C2(m, r) < 0)
            return -1;
        wr8(m, a4 + 0x1Fu, (uint8_t)r->d[0]);
        wr16(m, a4 + 0x5Au, (uint16_t)r->d[1]);

        if ((uint16_t)r->d[1] < 0x1Cu && (int16_t)rd16(m, a4 + 0x1Au) < 0) {
            wr16(m, a4 + 0x1Au, 0x000Eu);                   /* 0x030EB8 */
            if ((int8_t)rd8(m, a4 + 0x22u) >= 0) {
                wr8(m, a4 + 0xE0u, rd8(m, a4 + 0x1Eu));
                wr16(m, a4 + 0xE2u, 0x0005u);
                if ((rd8(m, a5 - 0x7F07u) & 1u) != 0u)
                    wr8(m, a4 + 0xE1u, 0x04u);
                else
                    wr8(m, a4 + 0xE1u, 0xFCu);
                wr16(m, a4 + 0x48u, (a4 < 0x40D400u) ? 0x4000u : 0x8000u);
            }
        }

        d6 = 4u;
        d5 = 4u;
        if (rd16(m, a4 + 0x18u) <= 0x0Cu) {                 /* 0x030F00..0x030F06 bhi.b */
            d6 = 5u;
            d5 = 6u;
        }
    } else {
L_30E54:
        if (rd16(m, a4 + 0x20u) == 0x0Bu)                   /* 0x030E54 */
            goto L_30CE0;
        d6 = 5u;
        d5 = 5u;
    }

    /* 0x030F38..0x031064 */
    r->d[6] = d6;
    r->d[5] = d5;
    {
        uint32_t shift5 = d5 & 63u;
        uint32_t shift6 = d6 & 63u;
        int32_t d0 = rom_009E4E(m, rd8(m, a4 + 0x1Fu));     /* 0x030F38..0x030F3C */
        d0 >>= 1;
        int32_t d1 = d0 >> 1;
        d0 += d1;
        int32_t d2 = (int32_t)rd32(m, a4 + 0x10u);
        d1 = (int32_t)rd32(m, a4 + 0x2Cu);
        d0 = (int32_t)(d0 - d1) >> shift5;
        d1 += d0;
        wr32(m, a4 + 0x2Cu, (uint32_t)d1);
        d2 += d1;
        if (d2 < -0xFF00)                                   /* 0x030F5E cmpi.l #$ffff0100, d2 */
            d2 = -0xFF00;
        wr32(m, a4 + 0x10u, (uint32_t)d2);
        if (d2 < -0x8000) {
            d0 = (int32_t)rd32(m, a4 + 0x2Cu);
            if (d0 < 0) {
                d0 >>= 2;
                wr32(m, a4 + 0x2Cu, rd32(m, a4 + 0x2Cu) - (uint32_t)d0);
            }
        }

        d0 = rom_009E5E(m, rd8(m, a4 + 0x1Fu));             /* 0x030F84..0x030F88 */
        d0 >>= 6;
        d2 = d0;
        int16_t d2w = (int16_t)d2;

        d0 = rom_009E5E(m, rd8(m, a4 + 0x1Eu));             /* 0x030F92..0x030F96 */
        d0 >>= 1;
        d1 = d0 >> 1;
        d0 += d1;
        d0 = ((int32_t)d2w * (int32_t)(int16_t)d0) >> 8;
        d1 = (int32_t)rd32(m, a4 + 0x24u);
        d0 = (int32_t)(d0 - d1) >> shift6;
        d1 += d0;
        wr32(m, a4 + 0x24u, (uint32_t)d1);
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + (uint32_t)d1);

        d0 = rom_009E4E(m, rd8(m, a4 + 0x1Eu));             /* 0x030FBA..0x030FBE */
        d0 >>= 1;
        d1 = d0 >> 1;
        d0 += d1;
        d0 = ((int32_t)d2w * (int32_t)(int16_t)d0) >> 8;
        d1 = (int32_t)rd32(m, a4 + 0x28u);
        d0 = (int32_t)(d0 - d1) >> shift6;
        d1 += d0;
        wr32(m, a4 + 0x28u, (uint32_t)d1);
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + (uint32_t)d1);
    }

    update_trail_slot(m, r, a4);                           /* 0x030FE2..0x031064 */

L_31068:
    wr16(m, a4 + 0x18u, (uint16_t)(rd16(m, a4 + 0x18u) + 1u)); /* 0x031068 */
    {
        uint32_t a0 = rd32(m, a4 + 0x14u);
        uint16_t d6w = rd16(m, a0 + 4u);
        r->d[6] = set_word(r->d[6], d6w);
        a0 += 0x0Cu;
        uint32_t a1 = a4 + 0x1A8u;
        if (a0 >= a1)
            a0 = a4 + 0x118u;
        r->a[0] = a0;
        r->a[1] = a1;
        uint16_t d0w = rd16(m, a0 + 4u);
        if ((int16_t)d0w > (int16_t)d6w)
            d0w = d6w;
        r->d[0] = set_word(r->d[0], d0w);
        if (rd8(m, a4 + 0x4Au) == 0u) {
            uint16_t d1w = (uint16_t)(d0w - 0x100u - rd16(m, a4 + 0x45u));
            r->d[1] = set_word(r->d[1], d1w);
            if (d1w <= 0x70u) {
                d0w = (uint16_t)(rd16(m, a4 + 0x45u) + 0xFFu);
                r->d[0] = set_word(r->d[0], d0w);
            }
        }
    }

    if ((rd8(m, a4 + 0x19u) & 1u) != 0u) {                  /* 0x0310AC..0x0310D4 */
        uint16_t d7w = (uint16_t)r->d[0];
        r->d[7] = set_word(r->d[7], d7w);
        r->d[2] = (uint32_t)((int32_t)(int16_t)(d7w - 0x100u) << 8);
        push_long(m, r, 0x000310C6u);                       /* 0x0310C0 jsr $28c36.l */
        if (Gl_028C36(m, r) < 0)
            return -1;
        wr8(m, a4 + 0x50u, (uint8_t)r->d[3]);
        if ((int16_t)rd16(m, a4 + 0x1Au) >= 0)
            wr8(m, a4 + 0x51u, (uint8_t)r->d[3]);
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);
    }

    r->a[0] = 0x0003116Au;                                  /* 0x0310D6 lea $3116a(pc), a0 */
    push_long(m, r, 0x000310E0u);                           /* 0x0310DA jsr $2941e.l */
    if (Gl_02941E(m, r) < 0)
        return -1;

    if (rd8(m, a4 + 0x4Au) == 0u &&
        (int16_t)rd16(m, a4 + 0x1Au) < 0 &&
        rd8(m, a4 + 0x5Cu) == 0u &&
        (int8_t)rd8(m, a4 + 0x22u) >= 0) {
        push_long(m, r, 0x000310FCu);                       /* 0x0310F8 jsr $316c0(pc) */
        if (Gl_0316C0(m, r) < 0)
            return -1;
    }

    {
        int32_t d0 = (int32_t)rd32(m, a4 + 0x60u);          /* 0x0310FC */
        r->d[0] = (uint32_t)d0;
        if (d0 >= 0) {
            uint32_t a0 = (uint32_t)d0;
            uint8_t b = rd8(m, a0++);
            r->a[0] = a0;
            r->d[5] = (uint32_t)b;                          /* 0x031104..0x031106 moveq #0,d5; move.b (a0)+,d5 */
            if ((int8_t)b < 0) {
                wr32(m, a4 + 0x60u, 0xFFFFFFFFu);
            } else {
                wr32(m, a4 + 0x60u, a0);
                if (rd32(m, a4 + 0x54u) != 0x00404B14u)
                    r->d[5] = set_word(r->d[5], (uint16_t)(b + 6u));
                r->a[0] = 0x000C00AAu;
                r->d[0] = rd32(m, a4 + 0x64u);
                r->d[1] = rd32(m, a4 + 0x68u);
                r->d[2] = 0xFFFF8000u;
                r->d[3] = 0x00000010u;
                push_long(m, r, 0x00031140u);               /* 0x03113A jsr $295a8.l */
                if (Gl_0295A8(m, r) < 0)
                    return -1;
            }
        }
    }

    r->a[7] += 4u;                                          /* 0x031140 rts */
    return 0;
}
