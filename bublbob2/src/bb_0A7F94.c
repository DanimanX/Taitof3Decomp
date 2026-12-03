/* ROM 0x0A7F94: if both wall-bounce bits 0 and 1 of +0x65 are set, promote to bit 2 and clear bits 0-1. */
#include "bb_auto.h"

int Bb_0A7F94(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t d0 = (uint8_t)(rd8(m, a6 + 0x65u) & 0x03u); /* 0x0A7F94-0x0A7F98 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    if (d0 == 0x03u) {                                 /* 0x0A7F9C-0x0A7FA0 */
        uint8_t v = rd8(m, a6 + 0x65u);
        v = (uint8_t)((v | 0x04u) & ~0x03u);           /* 0x0A7FA4-0x0A7FB0 */
        wr8(m, a6 + 0x65u, v);
    }
    r->a[7] += 4u;                                     /* 0x0A7FA2 / 0x0A7FB6 rts */
    return 0;
}
