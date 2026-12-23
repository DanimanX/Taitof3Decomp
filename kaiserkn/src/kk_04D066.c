/* ROM 0x04D066: a nop that fills the space between the jmp at 0x04D060 and its table at 0x04D068. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_04D066(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    return leave(r, 0x04D068u);                                         /* 0x04D066 nop */
}
