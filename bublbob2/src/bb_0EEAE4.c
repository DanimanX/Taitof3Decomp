/* ROM 0x0EEAE4: blit helper: D3+1 rows of D2+1 word pairs forward from A0 to
 * D1 (D0 first, then the data word); the row address in D1 advances 0x100 for
 * every row and A1 ends past the last word written. */
#include "bb_auto.h"

int Bb_0EEAE4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1, d1 = r->d[1];
    uint16_t d3 = (uint16_t)r->d[3], d4;

    for (;;) {
        a1 = d1;                                       /* 0x0EEAE4 movea.l d1,a1 */
        d1 += 0x100u;                                  /* 0x0EEAE6 */
        d4 = (uint16_t)r->d[2];                        /* 0x0EEAEC */
        for (;;) {
            wr16(m, a1, (uint16_t)r->d[0]);            /* 0x0EEAEE */
            a1 += 2u;
            wr16(m, a1, rd16(m, r->a[0]));             /* 0x0EEAF0 */
            a1 += 2u;
            r->a[0] += 2u;
            d4 = (uint16_t)(d4 - 1u);
            if (d4 == 0xFFFFu)                         /* 0x0EEAF2 dbra d4 */
                break;
        }
        d3 = (uint16_t)(d3 - 1u);
        if (d3 == 0xFFFFu)                             /* 0x0EEAF6 dbra d3 */
            break;
    }

    r->d[1] = d1;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
    r->a[1] = a1;
    r->a[7] += 4u;                                     /* 0x0EEAFA rts */
    return 0;
}
