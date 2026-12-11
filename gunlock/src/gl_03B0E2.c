/* ROM 0x03B0E2: Initialize a trail effect and occasionally spawn a companion. */
#include "gl_auto.h"

/* ROM 0x0B55EA: copy the staging packet into the sound ring and advance its index. */
static void write_sound_packet(const f3mem_t *m, f3regs_t *r, uint32_t return_pc,
                               uint16_t *index, uint16_t header, const uint8_t *payload)
{
    uint32_t staging = r->a[5] + 0x7122u;
    unsigned count = header >> 8;

    /* Each caller fills the work RAM packet before its BSR. */
    wr16(m, staging, header);
    for (unsigned i = 0; i < count - 2u; ++i)
        wr8(m, staging + 2u + i, payload[i]);
    push_long(m, r, return_pc);

    /* 0x0B55EA..0x0B5608 */
    for (unsigned i = 0; i < count; ++i) {
        wr8(m, 0xc00000u + *index, rd8(m, staging + i));
        *index = (uint16_t)((*index + 1u) & 0x3ffu);
    }
    r->a[7] += 4u;
}

/* ROM 0x0B574E: queue a replacement and two setup packets for an effect. */
static void queue_sound_effect(const f3mem_t *m, f3regs_t *r,
                               uint16_t *index, uint32_t effect)
{
    /* 0x0B574E..0x0B5768 */
    uint8_t bank = rd8(m, effect);
    uint8_t channel = rd8(m, effect + 2u);
    uint16_t slot_offset = (uint16_t)((bank - 1u) * 8u);
    slot_offset = (slot_offset & 0xff00u) | (uint8_t)(slot_offset + channel);
    uint32_t slot = r->a[5] + 0x7075u + (uint32_t)(int16_t)slot_offset;
    push_long(m, r, slot);
    uint8_t current = rd8(m, slot);
    uint8_t replacement = rd8(m, effect + 5u);
    if (current != 0u) {
        /* 0x0B576A..0x0B577A */
        const uint8_t payload[] = {bank, channel, current};
        write_sound_packet(m, r, 0x0b577eu, index, 0x058fu, payload);
    }

    /* 0x0B577E..0x0B5794 */
    const uint8_t setup[] = {bank, channel, rd8(m, effect + 3u), rd8(m, effect + 4u)};
    write_sound_packet(m, r, 0x0b5798u, index, 0x068du, setup);

    /* 0x0B5798..0x0B57AE */
    const uint8_t start[] = {bank, channel, replacement, rd8(m, effect + 1u)};
    write_sound_packet(m, r, 0x0b57b2u, index, 0x068eu, start);

    /* 0x0B57B2..0x0B57B8 */
    wr8(m, rd32(m, r->a[7]), replacement);
    r->a[7] += 8u;
}

/* ROM 0x0B562A: Submit a conditional sound command. */
static int rom_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t entry_sp = r->a[7];

    /* 0x0B562A..0x0B5642 gate writes on sound state. */
    if ((int8_t)rd8(m, a5 - 0x5d1cu) >= 0 &&
        (rd8(m, a5 - 0x5d50u) == 0u || rd8(m, a5 - 0x5cf7u) == 0u)) {
        r->a[7] += 4u;
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x7f5cu) < 0) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x0B5644 preserve D0-D2/A0-A2, including their stack image. */
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->a[i]);
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->d[i]);

    /* 0x0B5648..0x0B565C validate the command. */
    int16_t command = (int16_t)rd16(m, entry_sp + 4u);
    if (rd8(m, a5 + 0x70a0u) == 0u && command >= 0 &&
        command <= (int16_t)rd16(m, 0x0b5eb4u)) {
        /* 0x0B565E..0x0B567E load the effect descriptor and dispatch its kind. */
        uint16_t index = rd16(m, 0xc00480u) >> 1;
        uint32_t table = rd32(m, a5 + 0x709cu);
        uint32_t descriptor = rd32(m, table + (uint32_t)command * 4u);
        uint8_t kind = rd8(m, descriptor);
        if (kind != 2u)
            return -1;
        push_long(m, r, 0x0b5682u);
        queue_sound_effect(m, r, &index, descriptor + 1u);

        /* 0x0B5682..0x0B5684 publish the sound write pointer. */
        wr16(m, 0xc00480u, (uint16_t)(index * 2u));
    }

    /* 0x0B5688..0x0B568C The model leaves the saved registers untouched. */
    r->a[7] = entry_sp + 4u;
    return 0;
}

int Gl_03B0E2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[4];
    const uint32_t work = r->a[5];

    push_word(m, r, 0x31u);                                          /* 0x03B0E2 */
    push_long(m, r, 0x03B0ECu);                                      /* 0x03B0E6 */
    if (rom_0B562A(m, r) != 0)
        return -1;
    r->a[7] += 2u;                                                   /* 0x03B0EC */
    wr32(m, object + 0x10u, 0u);                                     /* 0x03B0EE */
    wr32(m, object + 0x20u, 0u);                                     /* 0x03B0F2 */

    uint16_t cooldown = (uint16_t)(rd16(m, work + 0x6218u) - 1u);     /* 0x03B0F6 */
    wr16(m, work + 0x6218u, cooldown);
    if ((int16_t)cooldown < 0) {                                     /* 0x03B0FA */
        r->d[6] = set_word(r->d[6], rd16(m, object + 2u));            /* 0x03B0FE */
        r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] & 0x1Fu);       /* 0x03B102 */
        r->d[7] = rd32(m, work - 0x7F0Au);                           /* 0x03B106 */
        unsigned shift = (uint16_t)r->d[6];
        r->d[7] = (r->d[7] >> shift) | (r->d[7] << ((32u - shift) & 31u)); /* 0x03B10A */
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                /* 0x03B10C */
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] & 7u);           /* 0x03B10E */
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + 4u);           /* 0x03B112 */
        wr16(m, work + 0x6218u, (uint16_t)r->d[0]);                   /* 0x03B114 */
        r->d[4] = (r->d[4] >> 8) | (r->d[4] << 24);                   /* 0x03B118 */
        r->d[4] &= 0xFF000000u;                                      /* 0x03B11A */
        push_long(m, r, 0x03B124u);                                  /* 0x03B120 */
        if (Gl_03B0A4(m, r) != 0)
            return -1;
    }

    wr32(m, object + 0x60u, 0x03B9B8u);                              /* 0x03B35C */
    wr32(m, object + 0x64u, 0x0C4CCCu);                              /* 0x03B364 */
    return Gl_03B450(m, r);                                           /* 0x03B36C */
}
