/* ROM 0x02A5CE: unused head of the text printer 0x02A5DA: save D6, attribute 0x8500, text RAM 0x61CDC8. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02A5CE(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 4u;                                                      /* 0x02A5CE move.l d6, -(a7) */
    wr32(m, r->a[7], r->d[6]);
    r->d[6] = set_word(r->d[6], 0x8500u);                               /* 0x02A5D0 move.w #$8500, d6 */
    r->a[0] = 0x0061CDC8u;                                              /* 0x02A5D4 lea.l $61cdc8.l, a0 */
    return leave(r, 0x02A5DAu);
}
