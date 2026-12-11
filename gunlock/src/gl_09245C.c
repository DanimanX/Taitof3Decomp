/* ROM 0x09245C: Homing missile/orbiter init, steering update, and draw. */
#include "gl_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t v)
{
    return (reg & 0xFFFFFF00u) | v;
}

/* ROM 0x009E4E: Signed 256-entry word table lookup at 0x009EF6 (cos). */
static int sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->a[0] = 0x009EF6u;
    /* 0x009E52 andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFFu);
    /* 0x009E56 move.w (a0, d0.w * 2), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u));
    /* 0x009E5A ext.l d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];
    /* 0x009E5C rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x009E5E: Signed 256-entry word table lookup at 0x009F76 (sin). */
static int sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x009E5E lea.l $9f76(pc), a0 */
    r->a[0] = 0x009F76u;
    /* 0x009E62 andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFFu);
    /* 0x009E66 move.w (a0, d0.w * 2), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u));
    /* 0x009E6A ext.l d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];
    /* 0x009E6C rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x03A8EA: Select nearer active player slot into A1. */
static int sGl_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    /* 0x03A8EA movem.l $8(a4), d0-d1 */
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x03A8F0 move.b -$34ee(a5), d4 */
    r->d[4] = set_byte(r->d[4], rd8(m, r->a[5] - 0x34EEu));
    /* 0x03A8F4 beq.b $3a92a */
    if ((uint8_t)r->d[4] == 0)
        goto loc_03A92A;
    /* 0x03A8F6 btst.b #$1, d4 */
    /* 0x03A8FA beq.b $3a92a */
    if ((r->d[4] & 2u) == 0)
        goto loc_03A92A;
    /* 0x03A8FC btst.b #$0, d4 */
    /* 0x03A900 beq.b $3a930 */
    if ((r->d[4] & 1u) == 0)
        goto loc_03A930;
    /* 0x03A902 movem.l d0-d1, -(a7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x03A906 movem.l -$34e4(a5), d2-d3 */
    r->d[2] = rd32(m, r->a[5] - 0x34E4u);
    r->d[3] = rd32(m, r->a[5] - 0x34E0u);
    /* 0x03A90C jsr $b7b6.l */
    push_long(m, r, 0x03A912u);
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    /* 0x03A912 move.w d1, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]);
    /* 0x03A914 movem.l (a7)+, d0-d1 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    /* 0x03A918 movem.l -$33e4(a5), d2-d3 */
    r->d[2] = rd32(m, r->a[5] - 0x33E4u);
    r->d[3] = rd32(m, r->a[5] - 0x33E0u);
    /* 0x03A91E jsr $b7b6.l */
    push_long(m, r, 0x03A924u);
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    /* 0x03A924 cmp.w d4, d1 */
    /* 0x03A926 bls.b $3a930 */
    if ((uint16_t)r->d[1] <= (uint16_t)r->d[4])
        goto loc_03A930;
    /* 0x03A928 move.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);
loc_03A92A:
    /* 0x03A92A lea.l -$34ec(a5), a1 */
    r->a[1] = r->a[5] - 0x34ECu;
    /* 0x03A92E rts */
    r->a[7] += 4u;
    return 0;
loc_03A930:
    /* 0x03A930 lea.l -$33ec(a5), a1 */
    r->a[1] = r->a[5] - 0x33ECu;
    /* 0x03A934 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x092D4A: Compute depth-based scale word at $44(a4) and fill 32 slots at $80(a4). */
