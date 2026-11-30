/* ROM 0x0EEF92: collect the live, shown objects (flags 0x84 both set in the
 * first byte) of the table *(A5-0x73A0) (stride A5-0x739C, count
 * A5-0x739A + 1) into the list at A0 as (offset from A5, priority word
 * +0x12) pairs; the count is added to A5-0x73A4. */
#include "bb_auto.h"

int Bb_0EEF92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a1 = rd32(m, a5 - 0x73A0u), a0 = r->a[0];
    uint16_t d1 = rd16(m, a5 - 0x739Cu), d0 = rd16(m, a5 - 0x739Au), d2 = 0u;
    uint8_t d4 = 0u;

    for (;;) {
        d4 = (uint8_t)(rd8(m, a1) & 0x84u);    /* 0x0EEFA0-0x0EEFA2 */
        if (d4 == 0x84u) {                     /* 0x0EEFA6 */
            r->d[3] = a1 - a5;                 /* 0x0EEFAC-0x0EEFAE */
            wr16(m, a0, (uint16_t)r->d[3]); a0 += 2u; /* 0x0EEFB0 */
            d2++;                              /* 0x0EEFB2 */
            wr16(m, a0, rd16(m, a1 + 0x12u)); a0 += 2u; /* 0x0EEFB4 */
        }
        a1 += (uint32_t)(int32_t)(int16_t)d1;  /* 0x0EEFB8 */
        if (d0-- == 0u)                        /* 0x0EEFBA dbra */
            break;
    }
    wr16(m, a5 - 0x73A4u, (uint16_t)(rd16(m, a5 - 0x73A4u) + d2)); /* 0x0EEFBE */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                             /* 0x0EEFC2 rts */
    return 0;
}
