/* ROM 0x0517D2: save D0-D5 into (A4) and set state handler pointer (A6) to 0x0013316E. */
#include "pb_auto.h"

int Pb_0517D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];

    wr32(m, a4 + 0u, r->d[0]);                     /* 0x0517D2 movem.l d0-d5, (a4) */
    wr32(m, a4 + 4u, r->d[1]);
    wr32(m, a4 + 8u, r->d[2]);
    wr32(m, a4 + 12u, r->d[3]);
    wr32(m, a4 + 16u, r->d[4]);
    wr32(m, a4 + 20u, r->d[5]);
    wr32(m, a6, 0x0013316Eu);                       /* 0x0517D6 move.l #$13316e, (a6) */
    r->a[7] += 4u;                                  /* 0x0517DC rts */
    return 0;
}
