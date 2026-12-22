/* ROM 0x03A5B8: AI handlers 0x03A5B8-0x03A5C3 (reached by call 0x03A5B8), ending in 0x03A5CC */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03A5B8(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

    push_long(m, r, 0x03A5BEu);                                        /* 0x03A5B8 jsr $1ffa.l */
    if (Kk_001FFA(m, r) < 0) return -1;
    borrow = (uint16_t)r->d[0] < 0xFA0u;                               /* 0x03A5BE subi.w #$fa0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0xFA0u));
    if (borrow) return leave(r, 0x03A5CCu);                            /* 0x03A5C2 bcs.b $3a5cc */
    r->d[0] = 1u;                                                      /* 0x03A5C4 moveq #$1, d0 */
    return leave(r, 0x03A5DAu);                                        /* 0x03A5C6 bra.b $3a5da */
}