static int sGl_092D4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t d0, d1;

    /* 0x092D4A move.w $11(a4), d0 */
    d0 = (int16_t)rd16(m, a4 + 0x11u);
    /* 0x092D4E addi.w #$100, d0 */
    d0 = (int16_t)(d0 + 0x100);
    /* 0x092D52 move.l #$10000, d1 */
    /* 0x092D58 divs.w d0, d1 */
    if (d0 != 0) {
        int32_t q = 0x10000 / (int32_t)d0;
        if (q >= INT16_MIN && q <= INT16_MAX) {
            r->d[1] = ((uint32_t)(uint16_t)(0x10000 % (int32_t)d0) << 16) | (uint16_t)q;
        } else {
            r->d[1] = 0x10000u;
        }
    } else {
        r->d[1] = 0x10000u;
    }
    d1 = (int16_t)r->d[1];
    /* 0x092D5A move.w #$100, d0 */
    d0 = 0x100;
    /* 0x092D5E sub.w d1, d0 */
    d0 = (int16_t)(d0 - d1);
    /* 0x092D60 andi.w #$ff, d0 */
    d0 &= 0xFF;
    /* 0x092D64 move.w d0, $44(a4) */
    wr16(m, a4 + 0x44u, (uint16_t)d0);
    /* 0x092D68 move.b d0, $44(a4) */
    wr8(m, a4 + 0x44u, (uint8_t)d0);
    /* 0x092D6C lea.l $80(a4), a3 */
    r->a[3] = a4 + 0x80u;
    /* 0x092D70 moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x092D72 moveq #$0, d1 */
    r->d[1] = 0u;
    /* 0x092D74 moveq #$0, d2 */
    r->d[2] = 0u;
    /* 0x092D76 move.w $44(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x44u));
    /* 0x092D7A move.b $38(a4), d3 */
    r->d[3] = set_byte(r->d[3], rd8(m, a4 + 0x38u));
    /* 0x092D7E move.w #$1f, d4 */
    r->d[4] = set_word(r->d[4], 0x1Fu);
loc_092D82:
    /* 0x092D82 movem.w d0-d3, (a3) */
    wr16(m, r->a[3], (uint16_t)r->d[0]);
    wr16(m, r->a[3] + 2u, (uint16_t)r->d[1]);
    wr16(m, r->a[3] + 4u, (uint16_t)r->d[2]);
    wr16(m, r->a[3] + 6u, (uint16_t)r->d[3]);
    /* 0x092D86 lea.l $8(a3), a3 */
    r->a[3] += 8u;
    /* 0x092D8A dbra d4, $92d82 */
    r->d[4] = set_word(r->d[4], r->d[4] - 1u);
    if ((uint16_t)r->d[4] != 0xFFFFu)
        goto loc_092D82;
    /* 0x092D8E rts */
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

int Gl_09245C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    /* 0x09245C tst.w -$5ce4(a5) */
    /* 0x092460 bne.b $9246e */
    if ((int16_t)rd16(m, a5 - 0x5CE4u) != 0)
        goto loc_09246E;
    /* 0x092462 move.b -$34ee(a5), d0 */
    r->d[0] = set_byte(r->d[0], rd8(m, a5 - 0x34EEu));
    /* 0x092466 andi.b #$3, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)r->d[0] & 3u);
    /* 0x09246A bne.w $92632 */
    if ((uint8_t)r->d[0] != 0)
        goto loc_092632;
loc_09246E:
    /* 0x09246E clr.w (a4) */
    wr16(m, a4, 0u);
    /* 0x092470 rts */
    r->a[7] += 4u;
    return 0;

