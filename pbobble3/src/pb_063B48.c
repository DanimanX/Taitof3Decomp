/* ROM 0x063B48: initialize object state pointers at A4 (+0x00, +0x0C..+0x20). */
#include "pb_auto.h"

int Pb_063B48(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = a4 + 0x34u;
    uint32_t a6 = 0x00063B78u;

    wr32(m, a4 + 0x0Cu, 0x00003B98u);               /* 0x063B48 move.l #$3b98, $c(a4) */
    wr32(m, a4 + 0x10u, 0x00003B9Eu);               /* 0x063B50 move.l #$3b9e, $10(a4) */
    wr32(m, a4 + 0x14u, 0x00003BA4u);               /* 0x063B58 move.l #$3ba4, $14(a4) */
    wr32(m, a4 + 0x18u, 0x00003BAAu);               /* 0x063B60 move.l #$3baa, $18(a4) */
    wr32(m, a4 + 0x20u, a0);                        /* 0x063B68..0x063B6C lea $34(a4), a0 ; move.l a0, $20(a4) */
    wr32(m, a4 + 0x00u, a6);                        /* 0x063B70..0x063B74 lea $63b78(pc), a6 ; move.l a6, (a4) */

    r->a[0] = a0;
    r->a[6] = a6;
    r->a[7] += 4u;                                  /* 0x063B76 rts */
    return 0;
}
