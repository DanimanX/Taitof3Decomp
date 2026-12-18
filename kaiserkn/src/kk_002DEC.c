/* ROM 0x002DEC: fill (D3.w + 1) longs starting at A4 with A3. */
#include "kk_auto.h"

int Kk_002DEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d1 = r->a[3];                            /* 0x002DEC move.l a3, d1 */
    uint16_t cnt = (uint16_t)r->d[3];

    r->d[1] = d1;
    do {
        wr32(m, a4, d1);                              /* 0x002DEE move.l d1, (a4)+ */
        a4 += 4u;
    } while ((cnt--) != 0u);                          /* 0x002DF0 dbra d3, $2dee */

    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0xFFFFu;
    r->a[4] = a4;
    r->a[7] += 4u;                                    /* 0x002DF4 rts */
    return 0;
}
