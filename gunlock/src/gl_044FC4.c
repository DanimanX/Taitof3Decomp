/* ROM 0x044FC4: Initialize the object phase and request sound 0x4F. */
#include "gl_auto.h"

/* ROM 0x0B55EA: Copy a staged packet into sound DPRAM and advance the ring index. */
static void write_sound_packet(const f3mem_t *m, f3regs_t *r, uint32_t return_pc,
                               uint16_t *index, uint16_t header, const uint8_t *payload)
{
    uint32_t staging = r->a[5] + 0x7122u;
    unsigned count = header >> 8;
    wr16(m, staging, header);
    for (unsigned i = 0; i < count - 2u; ++i)
        wr8(m, staging + 2u + i, payload[i]);

    push_long(m, r, return_pc);
    /* 0x0B55EA..0x0B5604 */
    for (unsigned i = 0; i < count; ++i) {
        wr8(m, 0xC00000u + *index, rd8(m, staging + i));
        *index = (uint16_t)((*index + 1u) & 0x3FFu);
    }
    r->a[7] += 4u; /* 0x0B5608 */
}

/* ROM 0x0B574E: Replace the active sound effect and queue setup and start packets. */
static void queue_sound_effect(const f3mem_t *m, f3regs_t *r, uint16_t *index, uint32_t effect)
{
    uint8_t bank = rd8(m, effect); /* 0x0B574E..0x0B5750 */
    uint8_t channel = rd8(m, effect + 2u);
    uint16_t offset = (uint16_t)((bank - 1u) * 8u); /* 0x0B5752..0x0B5756 */
    offset = (offset & 0xFF00u) | (uint8_t)(offset + channel); /* 0x0B5758 */
    uint32_t slot = r->a[5] + 0x7075u + (int16_t)offset;
    push_long(m, r, slot);                        /* 0x0B575C */
    uint8_t current = rd8(m, slot);               /* 0x0B5762 */
    uint8_t replacement = rd8(m, effect + 5u);
    if (current != 0u) {                         /* 0x0B5768 */
        const uint8_t payload[] = {bank, channel, current}; /* 0x0B576A..0x0B5778 */
        write_sound_packet(m, r, 0x0B577Eu, index, 0x058Fu, payload); /* 0x0B577A */
    }

    const uint8_t setup[] = {bank, channel, rd8(m, effect + 3u), rd8(m, effect + 4u)}; /* 0x0B577E..0x0B5790 */
    write_sound_packet(m, r, 0x0B5798u, index, 0x068Du, setup); /* 0x0B5794 */
    const uint8_t start[] = {bank, channel, replacement, rd8(m, effect + 1u)}; /* 0x0B5798..0x0B57AA */
    write_sound_packet(m, r, 0x0B57B2u, index, 0x068Eu, start); /* 0x0B57AE */

    wr8(m, rd32(m, r->a[7]), replacement);        /* 0x0B57B2..0x0B57B4 */
    r->a[7] += 8u;                               /* 0x0B57B8 */
}

/* ROM 0x0B562A: Gate and dispatch the requested sound effect. */
static int request_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    /* 0x0B562A..0x0B563C */
    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) == 0u &&
        (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u)) {
        r->a[7] += 4u;
        return 0;
    }
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) { /* 0x0B563E..0x0B5642 */
        r->a[7] += 4u;
        return 0;
    }

    push_movem(m, r, 0x0707u);                   /* 0x0B5644 */
    int16_t command = (int16_t)rd16(m, sp + 4u);
    if (rd8(m, a5 + 0x70A0u) == 0u && command >= 0 &&
        command <= (int16_t)rd16(m, 0x0B5EB4u)) { /* 0x0B5648..0x0B565C */
        uint16_t index = rd16(m, 0xC00480u) >> 1; /* 0x0B565E..0x0B5668 */
        uint32_t table = rd32(m, a5 + 0x709Cu);    /* 0x0B566A */
        uint32_t descriptor = rd32(m, table + (uint32_t)command * 4u); /* 0x0B566E */
        uint8_t kind = rd8(m, descriptor);       /* 0x0B5672..0x0B5674 */
        int16_t displacement = (int16_t)rd16(m, 0x0B568Eu + kind * 2u); /* 0x0B5676 */
        /* 0x0B567A..0x0B567C: nop. */
        push_long(m, r, 0x0B5682u);               /* 0x0B567E */
        if (0x0B568Eu + displacement != 0x0B574Eu)
            return -1; /* 0x0B568E dispatch alternatives (no capture reaches them yet, not counted). */
        queue_sound_effect(m, r, &index, descriptor + 1u);
        wr16(m, 0xC00480u, (uint16_t)(index * 2u)); /* 0x0B5682..0x0B5684 */
    }
    /* 0x0B5688..0x0B568C: the saved registers are unchanged by the model. */
    r->a[7] = sp + 4u;
    return 0;
}

int Gl_044FC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    wr32(m, object + 0x2C8u, 0x044FE8u); /* 0x044FC4 */
    wr16(m, object + 0x2C0u, 0xFFFFu);   /* 0x044FCC */
    wr16(m, object + 0x2C2u, 0u);        /* 0x044FD2 */
    wr16(m, object + 0x2C4u, 0u);        /* 0x044FD6 */
    push_word(m, r, 0x4Fu);              /* 0x044FDA */
    push_long(m, r, 0x044FE4u);          /* 0x044FDE */
    if (request_sound(m, r) != 0)
        return -1;
    r->a[7] += 2u;                       /* 0x044FE4 */
    r->a[7] += 4u;                       /* 0x044FE6 */
    return 0;
}
