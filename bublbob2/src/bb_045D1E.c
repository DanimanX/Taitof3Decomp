/* ROM 0x045D1E: mark eligible tracked bubbles when at least 20 are active. */
#include "bb_auto.h"

int Bb_045D1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if (!((uint16_t)(rd16(m, a5 + 0x35Au) - 0x14u) & 0x8000u)) { /* 0x045D1E-0x045D24 */
        r->a[0] = a5 + 0x35Cu;                                 /* 0x045D26 */
        r->d[0] = 3u;                                          /* 0x045D2A */
        do {
            r->a[1] = rd32(m, r->a[0]);                         /* 0x045D2C */
            r->a[0] += 4u;
            uint32_t bubble = r->a[1];
            if (bubble && (rd8(m, bubble) & 0x80u) &&           /* 0x045D2E-0x045D3A */
                !rd32(m, bubble + 0x22u) &&                     /* 0x045D3C-0x045D40 */
                ((uint8_t)(rd8(m, bubble + 0x2Bu) - 2u) & 0x80u)) /* 0x045D42-0x045D48 */
                wr8(m, bubble + 0x2Bu, 2u);                     /* 0x045D4A */
            wr32(m, r->a[0] - 4u, 0u);                          /* 0x045D50 */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u)); /* 0x045D58 */
        } while ((uint16_t)r->d[0] != 0xFFFFu);
    }
    r->a[7] += 4u;                                             /* 0x045D5C */
    return 0;
}