loc_092632:
    /* 0x092632 movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0xCu);
    r->d[2] = rd32(m, a4 + 0x10u);
    /* 0x092638 subi.l #$200, d2 */
    r->d[2] -= 0x200u;
    /* 0x09263E movem.l d0-d2, $60(a4) */
    wr32(m, a4 + 0x60u, r->d[0]);
    wr32(m, a4 + 0x64u, r->d[1]);
    wr32(m, a4 + 0x68u, r->d[2]);
    /* 0x092644 clr.w $34(a4) */
    wr16(m, a4 + 0x34u, 0u);
    /* 0x092648 clr.w $3a(a4) */
    wr16(m, a4 + 0x3Au, 0u);
    /* 0x09264C clr.l $74(a4) */
    wr32(m, a4 + 0x74u, 0u);
    /* 0x092650 move.b #$6, $7e(a4) */
    wr8(m, a4 + 0x7Eu, 6u);
    /* 0x092656 clr.b $7d(a4) */
    wr8(m, a4 + 0x7Du, 0u);
    /* 0x09265A move.w #$258, $36(a4) */
    wr16(m, a4 + 0x36u, 0x258u);
    /* 0x092660 move.b $41(a4), $38(a4) */
    wr8(m, a4 + 0x38u, rd8(m, a4 + 0x41u));
    /* 0x092666 clr.b $39(a4) */
    wr8(m, a4 + 0x39u, 0u);
    /* 0x09266A move.w -$5cf0(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x5CF0u));
    /* 0x09266E move.b $43(a4), d1 */
    r->d[1] = set_byte(r->d[1], rd8(m, a4 + 0x43u));
    /* 0x092672 andi.w #$3, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] & 3u);
    /* 0x092676 movea.l $92482(pc, d1.w * 4), a0 */
    r->a[0] = rd32(m, 0x092482u + (int32_t)(int16_t)r->d[1] * 4);
    /* 0x09267C move.w (a0, d0.w * 2), $70(a4) */
    wr16(m, a4 + 0x70u, rd16(m, r->a[0] + (int32_t)(int16_t)r->d[0] * 2));
    /* 0x092682 movea.l $92492(pc, d1.w * 4), a0 */
    r->a[0] = rd32(m, 0x092492u + (int32_t)(int16_t)r->d[1] * 4);
    /* 0x092688 move.w (a0, d0.w * 2), $72(a4) */
    wr16(m, a4 + 0x72u, rd16(m, r->a[0] + (int32_t)(int16_t)r->d[0] * 2));
    /* 0x09268E movea.l $92472(pc, d1.w * 4), a0 */
    r->a[0] = rd32(m, 0x092472u + (int32_t)(int16_t)r->d[1] * 4);
    /* 0x092694 move.w (a0, d0.w * 2), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[0] + (int32_t)(int16_t)r->d[0] * 2));
    /* 0x092698 move.w d2, $6c(a4) */
    wr16(m, a4 + 0x6Cu, (uint16_t)r->d[2]);
    /* 0x09269C move.w d2, $6e(a4) */
    wr16(m, a4 + 0x6Eu, (uint16_t)r->d[2]);
    /* 0x0926A0 add.w d2, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] + r->d[2]);
    /* 0x0926A2 move.b $42(a4), d0 */
    r->d[0] = set_byte(r->d[0], rd8(m, a4 + 0x42u));
    /* 0x0926A6 move.b d0, d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)r->d[0]);
    /* 0x0926A8 jsr $9e4e.l */
    push_long(m, r, 0x0926AEu);
    if (sGl_009E4E(m, r) < 0)
        return -1;
    /* 0x0926AE muls.w d2, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[2]);
    /* 0x0926B0 asr.l #$8, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);
    /* 0x0926B2 asr.l #$6, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
    /* 0x0926B4 neg.l d0 */
    r->d[0] = 0u - r->d[0];
    /* 0x0926B6 move.l d0, $20(a4) */
    wr32(m, a4 + 0x20u, r->d[0]);
    /* 0x0926BA move.b d1, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)r->d[1]);
    /* 0x0926BC jsr $9e5e.l */
    push_long(m, r, 0x0926C2u);
    if (sGl_009E5E(m, r) < 0)
        return -1;
    /* 0x0926C2 muls.w d2, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[2]);
    /* 0x0926C4 asr.l #$8, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);
    /* 0x0926C6 asr.l #$6, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
    /* 0x0926C8 move.l d0, d2 */
    r->d[2] = r->d[0];
    /* 0x0926CA move.b $38(a4), d1 */
    r->d[1] = set_byte(r->d[1], rd8(m, a4 + 0x38u));
    /* 0x0926CE move.l $10(a4), d4 */
    r->d[4] = rd32(m, a4 + 0x10u);
    /* 0x0926D2 asr.l #$8, d4 */
    r->d[4] = (uint32_t)((int32_t)r->d[4] >> 8);
    /* 0x0926D4 addi.l #$100, d4 */
    r->d[4] += 0x100u;
    /* 0x0926DA move.b d1, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)r->d[1]);
    /* 0x0926DC jsr $9e5e.l */
    push_long(m, r, 0x0926E2u);
    if (sGl_009E5E(m, r) < 0)
        return -1;
    /* 0x0926E2 move.l d0, d3 */
    r->d[3] = r->d[0];
    /* 0x0926E4 muls.w d2, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[2]);
    /* 0x0926E6 asr.l #$8, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);
    /* 0x0926E8 asr.l #$6, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
    /* 0x0926EA move.l d0, $18(a4) */
    wr32(m, a4 + 0x18u, r->d[0]);
    /* 0x0926EE divs.l d4, d3 */
    if ((int32_t)r->d[4] != 0)
        r->d[3] = (uint32_t)((int32_t)r->d[3] / (int32_t)r->d[4]);
    /* 0x0926F2 asr.l #$3, d3 */
    r->d[3] = (uint32_t)((int32_t)r->d[3] >> 3);
    /* 0x0926F4 add.l d3, $8(a4) */
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + r->d[3]);
    /* 0x0926F8 move.b d1, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)r->d[1]);
    /* 0x0926FA jsr $9e4e.l */
    push_long(m, r, 0x092700u);
    if (sGl_009E4E(m, r) < 0)
        return -1;
    /* 0x092700 move.l d0, d3 */
    r->d[3] = r->d[0];
    /* 0x092702 muls.w d2, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[2]);
    /* 0x092704 asr.l #$8, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);
    /* 0x092706 asr.l #$6, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
    /* 0x092708 move.l d0, $1c(a4) */
    wr32(m, a4 + 0x1Cu, r->d[0]);
    /* 0x09270C divs.l d4, d3 */
    if ((int32_t)r->d[4] != 0)
        r->d[3] = (uint32_t)((int32_t)r->d[3] / (int32_t)r->d[4]);
    /* 0x092710 asr.l #$3, d3 */
    r->d[3] = (uint32_t)((int32_t)r->d[3] >> 3);
    /* 0x092712 add.l d3, $c(a4) */
    wr32(m, a4 + 0xCu, rd32(m, a4 + 0xCu) + r->d[3]);
    /* 0x092716 jsr $92d4a(pc) */
    push_long(m, r, 0x09271Au);
    if (sGl_092D4A(m, r) < 0)
        return -1;
    /* 0x09271A move.w #$1e, -(a7) */
    push_word(m, r, 0x1Eu);
    /* 0x09271E jsr $b562a.l */
    push_long(m, r, 0x092724u);
    if (sGl_0B562A(m, r) < 0)
        return -1;
    /* 0x092724 addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x092726 move.b #$1, $7c(a4) */
    wr8(m, a4 + 0x7Cu, 1u);
    /* 0x09272C move.l #$92734, $4(a4) */
    wr32(m, a4 + 4u, 0x092734u);

    /* 0x092734 tst.w -$5ce4(a5) */
    /* 0x092738 bne.w $9288e */
    if ((int16_t)rd16(m, a5 - 0x5CE4u) != 0)
        goto loc_09288E;
    /* 0x09273C tst.b $7c(a4) */
    /* 0x092740 beq.w $9288e */
    if (rd8(m, a4 + 0x7Cu) == 0)
        goto loc_09288E;
    /* 0x092744 tst.l $10(a4) */
    /* 0x092748 bne.w $92864 */
    if (rd32(m, a4 + 0x10u) != 0)
        goto loc_092864;
    /* 0x09274C tst.l $74(a4) */
    /* 0x092750 bne.b $92760 */
    if (rd32(m, a4 + 0x74u) == 0) {
        /* 0x092752 jsr $3a8ea.l */
        push_long(m, r, 0x092758u);
        if (sGl_03A8EA(m, r) < 0)
            return -1;
        /* 0x092758 move.l a1, $74(a4) */
        wr32(m, a4 + 0x74u, r->a[1]);
        /* 0x09275C clr.w $7a(a4) */
        wr16(m, a4 + 0x7Au, 0u);
    }
    /* 0x092760 tst.b $7d(a4) */
    /* 0x092764 bne.w $927d6 */
    if (rd8(m, a4 + 0x7Du) != 0)
        goto loc_0927D6;
    /* 0x092768 movea.l $74(a4), a1 */
    r->a[1] = rd32(m, a4 + 0x74u);
    /* 0x09276C tst.b $29(a1) */
    /* 0x092770 beq.b $9277c */
    if (rd8(m, r->a[1] + 0x29u) != 0) {
        /* 0x092772 move.b #$1, $7d(a4) */
        wr8(m, a4 + 0x7Du, 1u);
        /* 0x092778 bra.w $927d6 */
        goto loc_0927D6;
    }
    /* 0x09277C move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x24u));
    /* 0x092780 move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x26u));
    /* 0x092784 addi.w #$50, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x50u);
    /* 0x092788 cmpi.w #$a0, d0 */
    /* 0x09278C bhi.b $92798 */
    if ((uint16_t)r->d[0] > 0xA0u)
        goto loc_092798;
    /* 0x09278E addi.w #$80, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x80u);
    /* 0x092792 cmpi.w #$100, d1 */
    /* 0x092796 bls.b $927ea */
    if ((uint16_t)r->d[1] <= 0x100u)
        goto loc_0927EA;
