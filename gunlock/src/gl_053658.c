/* ROM 0x053658: clear 8 particle sub-slots at A4+0x80, step scripted effect
 * spawner at A4+0x60 (sound via 0x0B562A, slots via 0x03A606), spawn particles
 * every 4 frames via 0x05378E, and tick them via 0x05382A. */
#include "gl_auto.h"

/* 0x03A606: allocate a 0x80-byte effect slot from 0x41C608..0x41DD88 */
static int sub_03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t direction;
    uint32_t slot, stride;
    unsigned i;

    /* 0x03A606 move.l d7, -(a7) */
    push_long(m, r, r->d[7]);
    direction = (uint8_t)~rd8(m, a5 + 0x620Du); /* 0x03A608 not.b $620d(a5) */
    wr8(m, a5 + 0x620Du, direction);

    slot = (direction & 0x80u) ? 0x0041DD88u : 0x0041C608u;
    stride = (direction & 0x80u) ? 0xFFFFFF80u : 0x80u;
    for (i = 0; i < 48u; ++i, slot += stride) {
        if (rd16(m, slot) != 0u)
            continue;
        wr16(m, slot, (uint16_t)r->d[3]);       /* 0x03A64A move.w d3, (a1) */
        wr32(m, slot + 4u, rd32(m, 0x000394B4u + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u));
        wr32(m, slot + 8u, r->d[0]);            /* 0x03A654 movem.l d0-d2, $8(a1) */
        wr32(m, slot + 0x0Cu, r->d[1]);
        wr32(m, slot + 0x10u, r->d[2]);
        wr32(m, slot + 0x40u, r->d[4]);         /* 0x03A65A move.l d4, $40(a1) */
        wr32(m, slot + 0x3Cu, 0u);              /* 0x03A65E clr.l $3c(a1) */
        wr16(m, slot + 0x34u, 0u);              /* 0x03A662 clr.w $34(a1) */
        wr16(m, slot + 0x3Au, 0u);
        wr16(m, slot + 0x24u, 0x07FFu);
        wr16(m, slot + 0x26u, 0x07FFu);
        r->d[7] = rd32(m, r->a[7]);
        r->a[1] = slot;
        r->a[7] += 8u;
        return 0;
    }

    /* 0x03A624/0x03A642 (no capture reaches it yet, not counted) */
    r->d[7] = rd32(m, r->a[7]);
    r->a[1] = 0u;
    r->a[7] += 8u;
    return 0;
}

/* 0x0B55EA: copy the staging packet into the sound ring and advance its index. */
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
        wr8(m, 0xc00000u + *index, rd8(m, staging + i));
        *index = (uint16_t)((*index + 1u) & 0x3ffu);
    }
    r->a[7] += 4u;
}

/* 0x0B574E: queue a replacement and two setup packets for an effect. */
static void queue_sound_effect(const f3mem_t *m, f3regs_t *r,
                               uint16_t *index, uint32_t effect)
{
    uint8_t bank = rd8(m, effect);
    uint8_t channel = rd8(m, effect + 2u);
    uint16_t slot_offset = (uint16_t)((bank - 1u) * 8u);
    slot_offset = (slot_offset & 0xff00u) | (uint8_t)(slot_offset + channel);
    uint32_t slot = r->a[5] + 0x7075u + (uint32_t)(int16_t)slot_offset;
    push_long(m, r, slot);
    uint8_t current = rd8(m, slot);
    uint8_t replacement = rd8(m, effect + 5u);
    if (current != 0u) {
        const uint8_t payload[] = {bank, channel, current};
        write_sound_packet(m, r, 0x0b577eu, index, 0x058fu, payload);
    }
    {
        const uint8_t setup[] = {bank, channel, rd8(m, effect + 3u), rd8(m, effect + 4u)};
        write_sound_packet(m, r, 0x0b5798u, index, 0x068du, setup);
    }
    {
        const uint8_t start[] = {bank, channel, replacement, rd8(m, effect + 1u)};
        write_sound_packet(m, r, 0x0b57b2u, index, 0x068eu, start);
    }
    wr8(m, rd32(m, r->a[7]), replacement);
    r->a[7] += 8u;
}

