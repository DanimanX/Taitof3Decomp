/* ROM 0x0000EC: TRAP #10 handler; overwrite the stacked SR word at (A7) with 0x2700 (mask all interrupts) and stop at RTE (0x0000F0). */
#include "kk_auto.h"

int Kk_0000EC(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x0000F0u) {
        const uint16_t sr = rd16(m, r->a[7]);                      /* 0x0000F0 rte: SR, PC and the format word of the frame */

        if ((sr & 0x2000u) == 0u) return -1;                       /* back to user mode: the other stack pointer is not modelled */
        r->sr = sr;
        r->pc = rd32(m, r->a[7] + 2u);
        r->a[7] += 8u;
        return 0;
    }
    /* 0x0000EC  move.w #$2700,(a7) */
    wr16(m, r->a[7], 0x2700u);
    /* 0x0000F0  rte (exit PC for capture) */
    r->pc = 0x000000F0u;
    return 0;
}
