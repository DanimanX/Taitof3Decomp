/* ROM 0x03B368: unused CPU step: move 0x17 by 0x02A96A. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03B368(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->d[0] = set_word(r->d[0], 0x17u);                                 /* 0x03B368 move.w #$17, d0 */
    return leave(r, 0x02A96Au);                                         /* 0x03B36C jmp $2a96a.l */
}
