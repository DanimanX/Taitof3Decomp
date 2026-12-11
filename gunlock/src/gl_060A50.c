/* ROM 0x060A50: update all eight part timers, arm 0x50-tick sequence at A4+0x100, and trigger sound 0x4F if any part is alive. */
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

/* ROM 0x0623F0: store D0.w timer and reset phase index to -1 at A3. */
static void s_0623F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    wr16(m, a3 + 0u, (uint16_t)r->d[0]);                /* 0x0623F0 move.w d0, (a3) */
    wr16(m, a3 + 2u, 0xFFFFu);                           /* 0x0623F2 move.w #$ffff, $2(a3) */
    r->a[7] += 4u;                                       /* 0x0623F8 rts */
}

int Gl_060A50(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3, a2;
    uint16_t d5, d7;

    push_long(m, r, 0x00060A56u);                        /* 0x060A50 jsr $63676.l */
    if (Gl_063676(m, r) < 0)
        return -1;

    wr8(m, a4 + 0xF8u, 0u);                              /* 0x060A56 sf.b $f8(a4) */
    d7 = 7u;                                             /* 0x060A5A moveq #$7, d7 */
    a3 = a4 + 0x100u;                                    /* 0x060A5C lea.l $100(a4), a3 */
    a2 = a4 + 0x160u;                                    /* 0x060A60 lea.l $160(a4), a2 */
    d5 = 8u;                                             /* 0x060A64 moveq #$8, d5 */

    for (;;) {
        uint16_t idx = (uint16_t)((rd16(m, a2 + 8u) & 3u) * 2u); /* 0x060A66..0x060A72 */
        uint32_t a1 = a2 + 0x14u + idx;                  /* 0x060A74 adda.l d0, a1 */
        r->a[1] = a1;
        if ((int16_t)rd16(m, a1) < 0)                    /* 0x060A76..0x060A78 tst.w (a1) ; bpl.b */
            d5 = (uint16_t)(d5 - 1u);                    /* 0x060A7A subq.w #1, d5 */
        wr16(m, a2 + 0x1Cu, 0x00B8u);                    /* 0x060A7C move.w #$b8, $1c(a2) */
        r->d[0] = 0x00000050u;                           /* 0x060A82 moveq #$50, d0 */
        r->a[3] = a3;
        push_long(m, r, 0x00060A88u);                    /* 0x060A84 jsr $623f0(pc) */
        s_0623F0(m, r);
        a2 += 0x20u;                                     /* 0x060A88 lea.l $20(a2), a2 */
        a3 += 4u;                                        /* 0x060A8C lea.l $4(a3), a3 */
        if (d7-- == 0u)                                  /* 0x060A90 dbra d7, $60a66 */
            break;
    }

    r->d[5] = set_word(r->d[5], d5);
    r->d[7] = 0x0000FFFFu;
    r->a[2] = a2;
    r->a[3] = a3;

    if (d5 == 0u) {                                      /* 0x060A94..0x060A96 tst.w d5 ; beq.b */
        /* 0x060AA6..0x060AAA (no capture reaches it yet, not counted) */
        wr8(m, a4 + 0xF8u, 0u);
        r->a[7] += 4u;
        return 0;
    }

    push_word(m, r, 0x004Fu);                            /* 0x060A98 move.w #$4f, -(a7) */
    push_long(m, r, 0x00060AA2u);                        /* 0x060A9C jsr $b562a.l */
    if (s_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                       /* 0x060AA2 addq.l #2, a7 */
    r->a[7] += 4u;                                       /* 0x060AA4 rts */
    return 0;
}
