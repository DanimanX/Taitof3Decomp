/* ROM 0x0C8086: generate 232 scanline offsets for either screen orientation. */
#include "ea_auto.h"

int Ea_0C8086(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0C8086..0x0C809C / 0x0C80B6..0x0C80C6: select the table and step. */
    int reverse = rd16(m, r->a[5] - 0x7EC2u) != 0;
    r->a[0] = reverse ? 0x624400u : 0x624430u;
    r->d[0] = set_word(r->d[0], 0xE7u);
    r->d[2] = 0x2469u;
    r->d[1] = r->d[2];

    /* 0x0C809E..0x0C80B0 / 0x0C80C8..0x0C80D8: emit each 9-bit offset. */
    do {
        uint32_t accumulator = r->d[1];
        uint32_t offset = (accumulator >> 16) - 0x10u;
        if (reverse)
            offset = 0u - offset;
        r->d[3] = (accumulator << 16) | (offset & 0x1FFu);
        wr16(m, r->a[0], (uint16_t)r->d[3]);
        r->a[0] += 2u;
        r->d[1] += r->d[2];
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));
    } while ((uint16_t)r->d[0] != 0xFFFFu);

    /* 0x0C80B4 / 0x0C80DC: RTS. */
    r->a[7] += 4u;
    return 0;
}
