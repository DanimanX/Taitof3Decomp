/* ROM 0x002DF6: rotate (D3.w + 2) longs at A4 left by one slot (first element moves to last). */
#include "kk_auto.h"

int Kk_002DF6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d1;
    uint16_t cnt = (uint16_t)(r->d[3] & 0xFFFFu);

    d1 = rd32(m, a4);                                              /* 0x002DF6 move.l (a4)+, d1 */
    a4 += 4u;
    do {
        uint32_t v = rd32(m, a4);                                  /* 0x002DF8 move.l (a4)+, -$8(a4) */
        a4 += 4u;
        wr32(m, a4 - 8u, v);
    } while ((cnt--) != 0u);                                       /* 0x002DFC dbra d3, $2df8 */
    wr32(m, a4 - 4u, d1);                                          /* 0x002E00 move.l d1, -$4(a4) */

    r->d[1] = d1;
    r->d[3] = set_word(r->d[3], 0xFFFFu);
    r->a[4] = a4;
    r->a[7] += 4u;                                                 /* 0x002E04 rts */
    return 0;
}
