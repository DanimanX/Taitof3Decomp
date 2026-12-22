/* ROM 0x03A57C: AI handlers 0x03A57C-0x03A58D (reached by bra 0x03A558), ending in 0x02AAB8 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03A57C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03A57C swap d0 */
    r->d[0] = set_word(r->d[0], 0x15u);                                /* 0x03A57E move.w #$15, d0 */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x03A582 move.b #$ff, $67(a2) */
    return leave(r, 0x02AAB8u);                                        /* 0x03A588 jmp $2aab8.l */
}
