/* ROM 0x00282A: decrement the 16-bit counter at A5-0x2420. */
#include "pb_auto.h"

int Pb_00282A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x2420u;

    wr16(m, addr, (uint16_t)(rd16(m, addr) - 1u));  /* 0x00282A subq.w #$1, -$2420(a5) */
    r->a[7] += 4u;                                  /* 0x00282E rts */
    return 0;
}
