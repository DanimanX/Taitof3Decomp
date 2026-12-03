/* ROM 0x0CDCBC: decrement attack timer +0x62 and arm shot state +0x6D when it expires and bit 7 of +0x2 is clear. */
#include "bb_auto.h"

int Bb_0CDCBC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x6Du) == 0u && rd8(m, a6 + 0x69u) == 0u) { /* 0x0CDCBC-0x0CDCC6 */
        uint16_t t = (uint16_t)(rd16(m, a6 + 0x62u) - 1u);

        wr16(m, a6 + 0x62u, t);                /* 0x0CDCC8 */
        if (t & 0x8000u) {                     /* 0x0CDCCC bpl */
            uint16_t d0 = (uint16_t)(rd16(m, a6 + 0x78u) << 1); /* 0x0CDCCE-0x0CDCD2 */

            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            wr16(m, a6 + 0x62u, d0);           /* 0x0CDCD4 */
            if (!(rd8(m, a6 + 2u) & 0x80u)) {  /* 0x0CDCD8-0x0CDCDE */
                wr8(m, a6 + 0x6Du, 1u);        /* 0x0CDCE0 */
                wr32(m, a6 + 0x2Au, 0x000CD718u); /* 0x0CDCE6 */
                wr16(m, a6 + 0x2Eu, 0u);       /* 0x0CDCEE */
            }
        }
    }
    r->a[7] += 4u;                             /* 0x0CDCF2 rts */
    return 0;
}
