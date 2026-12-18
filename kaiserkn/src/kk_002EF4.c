/* ROM 0x002EF4: unpack (D3.w + 1) 3-byte records (high byte + low word) from (A3)+ to (A4)+ as longs. */
#include "kk_auto.h"

int Kk_002EF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint16_t d3w = (uint16_t)r->d[3];
    uint32_t d0 = 0u;

    do {
        uint8_t hi = rd8(m, a3);                                   /* 0x002EF4..0x002EF8 moveq #0,d0 ; move.b (a3)+,d0 ; swap d0 */
        uint16_t lo;
        a3 += 1u;
        lo = rd16(m, a3);                                          /* 0x002EFA move.w (a3)+,d0 */
        a3 += 2u;
        d0 = ((uint32_t)hi << 16) | (uint32_t)lo;
        wr32(m, a4, d0);                                           /* 0x002EFC move.l d0,(a4)+ */
        a4 += 4u;
    } while (d3w-- != 0u);                                         /* 0x002EFE dbra d3,$2ef4 */

    r->d[0] = d0;
    r->d[3] = set_word(r->d[3], d3w);
    r->a[3] = a3;
    r->a[4] = a4;
    r->a[7] += 4u;                                                 /* 0x002F02 rts */
    return 0;
}
