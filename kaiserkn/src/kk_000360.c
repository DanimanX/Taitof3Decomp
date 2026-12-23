/* ROM 0x000360: unused twin of the head of the copy loop 0x000364: take the return address in A0 (the loop ends in jmp (a0)) and copy D0+1 longs from A2 to A1 with the values the caller has there. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_000360(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, r->a[7]);                                         /* 0x000360 movea.l (a7)+, a0 */
    r->a[7] += 4u;
    return leave(r, 0x00000378u);                                       /* 0x000362 bra.b $378 */
}
