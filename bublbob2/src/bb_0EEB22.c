/* ROM 0x0EEB22: blit helper: D3+1 rows of D2+1 (D0|0x8000, packed) word pairs
 * written forward; the first row starts D3<<8 bytes into D1 and every further
 * row is one 0x100 lower while D3 counts down, so the rows fill the block
 * bottom-up. */
#include "bb_auto.h"

int Bb_0EEB22(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1, d1;
    uint16_t d3, d4;

    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | 0x8000u)); /* 0x0EEB22 */
    d3 = (uint16_t)r->d[3];                            /* 0x0EEB26/0x0EEB28 */
    d1 = r->d[1] + ((uint32_t)d3 << 8);                /* 0x0EEB2A/0x0EEB2C */

    for (;;) {
        a1 = d1;                                       /* 0x0EEB2E movea.l d1,a1 */
        d1 -= 0x100u;                                  /* 0x0EEB30 */
        d4 = (uint16_t)r->d[2];                        /* 0x0EEB36 */
        for (;;) {
            wr16(m, a1, (uint16_t)r->d[0]);            /* 0x0EEB38 */
            a1 += 2u;
            wr16(m, a1, rd16(m, r->a[0]));             /* 0x0EEB3A */
            a1 += 2u;
            r->a[0] += 2u;
            d4 = (uint16_t)(d4 - 1u);
            if (d4 == 0xFFFFu)                         /* 0x0EEB3C dbra d4 */
                break;
        }
        d3 = (uint16_t)(d3 - 1u);
        if (d3 == 0xFFFFu)                             /* 0x0EEB40 dbra d3 */
            break;
    }

    r->d[1] = d1;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
    r->a[1] = a1;
    r->a[7] += 4u;                                     /* 0x0EEB44 rts */
    return 0;
}
