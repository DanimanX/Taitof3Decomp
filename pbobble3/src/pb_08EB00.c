/* ROM 0x08EB00: initialize object slot at A4 (clear +0x08, set callback 0x08EB1C at +0x1C) and set task PC (A6) to 0x08EB14. */
#include "pb_auto.h"

int Pb_08EB00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];

    wr32(m, a4 + 8u, 0u);                           /* 0x08EB00 clr.l $8(a4) */
    wr32(m, a4 + 0x1Cu, 0x0008EB1Cu);               /* 0x08EB04 move.l #$8eb1c, $1c(a4) */
    wr32(m, a6, 0x0008EB14u);                       /* 0x08EB0C move.l #$8eb14, (a6) */
    r->a[7] += 4u;                                  /* 0x08EB12 rts */
    return 0;
}
