/* ROM 0x093A50: Multi-phase boss/turret state machine (spawn, sweep, aim, fadeout). */
#include "gl_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t v)
{
    return (reg & 0xFFFFFF00u) | v;
}

/* ROM 0x009E4E: Signed 256-entry word table lookup at 0x009EF6 (cos). */
static int sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x009EF6u;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(r->d[0] & 0xFFu) * 2u));
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x009E5E: Signed 256-entry word table lookup at 0x009F76 (sin). */
static int sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x009F76u;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(r->d[0] & 0xFFu) * 2u));
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x030880: Release object collision layers and zero A4+0x3C. */
static int sGl_030880(const f3mem_t *m, f3regs_t *r)
{
    /* 0x030880 lea.l $3c(a4), a0 */
    r->a[0] = r->a[4] + 0x3Cu;
    return Gl_030884(m, r);
}

/* ROM 0x03035C: Mark active entries matching 0x40C5FC across 8 0x1C0-byte slots. */
static int sGl_03035C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0 = 7u;

    for (;;) {
        if ((int16_t)rd16(m, a0 + 0x30u) != 0 && rd32(m, a0 + 0x34u) == 0x40C5FCu)
            wr8(m, a0 + 0x4Au, 0xFFu);
        a0 += 0x1C0u;
        d0 = set_word(d0, d0 - 1u);
        if ((uint16_t)d0 == 0xFFFFu)
            break;
    }
    r->a[0] = a0;
    r->d[0] = d0;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x03034C: Clear A5+0x45EC and flag lock-on slots at A5+0x4600 and A5+0x5400. */
static int sGl_03034C(const f3mem_t *m, f3regs_t *r)
{
    /* 0x03034C sf.b $45ec(a5) */
    wr8(m, r->a[5] + 0x45ECu, 0u);
    /* 0x030350 lea.l $4600(a5), a0 */
    r->a[0] = r->a[5] + 0x4600u;
    /* 0x030354 jsr $3035c(pc) */
    push_long(m, r, 0x030358u);
    sGl_03035C(m, r);
    /* 0x030358 lea.l $5400(a5), a0 */
    r->a[0] = r->a[5] + 0x5400u;
    /* 0x03035C..0x03037A */
    return sGl_03035C(m, r);
}

/* ROM 0x03A8EA: Select nearer active player slot into A1. */
static int sGl_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    r->d[4] = set_byte(r->d[4], rd8(m, r->a[5] - 0x34EEu));
    if ((uint8_t)r->d[4] == 0u || (r->d[4] & 2u) == 0u) {
        r->a[1] = r->a[5] - 0x34ECu;
        r->a[7] += 4u;
        return 0;
    }
    if ((r->d[4] & 1u) == 0u) {
        r->a[1] = r->a[5] - 0x33ECu;
        r->a[7] += 4u;
        return 0;
    }
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->d[2] = rd32(m, r->a[5] - 0x34E4u);
    r->d[3] = rd32(m, r->a[5] - 0x34E0u);
    push_long(m, r, 0x03A912u);
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]);
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[2] = rd32(m, r->a[5] - 0x33E4u);
    r->d[3] = rd32(m, r->a[5] - 0x33E0u);
    push_long(m, r, 0x03A924u);
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] <= (uint16_t)r->d[4]) {
        r->a[1] = r->a[5] - 0x33ECu;
        r->a[7] += 4u;
        return 0;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);
    r->a[1] = r->a[5] - 0x34ECu;
    r->a[7] += 4u;
    return 0;
}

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
        wr8(m, 0xC00000u + *index, rd8(m, staging + i));
        *index = (uint16_t)((*index + 1u) & 0x3FFu);
    }
    r->a[7] += 4u;
}

/* ROM 0x0B574E: queue a replacement and two setup packets for an effect. */
static void queue_sound_effect(const f3mem_t *m, f3regs_t *r, uint16_t *index, uint32_t effect)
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

/* ROM 0x0B562A: Submit a conditional sound command. */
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

