/* ROM 0x0A66EC: save D2/D3/D7, load D3 from A4+4, call Ea_0A6746, restore D2/D3/D7, return */
#include "ea_auto.h"

int Ea_0A66EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d2 = r->d[2], d3 = r->d[3], d7 = r->d[7];
    uint32_t a4 = r->a[4];

    r->a[7] = sp - 12u;                          /* 0x0A66EC movem.l d2-d3/d7, -(a7) */
    wr32(m, r->a[7] + 0u, d2);
    wr32(m, r->a[7] + 4u, d3);
    wr32(m, r->a[7] + 8u, d7);

    d3 = rd32(m, a4 + 4u);                       /* 0x0A66F0 move.l $4(a4), d3 */
    r->d[3] = d3;

    push_long(m, r, 0x0A66F8u);                  /* 0x0A66F4 bsr.w $a6746 */
    Ea_0A6746(m, r);

    d2 = rd32(m, r->a[7] + 0u);                  /* 0x0A66F8 movem.l (a7)+, d2-d3/d7 */
    d3 = rd32(m, r->a[7] + 4u);
    d7 = rd32(m, r->a[7] + 8u);
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[7] = d7;
    r->a[7] = sp + 4u;                           /* 0x0A66FC rts */

    return 0;
}
