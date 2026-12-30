/* ROM 0x00159A: advance LCG RNG via 0x000F1E and return swapped word in D0. */
#include "pb_auto.h"

/* ROM 0x000F1E: advance LCG RNG at A5-0x250A and return swapped word in D0. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;          /* 0x000F1E move.l -$250a(a5), d0 */
    uint32_t d0 = (uint32_t)((int32_t)rd32(m, addr) * 7) + 5u; /* 0x000F22..0x000F2A muls.l #$7, d0 ; addq.l #$5, d0 */

    wr32(m, addr, d0);                          /* 0x000F2C move.l d0, -$250a(a5) */
    r->d[0] = (d0 >> 16) | (d0 << 16);          /* 0x000F30 swap d0 */
    r->a[7] += 4u;                              /* 0x000F32 rts */
    return 0;
}

int Pb_00159A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0000159Eu);               /* 0x00159A jsr $f1e.w */
    sub_000F1E(m, r);
    r->a[7] += 4u;                              /* 0x00159E rts */
    return 0;
}