/* 0x0B562A: sound command queue gate */
static int sub_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t entry_sp = r->a[7];
    int16_t command;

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

    command = (int16_t)rd16(m, entry_sp + 4u);
    if (rd8(m, a5 + 0x70a0u) == 0u && command >= 0 &&
        command <= (int16_t)rd16(m, 0x0b5eb4u)) {
        uint16_t index = rd16(m, 0xc00480u) >> 1;
        uint32_t table = rd32(m, a5 + 0x709cu);
        uint32_t descriptor = rd32(m, table + (uint32_t)command * 4u);
        uint8_t kind = rd8(m, descriptor);
        if (kind != 2u)
            return -1;
        push_long(m, r, 0x0b5682u);
        queue_sound_effect(m, r, &index, descriptor + 1u);
        wr16(m, 0xc00480u, (uint16_t)(index * 2u));
    }

    r->a[7] = entry_sp + 4u;
    return 0;
}

/* ROM 0x05378E: spawn a particle slot at A4+0x80 */
static int sub_05378E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a3 = a4 + 0x80u;
    uint16_t d7 = 7u;
    uint32_t a0, d0, d1;
    int16_t w;
    int32_t d2;
    uint8_t typ;

    r->d[7] = d7;
    for (;;) {
        if (rd16(m, a3) == 0u)
            break;
        a3 += 0x1Cu;
        d7 = (uint16_t)(d7 - 1u);
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        if (d7 == 0xFFFFu) {
            r->a[3] = a3;
            r->a[7] += 4u;
            return 0;
        }
    }
    r->a[3] = a3;

    typ = rd8(m, a4 + 0x41u);
    r->d[0] = (uint32_t)typ;
    a0 = rd32(m, 0x000538D6u + (uint32_t)typ * 4u);
    wr32(m, a3 + 4u, rd32(m, a0));
    a0 += 4u;
    r->a[0] = a0;
    wr32(m, a3, a0);
    wr16(m, a3 + 8u, 0u);
    wr8(m, a3 + 0x0Au, 0u);
    wr8(m, a3 + 0x0Bu, 0u);

    d0 = rd32(m, a4 + 0x68u);
    d1 = rd32(m, a4 + 0x6Cu);

    w = (int16_t)((uint16_t)(int16_t)(int8_t)rd8(m, a5 - 0x7F0Au) << 4);
    if (typ != 0u) {
        w = (int16_t)(w + w);
        if (typ == 3u)
            w = (int16_t)(w + w);
    }
    d0 += (uint32_t)(int32_t)w;
    wr32(m, a3 + 0x14u, d0);

    w = (int16_t)((uint16_t)(int16_t)(int8_t)rd8(m, a5 - 0x7F09u) << 4);
    if (typ != 0u) {
        w = (int16_t)(w + w);
        if (typ == 3u)
            w = (int16_t)(w + w);
    }
    d1 += (uint32_t)(int32_t)w;
    wr32(m, a3 + 0x18u, d1);

    d2 = (int32_t)(int8_t)rd8(m, a5 - 0x7F08u) * 4;
    wr32(m, a3 + 0x0Cu, (uint32_t)d2);

    d2 = (int32_t)rd32(m, a5 - 0x294Cu);
    d2 = -(d2 >> 3) + d2;
    wr32(m, a3 + 0x10u, (uint32_t)d2);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = (uint32_t)d2;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x05382A: tick all 8 particle slots at A4+0x80 */
