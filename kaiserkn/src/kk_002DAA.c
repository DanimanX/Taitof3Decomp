/* ROM 0x002DAA: copy (D3.w + 1) words from (A3)+ to (A4)+. */
#include "kk_auto.h"

int Kk_002DAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint16_t d3w = (uint16_t)r->d[3];

    do {
        wr16(m, a4, rd16(m, a3));                                  /* 0x002DAA move.w (a3)+,(a4)+ */
        a3 += 2u;
        a4 += 2u;
    } while (--d3w != 0xFFFFu);                                    /* 0x002DAC dbra d3,$2daa */

    r->a[3] = a3;
    r->a[4] = a4;
    r->d[3] = set_word(r->d[3], d3w);
    r->a[7] += 4u;                                                 /* 0x002DB0 rts */
    return 0;
}