loc_092798:
    /* 0x092798 movea.l $74(a4), a1 */
    r->a[1] = rd32(m, a4 + 0x74u);
    /* 0x09279C move.l $8(a4), d0 */
    r->d[0] = rd32(m, a4 + 8u);
    /* 0x0927A0 move.l $c(a4), d1 */
    r->d[1] = rd32(m, a4 + 0xCu);
    /* 0x0927A4 move.l $8(a1), d2 */
    r->d[2] = rd32(m, r->a[1] + 8u);
    /* 0x0927A8 move.l $c(a1), d3 */
    r->d[3] = rd32(m, r->a[1] + 0xCu);
    /* 0x0927AC jsr $afa4.l */
    push_long(m, r, 0x0927B2u);
    if (Gl_00AFA4(m, r) < 0)
        return -1;
    /* 0x0927B2 move.b d0, d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)r->d[0]);
    /* 0x0927B4 sub.b $38(a4), d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)r->d[1] - rd8(m, a4 + 0x38u));
    /* 0x0927B8 addq.b #$6, d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)r->d[1] + 6u);
    /* 0x0927BA cmpi.b #$c, d1 */
    /* 0x0927BE bls.b $927ea */
    if ((uint8_t)r->d[1] <= 0xCu)
        goto loc_0927EA;
    /* 0x0927C0 move.w #$480, d1 */
    r->d[1] = set_word(r->d[1], 0x480u);
    /* 0x0927C4 move.b d0, d2 */
    r->d[2] = set_byte(r->d[2], (uint8_t)r->d[0]);
    /* 0x0927C6 jsr $3a9ae.l */
    push_long(m, r, 0x0927CCu);
    if (Gl_03A9AE(m, r) < 0)
        return -1;
    /* 0x0927CC move.b $38(a4), d1 */
    r->d[1] = set_byte(r->d[1], rd8(m, a4 + 0x38u));
    /* 0x0927D0 move.w #$180, d2 */
    r->d[2] = set_word(r->d[2], 0x180u);
    /* 0x0927D4 bra.b $92830 */
    goto loc_092830;

