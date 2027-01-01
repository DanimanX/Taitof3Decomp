/* ROM 0x04FC0A: mid-instruction entry into 0x04FC08; copy (A2).l to SP+D6*2-0x30, store 0x001315A8 to A5+0x2F72, and return. */
#include "pb_auto.h"

int Pb_04FC0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t dst = r->a[7] + (r->d[6] << 1) - 0x30u;

    wr32(m, dst, rd32(m, r->a[2]));                 /* 0x04FC0A move.l (a2), -$30(a7, d6.l*2) */
    wr32(m, r->a[5] + 0x2F72u, 0x001315A8u);        /* 0x04FC0E move.l #$1315a8, $2f72(a5) */
    r->a[7] += 4u;                                  /* 0x04FC16 rts */
    return 0;
}
