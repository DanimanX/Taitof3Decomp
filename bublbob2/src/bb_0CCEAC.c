/* ROM 0x0CCEAC: compute boss diagonal step D5 from phase table 0x0CCEFE[+0x60>>1],
 * adding 0x8000 for rage (+0x76 bit 5) and slow-entry acceleration (+1(A6) bits 0-1). */
#include "bb_auto.h"

int Bb_0CCEAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0w = (uint16_t)(rd16(m, a6 + 0x60u) >> 1); /* 0x0CCEAC-0x0CCEB0 */
    uint32_t d0 = rd32(m, 0x000CCEFEu + (uint32_t)(int16_t)d0w * 4u); /* 0x0CCEB2 */
    uint32_t d5 = r->d[5] + d0;                          /* 0x0CCEBA */

    r->d[0] = d0;
    if (rd8(m, a6 + 0x76u) & 0x20u)                      /* 0x0CCEBC-0x0CCEC2 */
        d5 += 0x00008000u;                               /* 0x0CCEC4 */
    if (!(rd8(m, a6 + 0x76u) & 0x01u)) {                 /* 0x0CCECA-0x0CCED0 */
        if ((rd8(m, a6 + 1u) & 0x02u) || (rd8(m, a6 + 1u) & 0x01u)) { /* 0x0CCED2-0x0CCEE0 */
            uint8_t cnt = (uint8_t)(rd8(m, a6 + 0x77u) + 1u); /* 0x0CCEE2 */

            wr8(m, a6 + 0x77u, cnt);
            if ((int8_t)cnt >= 2)                        /* 0x0CCEE6-0x0CCEEC blt */
                wr8(m, a6 + 0x76u, (uint8_t)(rd8(m, a6 + 0x76u) | 0x01u)); /* 0x0CCEEE */
            else
                d5 += 0x00008000u;                       /* 0x0CCEF6 */
        } else {
            d5 += 0x00008000u;                           /* 0x0CCEF6 */
        }
    }
    r->d[5] = d5;
    r->a[7] += 4u;                                       /* 0x0CCEFC rts */
    return 0;
}