int Gl_093A50(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    /* 0x093A50 tst.w -$5ce4(a5) ; 0x093A54 bne.w $93b48 */
    if ((int16_t)rd16(m, a5 - 0x5CE4u) != 0)
        goto loc_093B48;
    /* 0x093A58 tst.b $43(a4) ; 0x093A5C bne.w $93b48 */
    if ((int8_t)rd8(m, a4 + 0x43u) != 0)
        goto loc_093B48;

    /* 0x093A60 movea.l $60(a4), a0 */
    r->a[0] = rd32(m, a4 + 0x60u);
    /* 0x093A64..0x093A78 */
    r->d[0] = rd32(m, a4 + 8u) - rd32(m, r->a[0] + 8u);
    r->d[1] = rd32(m, a4 + 0xCu) - rd32(m, r->a[0] + 0xCu);
    wr32(m, a4 + 0x64u, r->d[0]);
    wr32(m, a4 + 0x68u, r->d[1]);
    /* 0x093A7C..0x093AC4 */
    wr32(m, a4 + 0x28u, 0u);
    wr32(m, a4 + 0x2Cu, 0u);
    wr16(m, a4 + 0x38u, 0xC000u);
    wr16(m, a4 + 0x44u, 0xFFu);
    wr16(m, a4 + 0x36u, 0x2BBFu);
    wr32(m, a4 + 0x18u, 0u);
    wr32(m, a4 + 0x1Cu, 0u);
    wr32(m, a4 + 0x20u, 0u);
    wr16(m, a4 + 0x3Au, 0u);
    wr16(m, a4 + 0x6Cu, 0u);
    wr16(m, a4 + 0x70u, 0u);
    wr16(m, a4 + 0x78u, 0u);
    wr16(m, a4 + 0x7Eu, 0u);
    wr16(m, a4 + 0x88u, 0u);
    wr16(m, a4 + 0x7Cu, 0x2BBFu);
    wr16(m, a4 + 0x7Au, 0x384u);
    /* 0x093AC6 move.w -$5cf0(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x5CF0u));
    /* 0x093ACA move.l $93a10(pc, d0.w * 4), $80(a4) */
    wr32(m, a4 + 0x80u, rd32(m, 0x093A10u + (int32_t)(int16_t)r->d[0] * 4));
    /* 0x093AD2 clr.l $74(a4) */
    wr32(m, a4 + 0x74u, 0u);
    /* 0x093AD6 move.w #$78, $84(a4) */
    wr16(m, a4 + 0x84u, 0x78u);
    /* 0x093ADC move.w #$f0, $86(a4) */
    wr16(m, a4 + 0x86u, 0xF0u);
    /* 0x093AE2 move.l #$93aea, $4(a4) */
    wr32(m, a4 + 4u, 0x093AEAu);

    /* 0x093AEA tst.w -$5ce4(a5) ; 0x093AEE bne.w $93b48 */
    if ((int16_t)rd16(m, a5 - 0x5CE4u) != 0)
        goto loc_093B48;
    /* 0x093AF2 tst.b $43(a4) ; 0x093AF6 bne.b $93b48 */
    if ((int8_t)rd8(m, a4 + 0x43u) != 0)
        goto loc_093B48;
    /* 0x093AF8 tst.w $84(a4) ; 0x093AFC beq.b $93b58 */
    if ((int16_t)rd16(m, a4 + 0x84u) != 0) {
        /* 0x093AFE jsr $94148(pc) */
        push_long(m, r, 0x093B02u);
        if (Gl_094148(m, r) < 0)
            return -1;
        /* 0x093B02 movea.l $60(a4), a0 */
        r->a[0] = rd32(m, a4 + 0x60u);
        /* 0x093B06..0x093B1A */
        r->d[0] = rd32(m, r->a[0] + 8u) + rd32(m, a4 + 0x64u);
        r->d[1] = rd32(m, r->a[0] + 0xCu) + rd32(m, a4 + 0x68u);
        wr32(m, a4 + 8u, r->d[0]);
        wr32(m, a4 + 0xCu, r->d[1]);
        /* 0x093B1E..0x093B2A */
        {
            uint16_t v = (uint16_t)(rd16(m, a4 + 0x7Eu) + 1u);
            wr16(m, a4 + 0x7Eu, v);
            if (v == 3u)
                wr16(m, a4 + 0x7Eu, 0u);
        }
        /* 0x093B2E..0x093B3C */
        {
            int16_t v = (int16_t)(rd16(m, a4 + 0x86u) - 0x20u);
            wr16(m, a4 + 0x86u, (uint16_t)v);
            if (v < 0x20)
                wr16(m, a4 + 0x86u, 0u);
        }
        /* 0x093B40 subq.w #$1, $84(a4) */
        wr16(m, a4 + 0x84u, rd16(m, a4 + 0x84u) - 1u);
        /* 0x093B44 bra.w $93eea */
        {
            uint32_t d4_hi = r->d[4] & 0xFFFF0000u;
            int rc = Gl_093EEA(m, r);
            /* ROM 0x093EEA uses move.w $86(a4), d4 (preserves D4.h), which gl_093EEA.c clears. */
            if (rc == 0)
                r->d[4] = d4_hi | (uint16_t)r->d[4];
            return rc;
        }
    }

    /* 0x093B58 move.w #$52, -(a7) ; 0x093B5C jsr $b562a.l ; 0x093B62 addq.l #$2, a7 */
    push_word(m, r, 0x52u);
    push_long(m, r, 0x093B62u);
    if (sGl_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;
    /* 0x093B64 move.w #$c00, $84(a4) */
    wr16(m, a4 + 0x84u, 0xC00u);
    /* 0x093B6A move.l #$93b72, $4(a4) */
    wr32(m, a4 + 4u, 0x093B72u);

    /* 0x093B72 tst.w -$5ce4(a5) ; 0x093B76 bne.w $93b48 */
    if ((int16_t)rd16(m, a5 - 0x5CE4u) != 0)
        goto loc_093B48;
    /* 0x093B7A tst.b $43(a4) ; 0x093B7E bne.b $93b48 */
    if ((int8_t)rd8(m, a4 + 0x43u) != 0)
        goto loc_093B48;
    /* 0x093B80 tst.w $88(a4) ; 0x093B84 bne.w $93d48 */
    if ((int16_t)rd16(m, a4 + 0x88u) != 0)
        goto loc_093D48;
    /* 0x093B88 tst.w $44(a4) ; 0x093B8C beq.w $93c2e */
    if ((int16_t)rd16(m, a4 + 0x44u) != 0) {
        /* 0x093B90 jsr $93de6(pc) */
        push_long(m, r, 0x093B94u);
        if (Gl_093DE6(m, r) < 0)
            return -1;
        /* 0x093B94 jsr $94148(pc) */
        push_long(m, r, 0x093B98u);
        if (Gl_094148(m, r) < 0)
            return -1;
        /* 0x093B98 movea.l $60(a4), a0 */
        r->a[0] = rd32(m, a4 + 0x60u);
        /* 0x093B9C..0x093BB0 */
        r->d[0] = rd32(m, r->a[0] + 8u) + rd32(m, a4 + 0x64u);
        r->d[1] = rd32(m, r->a[0] + 0xCu) + rd32(m, a4 + 0x68u);
        wr32(m, a4 + 8u, r->d[0]);
        wr32(m, a4 + 0xCu, r->d[1]);
        /* 0x093BB4..0x093BC0 */
        {
            uint16_t v = (uint16_t)(rd16(m, a4 + 0x7Eu) + 1u);
            wr16(m, a4 + 0x7Eu, v);
            if (v == 3u)
                wr16(m, a4 + 0x7Eu, 0u);
        }
        /* 0x093BC4..0x093BD0 */
        {
            int16_t v = (int16_t)(rd16(m, a4 + 0x86u) + 0x10u);
            wr16(m, a4 + 0x86u, (uint16_t)v);
            if (v < 0xF0)
                return Gl_093F14(m, r);
        }
        /* 0x093BD4..0x093BEE */
        wr16(m, a4 + 0x86u, 0xFFu);
        r->d[0] = (uint32_t)rd8(m, a4 + 0x84u);
        {
            int16_t v = (int16_t)(rd16(m, a4 + 0x44u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x44u, (uint16_t)v);
            if (v <= 2)
                wr16(m, a4 + 0x44u, 0u);
        }
        /* 0x093BF2..0x093C1A */
        wr32(m, a4 + 0x28u, rd32(m, a4 + 0x28u) + 0x2Fu);
        wr32(m, a4 + 0x2Cu, rd32(m, a4 + 0x2Cu) + 0x2Fu);
        if ((int32_t)rd32(m, a4 + 0x28u) >= 0x1800) {
            wr32(m, a4 + 0x28u, 0x1800u);
            wr32(m, a4 + 0x2Cu, 0x1800u);
        }
        /* 0x093C1C..0x093C26 */
        {
            int16_t d0 = (int16_t)(0x100 - (int16_t)rd16(m, a4 + 0x84u));
            d0 >>= 4;
            r->d[0] = set_word(r->d[0], (uint16_t)d0);
            wr16(m, a4 + 0x84u, rd16(m, a4 + 0x84u) + (uint16_t)d0);
        }
        /* 0x093C2A bra.w $93f14 */
        return Gl_093F14(m, r);
    }

    /* 0x093C2E clr.l $74(a4) */
    wr32(m, a4 + 0x74u, 0u);
    /* 0x093C32 move.l #$1800, $28(a4) ; 0x093C3A move.l #$1800, $2c(a4) */
    wr32(m, a4 + 0x28u, 0x1800u);
    wr32(m, a4 + 0x2Cu, 0x1800u);
    /* 0x093C42 jsr $3a8ea.l */
    push_long(m, r, 0x093C48u);
    if (sGl_03A8EA(m, r) < 0)
        return -1;
    /* 0x093C48 move.l a1, $8c(a4) */
    wr32(m, a4 + 0x8Cu, r->a[1]);
    /* 0x093C4C clr.w $8a(a4) */
    wr16(m, a4 + 0x8Au, 0u);
    /* 0x093C50 move.l #$93c58, $4(a4) */
    wr32(m, a4 + 4u, 0x093C58u);

    /* 0x093C58 tst.w -$5ce4(a5) ; 0x093C5C bne.w $93b48 */
    if ((int16_t)rd16(m, a5 - 0x5CE4u) != 0)
        goto loc_093B48;
    /* 0x093C60 tst.w $7a(a4) ; 0x093C64 beq.w $93d48 */
    if ((int16_t)rd16(m, a4 + 0x7Au) == 0)
        goto loc_093D48;
    /* 0x093C68 tst.b $43(a4) ; 0x093C6C bne.w $93d48 */
    if ((int8_t)rd8(m, a4 + 0x43u) != 0)
        goto loc_093D48;
    /* 0x093C70 tst.w $88(a4) ; 0x093C74 bne.w $93d48 */
    if ((int16_t)rd16(m, a4 + 0x88u) != 0)
        goto loc_093D48;

    /* 0x093C78 tst.b ([$8c, a4], $29) ; 0x093C80 beq.b $93cae */
    if ((int8_t)rd8(m, rd32(m, a4 + 0x8Cu) + 0x29u) != 0) {
        /* 0x093C82 jsr $93eba(pc) ; 0x093C86 beq.b $93cae */
        push_long(m, r, 0x093C86u);
        if (Gl_093EBA(m, r) < 0)
            return -1;
        if (r->d[0] != 0u) {
            int32_t d0;
            /* 0x093C88 clr.w $8a(a4) */
            wr16(m, a4 + 0x8Au, 0u);
            /* 0x093C8C..0x093C98 */
            d0 = (int32_t)rd32(m, a4 + 0x18u) >> 5;
            if (d0 == 0)
                wr32(m, a4 + 0x18u, 0u);
            wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) - (uint32_t)d0);
            /* 0x093C9C..0x093CA8 */
            d0 = (int32_t)rd32(m, a4 + 0x1Cu) >> 5;
            if (d0 == 0)
                wr32(m, a4 + 0x1Cu, 0u);
            wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) - (uint32_t)d0);
            r->d[0] = (uint32_t)d0;
            goto loc_093D1A;
        }
    }

    /* 0x093CAE tst.w $8a(a4) ; 0x093CB2 bne.b $93cdc */
    if ((int16_t)rd16(m, a4 + 0x8Au) == 0) {
        r->d[0] = rd32(m, a4 + 8u);
        r->d[1] = rd32(m, a4 + 0xCu);
        r->a[0] = rd32(m, a4 + 0x8Cu);
        r->d[2] = rd32(m, r->a[0] + 8u);
        r->d[3] = rd32(m, r->a[0] + 0xCu);
        push_long(m, r, 0x093CCEu);
        if (Gl_00AFA4(m, r) < 0)
            return -1;
        wr8(m, a4 + 0x90u, (uint8_t)r->d[0]);
        wr8(m, a4 + 0x91u, 0u);
        wr16(m, a4 + 0x8Au, 8u);
    }
    /* 0x093CDC subq.w #$1, $8a(a4) */
    wr16(m, a4 + 0x8Au, rd16(m, a4 + 0x8Au) - 1u);
    /* 0x093CE0..0x093CE8 */
    r->d[1] = set_word(r->d[1], 0x100u);
    r->d[2] = set_byte(r->d[2], rd8(m, a4 + 0x90u));
    push_long(m, r, 0x093CEEu);
    if (Gl_03A9AE(m, r) < 0)
        return -1;
    /* 0x093CEE..0x093D16 */
    r->d[0] = set_byte(r->d[0], rd8(m, a4 + 0x38u));
    r->d[1] = set_byte(r->d[1], (uint8_t)r->d[0]);
    push_long(m, r, 0x093CFAu);
    sGl_009E5E(m, r);
    {
        int32_t target = (int32_t)r->d[0] >> 7;
        int32_t cur = (int32_t)rd32(m, a4 + 0x18u);
        int32_t delta = (target - cur) >> 5;
        r->d[0] = (uint32_t)delta;
        wr32(m, a4 + 0x18u, (uint32_t)(cur + delta));
    }
    r->d[0] = set_byte(r->d[0], (uint8_t)r->d[1]);
    push_long(m, r, 0x093D0Eu);
    sGl_009E4E(m, r);
    {
        int32_t target = (int32_t)r->d[0] >> 7;
        int32_t cur = (int32_t)rd32(m, a4 + 0x1Cu);
        int32_t delta = (target - cur) >> 5;
        r->d[0] = (uint32_t)delta;
        wr32(m, a4 + 0x1Cu, (uint32_t)(cur + delta));
    }

