/* ROM 0x04F262: set up the stage object A2 (stage list 0x0833DE): 8 in -$4(a2), the size of its work area, then 0x04F268 */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_04F262(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] - 4u, 8u);                                          /* 0x04F262 move.w #$8, -$4(a2) */
    return leave(r, 0x04F268u);
}