loc_0927D6:
    /* 0x0927D6 move.b $38(a4), d1 */
    r->d[1] = set_byte(r->d[1], rd8(m, a4 + 0x38u));
    /* 0x0927DA move.w $70(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x70u));
    /* 0x0927DE cmpi.w #$300, d2 */
    /* 0x0927E2 bge.b $92830 */
    if ((int16_t)r->d[2] >= 0x300)
        goto loc_092830;
    /* 0x0927E4 move.w #$300, d2 */
    r->d[2] = set_word(r->d[2], 0x300u);
    /* 0x0927E8 bra.b $92830 */
    goto loc_092830;

loc_0927EA:
    /* 0x0927EA tst.w $7a(a4) */
    /* 0x0927EE bgt.b $92816 */
    if ((int16_t)rd16(m, a4 + 0x7Au) <= 0) {
        /* 0x0927F0 move.w #$6, $7a(a4) */
        wr16(m, a4 + 0x7Au, 6u);
        /* 0x0927F6 movea.l $74(a4), a1 */
        r->a[1] = rd32(m, a4 + 0x74u);
        /* 0x0927FA move.l $8(a4), d0 */
        r->d[0] = rd32(m, a4 + 8u);
        /* 0x0927FE move.l $c(a4), d1 */
        r->d[1] = rd32(m, a4 + 0xCu);
        /* 0x092802 move.l $8(a1), d2 */
        r->d[2] = rd32(m, r->a[1] + 8u);
        /* 0x092806 move.l $c(a1), d3 */
        r->d[3] = rd32(m, r->a[1] + 0xCu);
        /* 0x09280A jsr $afa4.l */
        push_long(m, r, 0x092810u);
        if (Gl_00AFA4(m, r) < 0)
            return -1;
        /* 0x092810 lsl.w #$8, d0 */
        r->d[0] = set_word(r->d[0], r->d[0] << 8u);
        /* 0x092812 move.w d0, $78(a4) */
        wr16(m, a4 + 0x78u, (uint16_t)r->d[0]);
    }
    /* 0x092816 subq.w #$1, $7a(a4) */
    wr16(m, a4 + 0x7Au, rd16(m, a4 + 0x7Au) - 1u);
    /* 0x09281A move.w $70(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x70u));
    /* 0x09281E move.b $78(a4), d2 */
    r->d[2] = set_byte(r->d[2], rd8(m, a4 + 0x78u));
    /* 0x092822 jsr $3a9ae.l */
    push_long(m, r, 0x092828u);
    if (Gl_03A9AE(m, r) < 0)
        return -1;
    /* 0x092828 move.b $38(a4), d1 */
    r->d[1] = set_byte(r->d[1], rd8(m, a4 + 0x38u));
    /* 0x09282C move.w $6c(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x6Cu));

loc_092830:
    /* 0x092830 sub.w $6e(a4), d2 */
    r->d[2] = set_word(r->d[2], r->d[2] - rd16(m, a4 + 0x6Eu));
    /* 0x092834 asr.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((int16_t)r->d[2] >> 2));
    /* 0x092836 add.w d2, $6e(a4) */
    wr16(m, a4 + 0x6Eu, rd16(m, a4 + 0x6Eu) + (uint16_t)r->d[2]);
    /* 0x09283A move.w $6e(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x6Eu));
    /* 0x09283E moveq #$e, d3 */
    r->d[3] = 0xEu;
    /* 0x092840 move.b d1, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)r->d[1]);
    /* 0x092842 jsr $9e5e.l */
    push_long(m, r, 0x092848u);
    if (sGl_009E5E(m, r) < 0)
        return -1;
    /* 0x092848 muls.w d2, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[2]);
    /* 0x09284A asr.l d3, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> (r->d[3] & 63u));
    /* 0x09284C move.l d0, $18(a4) */
    wr32(m, a4 + 0x18u, r->d[0]);
    /* 0x092850 move.b d1, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)r->d[1]);
    /* 0x092852 jsr $9e4e.l */
    push_long(m, r, 0x092858u);
    if (sGl_009E4E(m, r) < 0)
        return -1;
    /* 0x092858 muls.w d2, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[2]);
    /* 0x09285A asr.l d3, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> (r->d[3] & 63u));
    /* 0x09285C move.l d0, $1c(a4) */
    wr32(m, a4 + 0x1Cu, r->d[0]);
    /* 0x092860 jsr $92892(pc) */
    push_long(m, r, 0x092864u);
    if (Gl_092892(m, r) < 0)
        return -1;