static int sub_05382A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d7 = 7u;

    r->a[3] = a4 + 0x80u;
    r->d[7] = 7u;
    r->d[6] = 0u;

    for (;;) {
        uint32_t a3 = r->a[3];
        uint32_t v;
        uint16_t w;

        if (rd16(m, a3) == 0u)
            goto clear_slot;

        w = (uint16_t)(rd16(m, a3 + 8u) - 1u);
        wr16(m, a3 + 8u, w);
        if ((int16_t)w < 0) {
            uint32_t a0 = rd32(m, a3);
            w = rd16(m, a0);
            a0 += 2u;
            wr16(m, a3 + 8u, w);
            r->a[0] = a0;
            if ((int16_t)w < 0)
                goto clear_slot;
            wr8(m, a3 + 0x0Au, rd8(m, a0++));
            wr8(m, a3 + 0x0Bu, rd8(m, a0++));
            r->a[0] = a0;
            wr32(m, a3, a0);
        }

        v = rd32(m, a3 + 0x0Cu);
        v -= (uint32_t)((int32_t)v >> 5);
        wr32(m, a3 + 0x0Cu, v);
        wr32(m, a3 + 0x14u, rd32(m, a3 + 0x14u) + v);

        v = rd32(m, a5 - 0x294Cu) - 0x1C0u - rd32(m, a3 + 0x10u);
        v = rd32(m, a3 + 0x10u) + (uint32_t)((int32_t)v >> 3);
        wr32(m, a3 + 0x10u, v);
        wr32(m, a3 + 0x18u, rd32(m, a3 + 0x18u) + v);

        r->d[0] = rd32(m, a3 + 0x14u);
        r->d[1] = rd32(m, a3 + 0x18u);
        r->d[2] = rd32(m, a4 + 0x70u);
        r->d[3] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a4 + 0x40u) + 0x0Au);
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a3 + 0x0Au);
        r->d[5] = (uint32_t)rd8(m, a3 + 0x0Bu);
        r->a[0] = rd32(m, a3 + 4u);

        push_long(m, r, r->d[7]);
        push_long(m, r, r->d[6]);
        push_long(m, r, 0x000538ACu);
        if (Gl_02A04E(m, r) < 0)
            return -1;
        r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;
        r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;

        w = (uint16_t)((uint16_t)r->d[0] + 0x0080u);
        r->d[0] = set_word(r->d[0], w);
        if (w > 0x0100u)
            goto clear_slot;
        w = (uint16_t)((uint16_t)r->d[1] + 0x00B0u);
        r->d[1] = set_word(r->d[1], w);
        if (w > 0x0160u)
            goto clear_slot;

        r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 1u));
        goto next_slot;

    clear_slot:
        wr16(m, a3, 0u);

    next_slot:
        r->a[3] += 0x1Cu;
        d7 = (uint16_t)((uint16_t)r->d[7] - 1u);
        r->d[7] = set_word(r->d[7], d7);
        if (d7 == 0xFFFFu)
            break;
    }

    r->a[7] += 4u;
    return 0;
}

