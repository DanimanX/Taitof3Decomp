/* ROM 0x092378: store D0-D2 to object at A4 and set continuation (A6) = 0x092384. */
#include "pb_auto.h"

int Pb_092378(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];

    wr32(m, a4 + 0u, r->d[0]);                      /* 0x092378 movem.l d0-d2, (a4) */
    wr32(m, a4 + 4u, r->d[1]);
    wr32(m, a4 + 8u, r->d[2]);
    wr32(m, a6, 0x00092384u);                       /* 0x09237C move.l #$92384, (a6) */
    r->a[7] += 4u;                                  /* 0x092382 rts */
    return 0;
}
