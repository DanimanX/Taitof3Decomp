/* ROM 0x0BD7DA: wall bump of the enemy A6: hitting the right wall (bit 2 of
 * +1) steps back by D5 to the left, the left wall (bit 3) to the right; either
 * turns it around (+0x66) and counts the turn (+0x6A). */
#include "bb_auto.h"

int Bb_0BD7DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t f = rd8(m, a6 + 1u);

    if (f & 0x04u)                             /* 0x0BD7DA */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) - r->d[5]); /* 0x0BD7E2 */
    else if (f & 0x08u)                        /* 0x0BD7F2 */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[5]); /* 0x0BD7FA */
    if (f & 0x0Cu) {
        wr8(m, a6 + 0x66u, (uint8_t)(rd8(m, a6 + 0x66u) ^ 1u)); /* bchg #0,$66(a6) */
        wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) + 1u)); /* addq.b #1,$6a(a6) */
    }
    r->a[7] += 4u;                             /* rts */
    return 0;
}
