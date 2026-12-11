/* ROM 0x07F9F6: Fire boss stage phase 4 attacks by D7 index and Z-flag gate, then run 0x08076E. */
#include "gl_auto.h"

/* ROM 0x0B55EA: Copy staging packet into sound DPRAM ring buffer. */
static void write_sound_packet(const f3mem_t *m, f3regs_t *r, uint32_t return_pc,
                               uint16_t *index, uint16_t header, const uint8_t *payload)
{
    uint32_t staging = r->a[5] + 0x7122u;
    unsigned count = header >> 8;

    wr16(m, staging, header);
    for (unsigned i = 0; i < count - 2u; ++i) {
        wr8(m, staging + 2u + i, payload[i]);
    }
    push_long(m, r, return_pc);
    for (unsigned i = 0; i < count; ++i) {
        wr8(m, 0xC00000u + *index, rd8(m, staging + i));
        *index = (uint16_t)((*index + 1u) & 0x3FFu);
    }
    r->a[7] += 4u;
}

/* ROM 0x0B574E: Queue replacement and setup packets for sound effect. */
static void queue_sound_effect(const f3mem_t *m, f3regs_t *r,
                               uint16_t *index, uint32_t effect)
{
    uint8_t bank = rd8(m, effect);
    uint8_t channel = rd8(m, effect + 2u);
    uint16_t slot_offset = (uint16_t)((bank - 1u) * 8u);
    uint32_t slot;
    uint8_t current, replacement;

    slot_offset = (slot_offset & 0xFF00u) | (uint8_t)(slot_offset + channel);
    slot = r->a[5] + 0x7075u + (uint32_t)(int16_t)slot_offset;
    push_long(m, r, slot);
    current = rd8(m, slot);
    replacement = rd8(m, effect + 5u);
    if (current != 0u) {
        const uint8_t payload[3] = { bank, channel, current };
        write_sound_packet(m, r, 0x0B577Eu, index, 0x058Fu, payload);
    }
    {
        const uint8_t setup[4] = { bank, channel, rd8(m, effect + 3u), rd8(m, effect + 4u) };
        write_sound_packet(m, r, 0x0B5798u, index, 0x068Du, setup);
    }
    {
        const uint8_t start[4] = { bank, channel, replacement, rd8(m, effect + 1u) };
        write_sound_packet(m, r, 0x0B57B2u, index, 0x068Eu, start);
    }
    wr8(m, rd32(m, r->a[7]), replacement);
    r->a[7] += 8u;
}

/* ROM 0x0B562A: Submit a conditional sound command. */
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

    for (int i = 2; i >= 0; --i) {
        push_long(m, r, r->a[i]);
    }
    for (int i = 2; i >= 0; --i) {
        push_long(m, r, r->d[i]);
    }

    command = (int16_t)rd16(m, entry_sp + 4u);
    if (rd8(m, a5 + 0x70A0u) == 0u && command >= 0 &&
        command <= (int16_t)rd16(m, 0x0B5EB4u)) {
        uint16_t index = rd16(m, 0xC00480u) >> 1;
        uint32_t table = rd32(m, a5 + 0x709Cu);
        uint32_t descriptor = rd32(m, table + (uint32_t)command * 4u);
        uint8_t kind = rd8(m, descriptor);
        if (kind != 2u) {
            return -1;
        }
        push_long(m, r, 0x0B5682u);
        queue_sound_effect(m, r, &index, descriptor + 1u);
        wr16(m, 0xC00480u, (uint16_t)(index * 2u));
    }

    r->a[7] = entry_sp + 4u;
    return 0;
}

