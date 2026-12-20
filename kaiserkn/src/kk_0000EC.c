/* ROM 0x0000EC: TRAP #10 handler; overwrite the stacked SR word at (A7) with 0x2700 (mask all interrupts) and stop at RTE (0x0000F0). */
#include "kk_auto.h"

int Kk_0000EC(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0000EC  move.w #$2700,(a7) */
    wr16(m, r->a[7], 0x2700u);
    /* 0x0000F0  rte (exit PC for capture) */
    r->pc = 0x000000F0u;
    return 0;
}
