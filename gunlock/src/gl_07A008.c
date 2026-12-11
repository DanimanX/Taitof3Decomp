/* ROM 0x07A008: boss/obstacle shutter split and vertical shadow/sprite queueing. */
#include "gl_auto.h"

/* ROM 0x0B55EA: write staged packet to DPRAM ring buffer at 0xC00000. */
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
        *index = (uint16_t)((*index + 1u) & 0x03FFu);
    }
    r->a[7] += 4u;
}

/* ROM 0x0B574E: queue a replacement and two setup packets for an effect. */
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
        write_sound_packet(m, r, 0x000B577Eu, index, 0x058Fu, payload);
    }
    const uint8_t setup[] = {bank, channel, rd8(m, effect + 3u), rd8(m, effect + 4u)};
    write_sound_packet(m, r, 0x000B5798u, index, 0x068Du, setup);
    const uint8_t start[] = {bank, channel, replacement, rd8(m, effect + 1u)};
    write_sound_packet(m, r, 0x000B57B2u, index, 0x068Eu, start);
    wr8(m, rd32(m, r->a[7]), replacement);
    r->a[7] += 8u;
}

/* ROM 0x0B562A: conditional sound command dispatch. */
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r)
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
        command <= (int16_t)rd16(m, 0x000B5EB4u)) {
        uint16_t index = rd16(m, 0x00C00480u) >> 1;
        uint32_t table = rd32(m, a5 + 0x709Cu);
        uint32_t descriptor = rd32(m, table + (uint32_t)command * 4u);
        uint8_t kind = rd8(m, descriptor);
        if (kind != 2u)
            return -1;
        push_long(m, r, 0x000B5682u);
        queue_sound_effect(m, r, &index, descriptor + 1u);
        wr16(m, 0x00C00480u, (uint16_t)(index * 2u));
    }

    r->a[7] = entry_sp + 4u;
    return 0;
}

int Gl_07A008(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];

    if ((int8_t)rd8(m, a4 + 0x74u) < 0) {                   /* 0x07A008..0x07A00C */
        r->a[7] += 4u;                                       /* 0x07A00E rts */
        return 0;
    }

    if ((int8_t)rd8(m, a4 + 0x78u) >= 0) {                   /* 0x07A010..0x07A014 */
        if (rd32(m, a4 + 0x70u) == 0x00220000u) {            /* 0x07A016..0x07A01E */
            wr8(m, a4 + 0x78u, 0xFFu);                       /* 0x07A020 st.b $78(a4) */
        } else if ((int8_t)rd8(m, a4 + 0x75u) < 0) {         /* 0x07A028..0x07A02C */
            d0 = rd32(m, a4 + 0x70u);                        /* 0x07A02E */
            r->d[0] = d0;
            if (d0 == 0u) {                                  /* 0x07A032 beq.b $7a04a */
                push_word(m, r, 0x004Au);                    /* 0x07A034 */
                push_long(m, r, 0x0007A03Eu);                /* 0x07A038 jsr $b562a.l */
                if (sGl_0B562A(m, r) < 0)
                    return -1;
                r->a[7] += 2u;                               /* 0x07A03E addq.l #$2, a7 */
                wr32(m, a4 + 0x70u, 0x00010000u);            /* 0x07A040 */
            } else {
                d1 = 0x00220000u - d0;                       /* 0x07A04A..0x07A050 */
                d1 = (uint32_t)((int32_t)d1 >> 5);           /* 0x07A052 asr.l #$5, d1 */
                if ((int32_t)d1 > 0x0000A000)                /* 0x07A054..0x07A05A */
                    d1 = 0x0000A000u;                        /* 0x07A05C */
                if ((int32_t)d1 < 0x00001000)                /* 0x07A062..0x07A068 */
                    d1 = 0x00001000u;                        /* 0x07A06A */
                d0 += d1;                                    /* 0x07A070 add.l d1, d0 */
                if ((int32_t)d0 >= 0x00220000)               /* 0x07A072..0x07A078 */
                    d0 = 0x00220000u;                        /* 0x07A07A */
                wr32(m, a4 + 0x70u, d0);                     /* 0x07A080 */
            }
        }
    } else {
        d0 = rd32(m, a4 + 0x70u) - 0x00003000u;              /* 0x07A088..0x07A08C */
        if ((int32_t)d0 < 0)                                 /* 0x07A092 bpl.b $7a096 */
            d0 = 0u;                                         /* 0x07A094 */
        wr32(m, a4 + 0x70u, d0);                             /* 0x07A096 */
    }

    r->d[3] = set_word(r->d[3], 0x0068u);                    /* 0x07A09A move.w #$68, d3 */
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);    /* 0x07A09E movem.w $48(a4), d0-d1 */
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    d1 = set_word(d1, (uint16_t)(d1 + rd16(m, a4 + 0x70u))); /* 0x07A0A4 add.w $70(a4), d1 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = 0x000C4ACEu;                                   /* 0x07A0A8 lea $c4ace.l, a0 */
    push_long(m, r, 0x0007A0B4u);                            /* 0x07A0AE jsr $2a454.l */
    if (Gl_02A454(m, r) < 0)
        return -1;

    wr16(m, a4 + 0x76u, (uint16_t)r->d[1]);                  /* 0x07A0B4 move.w d1, $76(a4) */
    if ((int16_t)(uint16_t)r->d[1] < (int16_t)0xFF40u) {     /* 0x07A0B8..0x07A0BC */
        wr8(m, a4 + 0x74u, 0xFFu);                           /* 0x07A0BE st.b $74(a4) */
    }

    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);    /* 0x07A0C2 movem.w $48(a4), d0-d1 */
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    d1 = set_word(d1, (uint16_t)(d1 - rd16(m, a4 + 0x70u))); /* 0x07A0C8 sub.w $70(a4), d1 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = 0x000C4AD4u;                                   /* 0x07A0CC lea $c4ad4.l, a0 */
    return Gl_02A454(m, r);                                  /* 0x07A0D2 jmp $2a454.l */
}
