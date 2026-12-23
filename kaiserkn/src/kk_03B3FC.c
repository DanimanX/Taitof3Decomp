/* ROM 0x03B3FC: a lone jump to 0x03A5CC. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03B3FC(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    return leave(r, 0x03A5CCu);                                         /* 0x03B3FC jmp $3a5cc(pc) */
}
