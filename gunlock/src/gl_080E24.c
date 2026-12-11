/* ROM 0x080E24: Spawn twin explosion effects for a destroyed boss sub-part. */
#include "gl_auto.h"

/* ROM 0x03A606: Allocate a visual effect slot from alternating scan directions. */
static int sub_03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t direction_addr = r->a[5] + 0x620Du;
    uint8_t direction;
    uint32_t slot, stride;

    push_long(m, r, r->d[7]);
    direction = (uint8_t)~rd8(m, direction_addr);
    wr8(m, direction_addr, direction);

    slot = (direction & 0x80u) ? 0x41DD88u : 0x41C608u;
    stride = (direction & 0x80u) ? 0xFFFFFF80u : 0x80u;
    for (unsigned i = 0; i < 48u; ++i, slot += stride) {
        if (rd16(m, slot) != 0u) continue;
        wr16(m, slot, (uint16_t)r->d[3]);
        wr32(m, slot + 4u, rd32(m, 0x000394B4u + (uint32_t)((int32_t)(int16_t)r->d[3] * 4)));
        wr32(m, slot + 8u, r->d[0]);
        wr32(m, slot + 12u, r->d[1]);
        wr32(m, slot + 16u, r->d[2]);
        wr32(m, slot + 0x40u, r->d[4]);
        wr32(m, slot + 0x3Cu, 0u);
        wr16(m, slot + 0x34u, 0u);
        wr16(m, slot + 0x3Au, 0u);
        wr16(m, slot + 0x24u, 0x07FFu);
        wr16(m, slot + 0x26u, 0x07FFu);
        r->d[7] = rd32(m, r->a[7]);
        r->a[1] = slot;
        r->a[7] += 8u;
        return 0;
    }

    r->d[7] = rd32(m, r->a[7]);
    r->a[1] = 0u;
    r->a[7] += 8u;
    return 0;
}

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

static int spawn_side_fx(const f3mem_t *m, f3regs_t *r, int32_t mult, int32_t xoff,
                         uint32_t ret_fx, uint32_t ret_snd)
{
    uint32_t a4 = r->a[4];

    r->d[0] = (uint32_t)((int32_t)r->d[6] * mult) + rd32(m, a4 + 8u) + (uint32_t)xoff;
    r->d[1] = rd32(m, a4 + 0xE4u);
    r->d[2] = rd32(m, a4 + 0xE8u) - 0x100u;
    r->d[3] = set_word(r->d[3], 0x4Eu);
    r->d[4] = (uint32_t)rd16(m, a4 + 0x46u) << 16;
    push_long(m, r, ret_fx);
    sub_03A606(m, r);
    if (r->a[1] != 0u) {
        push_word(m, r, 0x31u);
        push_long(m, r, ret_snd);
        if (sub_0B562A(m, r) < 0) return -1;
        r->a[7] += 2u;
        wr32(m, r->a[1] + 0x18u, 0u);
        wr32(m, r->a[1] + 0x1Cu, 0u);
        wr32(m, r->a[1] + 0x20u, 0u);
    }
    return 0;
}

int Gl_080E24(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[2] + 1u, 0xFFu);                   /* 0x080E24 st.b $1(a2) */

    if (spawn_side_fx(m, r, -2389, -0x2800, 0x080E5Cu, 0x080E68u) < 0) { /* 0x080E28..0x080E72 */
        return -1;
    }
    if (spawn_side_fx(m, r, 0x955, 0x2800, 0x080EAAu, 0x080EB6u) < 0) {  /* 0x080E76..0x080EC0 */
        return -1;
    }

    r->a[7] += 4u;                                 /* 0x080EC4 rts */
    return 0;
}
