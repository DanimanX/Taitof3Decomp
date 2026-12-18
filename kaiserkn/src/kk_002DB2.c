/* ROM 0x002DB2: copy (D3.w + 1) longs from (A3)+ to (A4)+. */
#include "kk_auto.h"

int Kk_002DB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint16_t d3w = (uint16_t)r->d[3];

    do {
        wr32(m, a4, rd32(m, a3));                                  /* 0x002DB2 move.l (a3)+,(a4)+ */
        a3 += 4u;
        a4 += 4u;
    } while (--d3w != 0xFFFFu);                                    /* 0x002DB4 dbra d3,$2db2 */

    r->a[3] = a3;
    r->a[4] = a4;
    r->d[3] = set_word(r->d[3], d3w);
    r->a[7] += 4u;                                                 /* 0x002DB8 rts */
    return 0;
}
