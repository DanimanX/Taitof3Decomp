/* ROM 0x0CCD62: edge-transition handler 0 (bottom-right): steer +0x62(A6)
 * when hitting horizontal (+1 bit 2) or vertical (+2 bit 0) screen edges,
 * otherwise increment D2.b. */
#include "bb_auto.h"

int Bb_0CCD62(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 1u) & 0x04u) {             /* 0x0CCD62-0x0CCD68 */
        if (rd8(m, a6 + 2u) & 0x01u)           /* 0x0CCD6A-0x0CCD70 */
            wr8(m, a6 + 0x62u, 2u);            /* 0x0CCD72 */
        else
            wr8(m, a6 + 0x62u, 1u);            /* 0x0CCD8A */
    } else if (rd8(m, a6 + 2u) & 0x01u) {      /* 0x0CCD7A-0x0CCD80 */
        wr8(m, a6 + 0x62u, 3u);                /* 0x0CCD82 */
    } else {
        uint8_t b = (uint8_t)((r->d[2] & 0xFFu) + 1u); /* 0x0CCD92 addq.b #1,d2 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | b;
    }
    r->a[7] += 4u;                             /* 0x0CCD78/0x0CCD88/0x0CCD90/0x0CCD94 rts */
    return 0;
}