loc_093D1A:
    /* 0x093D1A..0x093D26 */
    r->d[0] = rd32(m, a4 + 0x18u);
    r->d[1] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + r->d[0]);
    wr32(m, a4 + 0xCu, rd32(m, a4 + 0xCu) + r->d[1]);
    /* 0x093D2A jsr $93de6(pc) */
    push_long(m, r, 0x093D2Eu);
    if (Gl_093DE6(m, r) < 0)
        return -1;
    /* 0x093D2E jsr $94148(pc) */
    push_long(m, r, 0x093D32u);
    if (Gl_094148(m, r) < 0)
        return -1;
    /* 0x093D32 addi.l #$4000, $74(a4) ; 0x093D3A andi.w #$7, $74(a4) */
    wr32(m, a4 + 0x74u, rd32(m, a4 + 0x74u) + 0x4000u);
    wr16(m, a4 + 0x74u, rd16(m, a4 + 0x74u) & 7u);
    /* 0x093D40 subq.w #$1, $7a(a4) */
    wr16(m, a4 + 0x7Au, rd16(m, a4 + 0x7Au) - 1u);
    /* 0x093D44 bra.w $93fe4 */
    return Gl_093FE4(m, r);

loc_093D48:
    /* 0x093D48 jsr $3034c.l */
    push_long(m, r, 0x093D4Eu);
    if (sGl_03034C(m, r) < 0)
        return -1;
    /* 0x093D4E jsr $30880.l */
    push_long(m, r, 0x093D54u);
    if (sGl_030880(m, r) < 0)
        return -1;
    /* 0x093D54..0x093D60 */
    wr16(m, a4 + 0x3Au, 1u);
    wr16(m, a4 + 0x84u, 0xC00u);
    wr32(m, a4 + 4u, 0x093D68u);

    /* 0x093D68 tst.w -$5ce4(a5) ; 0x093D6C bne.w $93b48 */
    if ((int16_t)rd16(m, a5 - 0x5CE4u) != 0)
        goto loc_093B48;
    /* 0x093D70 cmpi.w #$fe, $44(a4) ; 0x093D76 beq.b $93da8 */
    if ((int16_t)rd16(m, a4 + 0x44u) != 0xFE) {
        /* 0x093D78 jsr $94148(pc) */
        push_long(m, r, 0x093D7Cu);
        if (Gl_094148(m, r) < 0)
            return -1;
        /* 0x093D7C..0x093DA0 */
        r->d[0] = (uint32_t)rd8(m, a4 + 0x84u);
        {
            int16_t v = (int16_t)(rd16(m, a4 + 0x44u) + (uint16_t)r->d[0]);
            wr16(m, a4 + 0x44u, (uint16_t)v);
            if (v > 0xFC)
                wr16(m, a4 + 0x44u, 0xFEu);
        }
        {
            int16_t d0 = (int16_t)(0x400 - (int16_t)rd16(m, a4 + 0x84u));
            d0 >>= 4;
            r->d[0] = set_word(r->d[0], (uint16_t)d0);
            wr16(m, a4 + 0x84u, rd16(m, a4 + 0x84u) + (uint16_t)d0);
        }
        /* 0x093DA4 bra.w $940de */
        return Gl_0940DE(m, r);
    }

    /* 0x093DA8 clr.w $44(a4) ; 0x093DAC move.l #$93db4, $4(a4) */
    wr16(m, a4 + 0x44u, 0u);
    wr32(m, a4 + 4u, 0x093DB4u);
    /* 0x093DB4 tst.w -$5ce4(a5) ; 0x093DB8 bne.w $93b48 */
    if ((int16_t)rd16(m, a5 - 0x5CE4u) != 0)
        goto loc_093B48;
    /* 0x093DBC cmpi.w #$ff, $44(a4) ; 0x093DC2 beq.b $93de2 */
    if ((int16_t)rd16(m, a4 + 0x44u) == 0xFF) {
        wr16(m, a4, 0u);
        r->a[7] += 4u;
        return 0;
    }
    /* 0x093DC4 jsr $94148(pc) */
    push_long(m, r, 0x093DC8u);
    if (Gl_094148(m, r) < 0)
        return -1;
    /* 0x093DC8..0x093DD8 */
    {
        int16_t v = (int16_t)(rd16(m, a4 + 0x44u) + 0x10u);
        wr16(m, a4 + 0x44u, (uint16_t)v);
        if (v > 0xF0)
            wr16(m, a4 + 0x44u, 0xFFu);
    }
    /* 0x093DDE bra.w $94110 */
    return Gl_094110(m, r);

loc_093B48:
    /* 0x093B48 jsr $30880.l */
    push_long(m, r, 0x093B4Eu);
    if (sGl_030880(m, r) < 0)
        return -1;
    /* 0x093B4E jsr $3034c.l */
    push_long(m, r, 0x093B54u);
    if (sGl_03034C(m, r) < 0)
        return -1;
    /* 0x093B54 clr.w (a4) ; 0x093B56 rts */
    wr16(m, a4, 0u);
    r->a[7] += 4u;
    return 0;
}

/* Exported entry for the differential test of 0x03035C (its own capture). */
int Gl_03035C(const f3mem_t *m, f3regs_t *r)
{
    return sGl_03035C(m, r);
}

/* Exported entry for the differential test of 0x03034C (its own capture). */
int Gl_03034C(const f3mem_t *m, f3regs_t *r)
{
    return sGl_03034C(m, r);
}