int Gl_07F9F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t d7s;

    if ((r->sr & 4u) == 0u) {                     /* 0x07F9F6 beq.b $7fa08 */
        push_word(m, r, 0x4Fu);                    /* 0x07F9F8 move.w #$4f, -(a7) */
        push_long(m, r, 0x0007FA04u);              /* 0x07F9FC jsr $b57d2.l */
        if (Gl_0B57D2(m, r) < 0) return -1;
        r->a[7] += 2u;                             /* 0x07FA02 addq.l #$2, a7 */
        return Gl_08076E(m, r);                    /* 0x07FA04 jmp $8076e(pc) */
    }

    d7s = (int16_t)r->d[7];
    if (d7s == 0x18) {                             /* 0x07FA08 cmpi.w #$18, d7; bne.b $7fa24 */
        r->d[6] = 0x35u;                           /* 0x07FA0E moveq #$35, d6 */
        r->a[2] = 0x0007F826u;                     /* 0x07FA10 lea.l $7f826(pc), a2 */
        push_long(m, r, 0x0007FA18u);              /* 0x07FA14 jsr $8309a(pc) */
        if (Gl_08309A(m, r) < 0) return -1;
        push_word(m, r, 0x20u);                    /* 0x07FA18 move.w #$20, -(a7) */
        push_long(m, r, 0x0007FA22u);              /* 0x07FA1C jsr $b562a.l */
        if (sub_0B562A(m, r) < 0) return -1;
        r->a[7] += 2u;                             /* 0x07FA22 addq.l #$2, a7 */
    }
    if (d7s == 0x14) {                             /* 0x07FA24 cmpi.w #$14, d7; bne.b $7fa34 */
        r->d[6] = 0x36u;                           /* 0x07FA2A */
        r->a[2] = 0x0007F82Eu;                     /* 0x07FA2C */
        push_long(m, r, 0x0007FA34u);              /* 0x07FA30 */
        if (Gl_08309A(m, r) < 0) return -1;
    }
    if (d7s == 0x10) {                             /* 0x07FA34 cmpi.w #$10, d7; bne.b $7fa44 */
        r->d[6] = 0x34u;                           /* 0x07FA3A */
        r->a[2] = 0x0007F81Eu;                     /* 0x07FA3C */
        push_long(m, r, 0x0007FA44u);              /* 0x07FA40 */
        if (Gl_08309A(m, r) < 0) return -1;
    }
    if (d7s == 0x0C) {                             /* 0x07FA44 cmpi.w #$c, d7; bne.b $7fa54 */
        r->d[6] = 0x37u;                           /* 0x07FA4A */
        r->a[2] = 0x0007F836u;                     /* 0x07FA4C */
        push_long(m, r, 0x0007FA54u);              /* 0x07FA50 */
        if (Gl_08309A(m, r) < 0) return -1;
    }

    r->a[3] = a4 + 0x260u;                         /* 0x07FA54 lea.l $260(a4), a3 */
    if (d7s > 0x18) {                              /* 0x07FA58 cmpi.w #$18, d7; ble.b $7fa64 */
        r->d[6] = 0x35u;                           /* 0x07FA5E */
        push_long(m, r, 0x0007FA64u);              /* 0x07FA60 */
        if (Gl_083042(m, r) < 0) return -1;
    }
    r->a[3] += 4u;                                 /* 0x07FA64 lea.l $4(a3), a3 */
    if (d7s > 0x10) {                              /* 0x07FA68 cmpi.w #$10, d7; ble.b $7fa74 */
        r->d[6] = 0x36u;                           /* 0x07FA6E */
        push_long(m, r, 0x0007FA74u);              /* 0x07FA70 */
        if (Gl_083042(m, r) < 0) return -1;
    }
    r->a[3] += 4u;                                 /* 0x07FA74 lea.l $4(a3), a3 */
    if (d7s > 0x08) {                              /* 0x07FA78 cmpi.w #$8, d7; ble.b $7fa84 */
        r->d[6] = 0x34u;                           /* 0x07FA7E */
        push_long(m, r, 0x0007FA84u);              /* 0x07FA80 */
        if (Gl_083042(m, r) < 0) return -1;
    }
    r->a[3] += 4u;                                 /* 0x07FA84 lea.l $4(a3), a3 */
    if (d7s > 0) {                                 /* 0x07FA88 tst.w d7; ble.w $8076e */
        r->d[6] = 0x37u;                           /* 0x07FA8E */
        push_long(m, r, 0x0007FA94u);              /* 0x07FA90 */
        if (Gl_083042(m, r) < 0) return -1;
    }
    return Gl_08076E(m, r);                        /* 0x07FA94 jmp $8076e(pc) */
}
