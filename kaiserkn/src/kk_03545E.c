/* ROM 0x03545E: unused head of 0x03546A: move 0x30 when the opponent is at least 0x74 away, else 0x0354D4. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03545E(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    if ((uint16_t)r->d[2] < 0x74u) return leave(r, 0x0354D4u);          /* 0x03545E cmpi.w #$74, d2 ; 0x035462 bcs.w $354d4 */
    r->d[0] = set_word(r->d[0], 0x30u);                                 /* 0x035466 move.w #$30, d0 */
    return leave(r, 0x03546Au);
}
