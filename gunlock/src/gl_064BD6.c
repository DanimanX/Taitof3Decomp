/* ROM 0x064BD6: initialize articulated boss/serpent enemy, track player, update 32-segment trail, and queue sprite drawer 0x064F68. */
#include "gl_auto.h"

/* ROM 0x0B55EA: copy the staging packet into the sound ring and advance its index. */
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
        wr8(m, 0x00C00000u + *index, rd8(m, staging + i));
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

/* ROM 0x0B562A: submit a conditional sound command. */
static int s_0B562A(const f3mem_t *m, f3regs_t *r)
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

/* ROM 0x009E5E: D0.l = (int16)0x9F76[(uint8)D0] (cosine table), A0 = 0x9F76. */
static void s_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);
    r->a[0] = 0x00009F76u;
    r->d[0] = set_word(r->d[0], rd16(m, 0x00009F76u + (uint32_t)idx * 2u));
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];
    r->a[7] += 4u;
}

/* ROM 0x009E4E: D0.l = (int16)0x9EF6[(uint8)D0] (sine table), A0 = 0x9EF6. */
static void s_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);
    r->a[0] = 0x00009EF6u;
    r->d[0] = set_word(r->d[0], rd16(m, 0x00009EF6u + (uint32_t)idx * 2u));
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];
    r->a[7] += 4u;
}

/* ROM 0x03A8EA: select target record A1 from A5-0x34EC / A5-0x33EC. */
static void s_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a5 - 0x34EEu);
    if ((uint8_t)r->d[4] == 0u || (r->d[4] & 2u) == 0u) {
        r->a[1] = a5 - 0x34ECu;
        r->a[7] += 4u;
        return;
    }
    if ((r->d[4] & 1u) == 0u) {
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;
        return;
    }

    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->d[2] = rd32(m, a5 - 0x34E4u);
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x03A912u);
    Gl_00B7B6(m, r);
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]);
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[2] = rd32(m, a5 - 0x33E4u);
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x03A924u);
    Gl_00B7B6(m, r);
    if ((uint16_t)r->d[1] <= (uint16_t)r->d[4]) {
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;
        return;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);
    r->a[1] = a5 - 0x34ECu;
    r->a[7] += 4u;
}

