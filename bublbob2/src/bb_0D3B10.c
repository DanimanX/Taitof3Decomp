/* ROM 0x0D3B10: consume the proximity-check flag and follow a nearby target. */
#include "bb_auto.h"

int Bb_0D3B10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], target = r->a[0];
    uint8_t flags = rd8(m, a6 + 0x6Eu);                  /* 0x0D3B10 */
    if (flags & 2u) {                                    /* 0x0D3B16 */
        wr8(m, a6 + 0x6Eu, flags & ~2u);                /* 0x0D3B18 */
        uint16_t dy = (uint16_t)(rd16(m, a6 + 0xAu) - rd16(m, target + 0xAu)); /* 0x0D3B1E-0x0D3B22 */
        if (dy & 0x8000u)
            dy = (uint16_t)(0u - dy);                    /* 0x0D3B26-0x0D3B28 */
        r->d[1] = set_word(r->d[1], dy);
        uint16_t dx = (uint16_t)(rd16(m, a6 + 6u) - rd16(m, target + 6u)); /* 0x0D3B2A-0x0D3B2E */
        if (dx & 0x8000u)
            dx = (uint16_t)(0u - dx);                    /* 0x0D3B32-0x0D3B34 */
        r->d[2] = set_word(r->d[2], dx);
        if (dy != 0u && dy <= 0x40u)                    /* 0x0D3B36-0x0D3B3E */
            wr8(m, a6 + 0x63u, 2u);                     /* 0x0D3B40 */
    }
    r->a[7] += 4u;                                      /* 0x0D3B46 / 0x0D3B48 */
    return 0;
}
