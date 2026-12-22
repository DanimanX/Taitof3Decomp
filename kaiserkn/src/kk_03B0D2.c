/* ROM 0x03B0D2: AI handlers 0x03B0D2-0x03B0EF (reached by call 0x03B0D2), ending in 0x03A684, 0x03A694, 0x03B692 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03B0D2(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

    push_long(m, r, 0x03B0D8u);                                        /* 0x03B0D2 jsr $39fc8.l */
    if (Kk_039FC8(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x03B692u);           /* 0x03B0D8 beq.w $3b692 */
    push_long(m, r, 0x03B0E0u);                                        /* 0x03B0DC jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    borrow = (uint16_t)r->d[0] < 0x8000u;                              /* 0x03B0E0 subi.w #$8000, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x8000u));
    if (borrow) return leave(r, 0x03A694u);                            /* 0x03B0E4 bcs.w $3a694 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x8000u));        /* 0x03B0E8 subi.w #$8000, d0 */
    return leave(r, 0x03A684u);                                        /* 0x03B0EC bra.w $3a684 */
}