int Gl_064BD6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0, a3, ptr;
    uint32_t d0, d1, d2, d3;
    uint16_t d5w, d6w, d7w, w;

    if (rd8(m, a5 - 0x34EFu) == 0u || rd16(m, a5 - 0x5CE4u) != 0u) { /* 0x064BD6..0x064BE0 */
        /* 0x064BE2..0x064BE4 (no capture reaches it yet, not counted) */
        wr16(m, a4, 0u);
        r->a[7] += 4u;
        return 0;
    }

    push_word(m, r, 0x001Eu);                            /* 0x064BE6 move.w #$1e, -(a7) */
    push_long(m, r, 0x00064BF0u);                        /* 0x064BEA jsr $b562a.l */
    if (s_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                       /* 0x064BF0 addq.l #2, a7 */

    wr8(m, a4 + 0x60u, 0u);                              /* 0x064BF2 */
    wr16(m, a4 + 0x62u, 0u);                             /* 0x064BF6 */
    wr16(m, a4 + 0x44u, 0u);                             /* 0x064BFA */
    wr8(m, a4 + 0x3Au, 0xE0u);                           /* 0x064BFE */
    wr16(m, a4 + 0x3Cu, 0x001Eu);                        /* 0x064C04 */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x43u));         /* 0x064C0A */
    d0 = (d0 & 0xFFFFFF00u) | 0x80u;                     /* 0x064C0E */
    r->d[0] = d0;
    wr16(m, a4 + 0x38u, (uint16_t)d0);                   /* 0x064C12 */

    a0 = rd32(m, a4 + 0x30u);                            /* 0x064C16 */
    d0 = (uint32_t)((int32_t)(rd32(m, a4 + 0x08u) - rd32(m, a0 + 0u)) >> 8); /* 0x064C1A..0x064C20 */
    wr16(m, a4 + 0x28u, (uint16_t)d0);                   /* 0x064C22 */
    d0 = (uint32_t)((int32_t)(rd32(m, a4 + 0x0Cu) - rd32(m, a0 + 4u)) >> 8); /* 0x064C26..0x064C2E */
    wr16(m, a4 + 0x2Au, (uint16_t)d0);                   /* 0x064C30 */

    a0 = rd32(m, a4 + 0x30u);                            /* 0x064C34 */
    d0 = rd32(m, a0); a0 += 4u;                          /* 0x064C38 */
    wr32(m, a4 + 0x68u, d0);                             /* 0x064C3A */
    d1 = rd32(m, a0); a0 += 4u;                          /* 0x064C3E */
    wr32(m, a4 + 0x6Cu, d1);                             /* 0x064C40 */
    r->a[0] = a0;
    d0 = (uint32_t)((int32_t)d0 >> 8);                   /* 0x064C44 */
    d1 = (uint32_t)((int32_t)d1 >> 8);                   /* 0x064C46 */
    wr16(m, a4 + 0x70u, (uint16_t)d0);                   /* 0x064C48 */
    wr16(m, a4 + 0x72u, (uint16_t)d1);
    wr16(m, a4 + 0x64u, 0x0020u);                        /* 0x064C4E */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u); /* 0x064C54 */
    push_long(m, r, 0x00064C5Eu);                        /* 0x064C58 jsr $9e5e.l */
    s_009E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);         /* 0x064C5E */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);  /* 0x064C60 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u); /* 0x064C64 */
    push_long(m, r, 0x00064C6Eu);                        /* 0x064C68 jsr $9e4e.l */
    s_009E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);         /* 0x064C6E */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);  /* 0x064C70 */

    wr32(m, a4 + 0x10u, 0u);                             /* 0x064C74 clr.l $10(a4) */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x09u));         /* 0x064C78 */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x0Du));         /* 0x064C7C */
    d5w = (uint16_t)(((uint8_t)(rd8(m, a4 + 0x38u) + 4u) & 0xF8u) >> 3); /* 0x064C84..0x064C8E */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, 0x00065090u + d5w); /* 0x064C90 */
    d5w = (uint16_t)r->d[5];
    a3 = a4 + 0x80u;                                     /* 0x064C96 */
    for (unsigned i = 0; i < 32u; i++) {                 /* 0x064C94..0x064CA2 */
        wr16(m, a3, (uint16_t)d0); a3 += 2u;
        wr16(m, a3, (uint16_t)d1); a3 += 2u;
        wr8(m, a3, (uint8_t)d5w); a3 += 1u;
        a3 += 1u;
    }
    a3 = a4 + 0x80u;                                     /* 0x064CA6 */
    wr32(m, a4 + 0x24u, a3);                             /* 0x064CAA */
    wr16(m, a4 + 0x36u, 0x0400u);                        /* 0x064CAE */

    push_long(m, r, 0x00064CBAu);                        /* 0x064CB4 jsr $3a8ea.l */
    s_03A8EA(m, r);
    wr32(m, a4 + 0x14u, r->a[1]);                        /* 0x064CBA move.l a1, $14(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                       /* 0x064CBE */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, r->a[1] + 0x08u);                  /* 0x064CC4 */
    r->d[3] = rd32(m, r->a[1] + 0x0Cu);
    push_long(m, r, 0x00064CD0u);                        /* 0x064CCA jsr $afa4.l */
    if (Gl_00AFA4(m, r) < 0)
        return -1;
    wr8(m, a4 + 0x3Bu, (uint8_t)r->d[0]);                /* 0x064CD0 */
    wr32(m, a4 + 0x04u, 0x00064CDCu);                    /* 0x064CD4 */

    /* 0x064CDC: */
    if (rd16(m, a4 + 0x44u) <= 4u) {                     /* 0x064CDC..0x064CE2 */
        d6w = 0x0400u;                                   /* 0x064CE4 */
        d7w = 0u;                                        /* 0x064CE8 */
    } else {
        /* 0x064CEE..0x064D04 (no capture reaches it yet, not counted) */
        wr32(m, a4 + 0x04u, 0x00064CF6u);
        d6w = rd16(m, 0x00064D08u + (uint32_t)(int16_t)rd16(m, a5 - 0x5CF0u) * 2u);
        d7w = (uint16_t)((int16_t)d6w >> 1);
    }

    if ((int8_t)rd8(m, a4 + 0x60u) < 0) {                /* 0x064D28..0x064D2C */
        /* 0x064D2E..0x064D74 (no capture reaches it yet, not counted) */
        int16_t accel = (int16_t)(rd16(m, a4 + 0x62u) + 0x0038u);
        if (accel < 0)
            accel = 0x7FFF;
        wr16(m, a4 + 0x62u, (uint16_t)accel);
        int16_t turn = (int16_t)(d7w * 2 - accel);
        if (turn >= 0) {
            d7w = (uint16_t)turn;
            int16_t spd = (int16_t)rd16(m, a4 + 0x36u);
            spd = (int16_t)(spd + ((int16_t)(0x0100 - spd) >> 4));
            wr16(m, a4 + 0x36u, (uint16_t)spd);
        } else {
            d7w = 0u;
            int16_t target = (int16_t)((rd16(m, a5 - 0x5CF0u) << 7) + 0x0780u);
            int16_t spd = (int16_t)rd16(m, a4 + 0x36u);
            spd = (int16_t)(spd + ((int16_t)(target - spd) >> 5));
            wr16(m, a4 + 0x36u, (uint16_t)spd);
        }
    } else {
        int16_t spd = (int16_t)rd16(m, a4 + 0x36u);      /* 0x064D76..0x064D80 */
        int16_t diff = (int16_t)((int16_t)d6w - spd);
        spd = (int16_t)(spd + (diff >> 6));
        wr16(m, a4 + 0x36u, (uint16_t)spd);
    }

    w = rd16(m, a4 + 0x44u);                             /* 0x064D84 */
    if (w >= 0x000Cu) {                                  /* 0x064D88..0x064D8C */
        /* 0x064D8E..0x064DB0 (no capture reaches it yet, not counted) */
        if (w > 0x0078u) {
            wr8(m, a4 + 0x60u, 0xFFu);
        } else {
            r->d[0] = rd32(m, a4 + 0x08u);
            r->d[1] = rd32(m, a4 + 0x0Cu);
            ptr = rd32(m, a4 + 0x14u);
            r->d[2] = rd32(m, ptr + 0x08u);
            r->d[3] = rd32(m, ptr + 0x0Cu);
            push_long(m, r, 0x00064DAAu);
            if (Gl_00B7B6(m, r) < 0)
                return -1;
            if ((uint16_t)r->d[1] <= 0x0070u)
                wr8(m, a4 + 0x60u, 0xFFu);
        }
    }

    if ((rd16(m, a4 + 0x44u) & 3u) == 0u) {              /* 0x064DB4..0x064DBC */
        a3 = rd32(m, a4 + 0x14u);                        /* 0x064DBE */
        r->d[0] = rd32(m, a4 + 0x08u);                   /* 0x064DC2 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a3 + 0x08u);                   /* 0x064DC8 */
        r->d[3] = rd32(m, a3 + 0x0Cu);
        push_long(m, r, 0x00064DD4u);                    /* 0x064DCE jsr $afa4.l */
        if (Gl_00AFA4(m, r) < 0)
            return -1;
        wr8(m, a4 + 0x3Bu, (uint8_t)r->d[0]);            /* 0x064DD4 */
    }

    {
        uint16_t d2w = (uint16_t)(((uint16_t)rd8(m, a4 + 0x3Bu) << 8) + 0x0080u); /* 0x064DD8..0x064DE0 */
        int16_t d3s = (int16_t)(d2w - rd16(m, a4 + 0x38u)); /* 0x064DE4..0x064DE6 */
        if (d3s < 0) {                                   /* 0x064DEA bpl.b $64e04 */
            uint16_t u = (uint16_t)((int16_t)(rd16(m, a4 + 0x38u) - d2w) >> 3); /* 0x064DEC..0x064DF2 */
            if (u > d7w)                                 /* 0x064DF4..0x064DF6 */
                wr16(m, a4 + 0x38u, (uint16_t)(rd16(m, a4 + 0x38u) - d7w));
            else
                wr16(m, a4 + 0x38u, (uint16_t)(rd16(m, a4 + 0x38u) - u));
        } else {
            uint16_t u = (uint16_t)(d3s >> 3);           /* 0x064E04 */
            if (u > d7w)                                 /* 0x064E06..0x064E08 */
                wr16(m, a4 + 0x38u, (uint16_t)(rd16(m, a4 + 0x38u) + d7w));
            else
                wr16(m, a4 + 0x38u, (uint16_t)(rd16(m, a4 + 0x38u) + u));
        }
    }

    d6w = rd16(m, a4 + 0x36u);                           /* 0x064E14 */
    uint8_t d7b = rd8(m, a4 + 0x38u);                    /* 0x064E18 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d7b;             /* 0x064E1C */
    push_long(m, r, 0x00064E24u);                        /* 0x064E1E jsr $9e5e.l */
    s_009E5E(m, r);
    d0 = (uint32_t)((int32_t)(int16_t)d6w * (int32_t)(int16_t)r->d[0]); /* 0x064E24 muls.w d6, d0 */
    d0 = (uint32_t)(int32_t)(int16_t)((d0 << 2) >> 16);  /* 0x064E26..0x064E2C */
    wr32(m, a4 + 0x18u, d0);                             /* 0x064E2E */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);       /* 0x064E32 */

    r->d[0] = (d0 & 0xFFFFFF00u) | d7b;                  /* 0x064E36 */
    push_long(m, r, 0x00064E3Eu);                        /* 0x064E38 jsr $9e4e.l */
    s_009E4E(m, r);
    d0 = (uint32_t)((int32_t)(int16_t)d6w * (int32_t)(int16_t)r->d[0]); /* 0x064E3E muls.w d6, d0 */
    d0 = (uint32_t)(int32_t)(int16_t)((d0 << 2) >> 16);  /* 0x064E40..0x064E46 */
    wr32(m, a4 + 0x1Cu, d0);                             /* 0x064E48 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);       /* 0x064E4C */

    if (rd16(m, a5 - 0x5CE4u) != 0u) {                   /* 0x064E50..0x064E54 */
        /* 0x064BE2..0x064BE4 (no capture reaches it yet, not counted) */
        wr16(m, a4, 0u);
        r->a[7] += 4u;
        return 0;
    }

    if ((int16_t)rd16(m, a4 + 0x64u) >= 0) {             /* 0x064E58..0x064E5C */
        wr16(m, a4 + 0x64u, (uint16_t)(rd16(m, a4 + 0x64u) - 1u)); /* 0x064E5E */
        d0 = rd32(m, a4 + 0x68u);                        /* 0x064E62 */
        d1 = rd32(m, a4 + 0x6Cu);
        ptr = rd32(m, a4 + 0x30u);                       /* 0x064E68 */
        d2 = rd32(m, ptr + 0u);
        d3 = rd32(m, ptr + 4u);
        wr32(m, a4 + 0x68u, d2);                         /* 0x064E70 */
        wr32(m, a4 + 0x6Cu, d3);
        wr32(m, a4 + 0x74u, d2 - d0);                    /* 0x064E76..0x064E7A */
        wr32(m, a4 + 0x78u, d3 - d1);
        d0 = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x70u); /* 0x064E80 */
        d1 = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x72u);
        d2 = set_word(d2 - d0, rd16(m, a4 + 0x69u));     /* 0x064E86 */
        d3 = set_word(d3 - d1, rd16(m, a4 + 0x6Du));     /* 0x064E8A */
        wr16(m, a4 + 0x70u, (uint16_t)d2);               /* 0x064E8E */
        wr16(m, a4 + 0x72u, (uint16_t)d3);
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - (uint16_t)d0)); /* 0x064E94 */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 - (uint16_t)d1)); /* 0x064E96 */
    } else {
        /* 0x064E9A..0x064EF8 (no capture reaches it yet, not counted) */
        int32_t d4s = (int32_t)rd32(m, a4 + 0x74u);
        int32_t d5s = (int32_t)rd32(m, a4 + 0x78u);
        if (d4s > 0) {
            d4s -= 0x10;
            if (d4s < 0) d4s = 0;
        } else if (d4s < 0) {
            d4s += 0x10;
            if (d4s > 0) d4s = 0;
        }
        if (d5s > 0) {
            d5s -= 0x10;
            if (d5s < 0) d5s = 0;
        } else if (d5s < 0) {
            d5s += 0x10;
            if (d5s > 0) d5s = 0;
        }
        wr32(m, a4 + 0x74u, (uint32_t)d4s);
        wr32(m, a4 + 0x78u, (uint32_t)d5s);
        d2 = rd32(m, a4 + 0x68u);
        d3 = rd32(m, a4 + 0x6Cu);
        d0 = (uint32_t)((int32_t)d2 >> 8);
        d1 = (uint32_t)((int32_t)d3 >> 8);
        d2 += (uint32_t)d4s;
        d3 += (uint32_t)d5s;
        wr32(m, a4 + 0x68u, d2);
        wr32(m, a4 + 0x6Cu, d3);
        d2 = set_word(d2, (uint16_t)((uint16_t)((int32_t)d2 >> 8) - (uint16_t)d0));
        d3 = set_word(d3, (uint16_t)((uint16_t)((int32_t)d3 >> 8) - (uint16_t)d1));
    }

    d2 = (uint32_t)((int32_t)(int16_t)d2 << 8);          /* 0x064EFA..0x064EFE */
    d3 = (uint32_t)((int32_t)(int16_t)d3 << 8);          /* 0x064EFC..0x064F00 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d2);       /* 0x064F02 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d3);       /* 0x064F06 */
    d2 = (uint32_t)((int32_t)d2 >> 8);                   /* 0x064F0A */
    d3 = (uint32_t)((int32_t)d3 >> 8);                   /* 0x064F0C */

    a0 = a4 + 0x80u;                                     /* 0x064F10 */
    for (unsigned i = 0; i < 32u; i++) {                 /* 0x064F0E..0x064F1E */
        wr32(m, a0, rd32(m, a0) + d2);                   /* 0x064F14 add.l d2, (a0) */
        wr16(m, a0 + 2u, (uint16_t)(rd16(m, a0 + 2u) + (uint16_t)d3)); /* 0x064F16 add.w d3, $2(a0) */
        a0 += 6u;                                        /* 0x064F1A */
    }

    wr16(m, a4 + 0x44u, (uint16_t)(rd16(m, a4 + 0x44u) + 1u)); /* 0x064F22 */
    a3 = rd32(m, a4 + 0x24u) + 6u;                       /* 0x064F26..0x064F2A */
    if (a3 >= a4 + 0x140u)                               /* 0x064F2E..0x064F34 */
        a3 = a4 + 0x80u;                                 /* 0x064F36 */
    wr32(m, a4 + 0x24u, a3);                             /* 0x064F3A */
    wr16(m, a3 + 0u, rd16(m, a4 + 0x09u));               /* 0x064F3E */
    wr16(m, a3 + 2u, rd16(m, a4 + 0x0Du));               /* 0x064F42 */

    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);        /* 0x064F4C */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(((uint8_t)(d0 + 4u) & 0xF8u) >> 3); /* 0x064F50..0x064F56 */
    wr8(m, a3 + 4u, rd8(m, 0x00065090u + (uint16_t)d0)); /* 0x064F58 */

    r->d[0] = d0;
    r->d[1] = 0x0000FFFFu;                               /* 0x064F1E dbra d1 counter */
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)d5w;
    r->d[6] = set_word(r->d[6], d6w);
    r->d[7] = set_word(r->d[7], d7b);
    r->a[0] = 0x00064F68u;                               /* 0x064F5E lea.l $64f68(pc), a0 */
    r->a[3] = a3;
    return Gl_02947A(m, r);                              /* 0x064F62 jmp $2947a.l */
}
