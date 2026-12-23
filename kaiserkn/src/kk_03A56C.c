/* ROM 0x03A56C: third set of ranges for 0x03A57C (jump table 0x03A53A, read at 0x03A532) */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03A56C(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->d[0] = set_word(r->d[0], 4u);                                    /* 0x03A56C move.w #$4, d0 */
    r->d[1] = 0x00780020u;                                              /* 0x03A570 move.l #$780020, d1 */
    r->d[4] = 0x00600048u;                                              /* 0x03A576 move.l #$600048, d4 */
    return leave(r, 0x03A57Cu);
}