int Gl_053658(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a3;
    uint16_t d7;

    /* 0x053658..0x053672 */
    wr32(m, a4 + 4u, 0x00053674u);
    wr8(m, a4 + 0x65u, 0u);
    a3 = a4 + 0x80u;
    d7 = 7u;
    for (;;) {
        wr16(m, a3, 0u);
        a3 += 0x1Cu;
        d7 = (uint16_t)(d7 - 1u);
        if (d7 == 0xFFFFu)
            break;
    }
    r->a[3] = a3;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;

    /* 0x053674 */
    for (;;) {
        uint32_t a0;
        uint8_t b0;

        if ((int16_t)rd16(m, a5 - 0x5CE2u) < 0) {
            wr16(m, a4, 0u);                    /* 0x05378A clr.w (a4) */
            r->a[7] += 4u;                      /* 0x05378C rts */
            return 0;
        }

        a0 = rd32(m, a4 + 0x60u);               /* 0x05367C movea.l $60(a4), a0 */
        for (;;) {
            b0 = rd8(m, a0++);                  /* 0x053680 move.b (a0)+, d0 */
            r->a[0] = a0;
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | b0;
            if ((int8_t)b0 < 0) {               /* 0x053682 bpl.b $5369e */
                b0 = rd8(m, a0++);              /* 0x053684 move.b (a0)+, d0 */
                r->a[0] = a0;
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | b0;
                if ((int8_t)b0 < 0) {           /* 0x053686 bmi.w $53768 */
                    wr32(m, a4 + 4u, 0x00053774u);
                    wr8(m, a4 + 0x65u, 0u);
                    /* 0x053774 cmpi.b #$10, $65(a4) ; blt.b $5374e */
                    if ((int8_t)rd8(m, a4 + 0x65u) < 0x10)
                        goto tick_particles;
                    wr32(m, a4 + 4u, 0x00053784u);
                    push_long(m, r, 0x00053788u);
                    if (sub_05382A(m, r) < 0)
                        return -1;
                    if ((uint16_t)r->d[6] == 0u)
                        wr16(m, a4, 0u);
                    r->a[7] += 4u;
                    return 0;
                }
                wr32(m, a4 + 0x60u, a0);        /* 0x05368A move.l a0, $60(a4) */
                r->d[0] = set_word(r->d[0], (uint16_t)b0); /* 0x05368E andi.w #$ff, d0 */
                push_word(m, r, (uint16_t)b0);  /* 0x053692 move.w d0, -(a7) */
                push_long(m, r, 0x0005369Au);   /* 0x053694 jsr $b562a.l */
                if (sub_0B562A(m, r) < 0)
                    return -1;
                r->a[7] += 2u;                  /* 0x05369A addq.l #$2, a7 */
                continue;                       /* 0x05369C bra.b $53680 */
            }

            /* 0x05369E cmp.b $65(a4), d0 ; bgt.w $5374e */
            if ((int8_t)b0 > (int8_t)rd8(m, a4 + 0x65u)) {
                goto tick_particles;
            }

            /* 0x0536A6..0536D4 */
            wr8(m, a4 + 0x65u, 0u);
            {
                uint32_t d0 = rd32(m, a4 + 8u);
                uint32_t d1 = rd32(m, a4 + 0x0Cu);
                uint32_t d2 = rd32(m, a4 + 0x10u);
                uint32_t a1 = rd32(m, a4 + 0x3Cu);
                uint32_t d4;
                d0 += rd32(m, a1); a1 += 4u;
                d1 += rd32(m, a1); a1 += 4u;
                d2 += rd32(m, a1);
                r->a[1] = a1;
                wr32(m, a4 + 0x68u, d0);
                wr32(m, a4 + 0x6Cu, d1);
                wr32(m, a4 + 0x70u, d2);
                r->d[0] = d0;
                r->d[1] = d1;
                r->d[2] = d2;
                r->d[3] = (uint32_t)rd8(m, a0++);
                d4 = ((uint32_t)rd8(m, a4 + 0x40u) << 16) | (uint32_t)rd16(m, a0);
                a0 += 2u;
                r->a[0] = a0;
                r->d[4] = d4;
                push_long(m, r, 0x000536D4u);
                if (sub_03A606(m, r) < 0)
                    return -1;
                if (r->a[1] == 0u) {
                    a0 += 8u;
                    r->a[0] = a0;
                    wr32(m, a4 + 0x60u, a0);
                    continue;
                }
            }

            /* 0x0536E0..05374A */
            {
                int32_t d0 = (int32_t)(int16_t)rd16(m, a0); a0 += 2u;
                int32_t d1 = (int32_t)(int16_t)rd16(m, a0); a0 += 2u;
                int32_t d2 = (int32_t)(int16_t)rd16(m, a0); a0 += 2u;
                int32_t d3 = (int32_t)(int16_t)rd16(m, a0); a0 += 2u;
                uint32_t a1 = r->a[1];
                uint8_t mode = rd8(m, a4 + 0x64u);

                r->a[0] = a0;
                wr32(m, a4 + 0x60u, a0);
                d0 <<= 8;
                d1 <<= 8;
                r->d[7] = (uint32_t)mode;
                switch (mode) {
                case 0u: break;
                case 1u: d0 = -d0; break;
                case 2u: d1 = -d1; break;
                case 3u: d0 = -d0; d1 = -d1; break;
                default: return -1;
                }
                if ((int16_t)d2 == 0)
                    d2 = 0;
                else
                    d2 = d0 >> 7;

                wr32(m, a1 + 8u, rd32(m, a1 + 8u) + (uint32_t)d0);
                wr32(m, a1 + 0x0Cu, rd32(m, a1 + 0x0Cu) + (uint32_t)d1);
                d0 = (int32_t)rd32(m, a1 + 8u);
                d1 = (int32_t)rd32(m, a1 + 0x0Cu);
                wr32(m, a4 + 0x68u, (uint32_t)d0);
                wr32(m, a4 + 0x6Cu, (uint32_t)d1);
                d2 += (int32_t)rd32(m, a4 + 0x18u);
                d3 += (int32_t)rd32(m, a4 + 0x1Cu);
                wr32(m, a1 + 0x18u, (uint32_t)d2);
                wr32(m, a1 + 0x1Cu, (uint32_t)d3);
                wr32(m, a1 + 0x20u, 0u);
                r->d[0] = (uint32_t)d0;
                r->d[1] = (uint32_t)d1;
                r->d[2] = (uint32_t)d2;
                r->d[3] = (uint32_t)d3;
                r->d[4] = 0u;
                break;
            }
        }
        continue;

    tick_particles:
        /* 0x05374E..053764 */
        wr8(m, a4 + 0x65u, (uint8_t)(rd8(m, a4 + 0x65u) + 1u));
        {
            uint8_t c = (uint8_t)(rd8(m, a4 + 0x66u) + 1u);
            wr8(m, a4 + 0x66u, c);
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (c & 3u);
            if ((c & 3u) == 0u) {
                push_long(m, r, 0x00053764u);
                if (sub_05378E(m, r) < 0)
                    return -1;
            }
        }
        return sub_05382A(m, r);
    }
}