loc_092864:
    /* 0x092864 tst.w $34(a4) */
    /* 0x092868 beq.b $92876 */
    if ((int16_t)rd16(m, a4 + 0x34u) != 0) {
        /* 0x09286A lea.l $92a74(pc), a0 */
        r->a[0] = 0x092A74u;
        /* 0x09286E jsr $2947a.l */
        push_long(m, r, 0x092874u);
        if (Gl_02947A(m, r) < 0)
            return -1;
    } else {
        /* 0x092876 lea.l $92978(pc), a0 */
        r->a[0] = 0x092978u;
        /* 0x09287A jsr $2947a.l */
        push_long(m, r, 0x092880u);
        if (Gl_02947A(m, r) < 0)
            return -1;
    }
    /* 0x092880 subq.w #$1, $36(a4) */
    wr16(m, a4 + 0x36u, rd16(m, a4 + 0x36u) - 1u);
    /* 0x092884 bne.b $9288c */
    if ((int16_t)rd16(m, a4 + 0x36u) == 0) {
        /* 0x092886 move.b #$1, $7d(a4) */
        wr8(m, a4 + 0x7Du, 1u);
    }
    /* 0x09288C rts */
    r->a[7] += 4u;
    return 0;

loc_09288E:
    /* 0x09288E clr.w (a4) */
    wr16(m, a4, 0u);
    /* 0x092890 rts */
    r->a[7] += 4u;
    return 0;
}
