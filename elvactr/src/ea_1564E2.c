/* ROM 0x1564E2: per-frame body of the hit-quad task: refresh the four hit
 * corner longs of the task at A4 through 0x15647A, then re-arm the task PC
 * with the address of its own tail 0x1564EC (which is `bra.b 0x1564E2`, so
 * the task repeats this every tick).
 *
 *   1564E2  bsr.b    0x15647A       ; rebuild A4+0x24/0x2C/0x34/0x3C
 *   1564E4  (A4).l = 0x001564EC     ; re-arm: next tick enters 0x1564EC
 *   1564EA  rts
 *
 * No stack frame of its own; the bsr pushes 0x1564E4 and the callee pops it,
 * so after the call A7 is back where it started and the rts pops the
 * caller's PC (A7 = entry + 4). A4 is unchanged by the callee. */
#include "ea_auto.h"

int Ea_1564E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x001564E4u);            /* 0x1564E2 bsr.b */
    Ea_15647A(m, r);                         /* callee pops 0x1564E4 itself */

    wr32(m, a4, 0x001564ECu);                /* 0x1564E4 move.l #$1564EC,(A4) */

    r->a[7] = r->a[7] + 4u;                  /* 0x1564EA rts */
    return 0;
}
