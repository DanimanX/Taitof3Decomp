/* ROM 0x037F18: unused end: return 0 to the address kept in A4. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_037F18(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->d[0] = 0u;                                                       /* 0x037F18 moveq #$0, d0 */
    return leave(r, r->a[4]);                                           /* 0x037F1A jmp (a4) */
}
