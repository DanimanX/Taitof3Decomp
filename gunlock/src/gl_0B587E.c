/* ROM 0x0B587E: Queue the active sound slots in the sound DPRAM ring. */
#include "gl_auto.h"

/* ROM 0x0B55EA: Copy a length-prefixed packet to the sound ring. */
static uint16_t write_sound_packet(const f3mem_t *m, f3regs_t *r,
                                   uint32_t dpram, uint16_t index)
{
    uint32_t packet = r->a[5] + 0x7122u;               /* 0x0B55EA */
    uint8_t byte = rd8(m, packet++);                    /* 0x0B55EE..0x0B55F0 */
    uint16_t remaining = byte;

    for (;;) {
        wr8(m, dpram + index, byte);                    /* 0x0B55F2 / 0x0B55FA */
        index = (index + 1u) & 0x03FFu;                /* 0x0B55FE..0x0B5600 */
        if (--remaining == 0u)                        /* 0x0B55F6 / 0x0B55F8 / 0x0B5604 */
            break;
        byte = rd8(m, packet++);                       /* 0x0B55FA */
    }
    r->a[7] += 4u;                                    /* 0x0B5608 */
    return index;
}

int Gl_0B587E(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x071Fu);                         /* 0x0B587E */
    const uint32_t saved_sp = r->a[7];
    const uint32_t dpram = 0x00C00000u;                /* 0x0B5882 */
    uint16_t index = rd16(m, dpram + 0x480u) >> 1;     /* 0x0B5888..0x0B588C */
    const uint32_t a5 = r->a[5];
    const uint32_t packet = a5 + 0x7122u;

    /* 0x0B588E branches to the common slot scan at 0x0B58DA. */
    for (unsigned channel = 1u; channel <= 4u; ++channel) { /* 0x0B58DA..0x0B58E2 / 0x0B5914..0x0B5916 */
        for (unsigned slot = 1u; slot <= 8u; ++slot) {      /* 0x0B58E4 / 0x0B590C..0x0B5912 */
            unsigned offset = 8u * (channel - 1u) + slot;  /* 0x0B58E6..0x0B58EE */
            uint8_t value = rd8(m, a5 + 0x7075u + offset); /* 0x0B58F0..0x0B58F6 */
            if (value == 0u)                               /* 0x0B58F8 */
                continue;

            wr16(m, packet, 0x058Fu);                     /* 0x0B58FA..0x0B58FE */
            wr8(m, packet + 2u, (uint8_t)channel);         /* 0x0B5902 */
            wr8(m, packet + 3u, (uint8_t)slot);            /* 0x0B5904 */
            wr8(m, packet + 4u, value);                    /* 0x0B5906 */
            push_long(m, r, 0x000B590Cu);                  /* 0x0B5908 */
            index = write_sound_packet(m, r, dpram, index);
        }
    }

    uint16_t write_offset = (uint16_t)(index * 2u);    /* 0x0B591A */
    wr16(m, dpram + 0x480u, write_offset);             /* 0x0B591C */
    r->sr = (r->sr & ~0x1Fu) |
            ((write_offset & 0x8000u) ? 0x08u : 0u) |
            (write_offset == 0u ? 0x04u : 0u);        /* 0x0B591A..0x0B591C */

    for (unsigned i = 0; i < 5u; ++i)                 /* 0x0B5920 */
        r->d[i] = rd32(m, saved_sp + 4u * i);
    for (unsigned i = 0; i < 3u; ++i)
        r->a[i] = rd32(m, saved_sp + 20u + 4u * i);
    r->a[7] = saved_sp + 36u;                          /* 0x0B5920 / 0x0B5924 */
    return 0;
}
