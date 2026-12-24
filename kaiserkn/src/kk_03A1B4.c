/* ROM 0x03A1B4: a clr.w -(a0) that the bra at 0x03A1B2 jumps over. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03A1B4(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x03A1B6u) {
        r->pc = rd32(m, r->a[7]);                                       /* 0x03A1B6 rts */
        r->a[7] += 4u;
        return 0;
    }
    r->a[0] -= 2u;                                                      /* 0x03A1B4 clr.w -(a0) */
    wr16(m, r->a[0], 0u);
    return leave(r, 0x03A1B6u);
}
