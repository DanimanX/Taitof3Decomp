/* ROM 0x03B4BC: AI handlers 0x03B4BC-0x03B4E1 (reached by call 0x03B4C2), ending in 0x03A5CC, 0x03A65A, 0x03B4EA */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03B4BC(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

    if ((r->d[6] & 0x4000000u) != 0u) return leave(r, 0x03B52Au);      /* 0x03B4BC btst.b #$1a, d6; 0x03B4C0 bne.b $3b52a */
    push_long(m, r, 0x03B4C6u);                                        /* 0x03B4C2 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    borrow = (uint16_t)r->d[0] < 0x4000u;                              /* 0x03B4C6 subi.w #$4000, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x4000u));
    if (borrow) return leave(r, 0x03A65Au);                            /* 0x03B4CA bcs.w $3a65a */
    borrow = (uint16_t)r->d[0] < 0x4000u;                              /* 0x03B4CE subi.w #$4000, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x4000u));
    if (borrow) return leave(r, 0x03A5CCu);                            /* 0x03B4D2 bcs.w $3a5cc */
    borrow = (uint16_t)r->d[0] < 0x4000u;                              /* 0x03B4D6 subi.w #$4000, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x4000u));
    if (borrow) return leave(r, 0x03B500u);                            /* 0x03B4DA bcs.w $3b500 */
    return leave(r, 0x03B4EAu);                                        /* 0x03B4DE bra.w $3b4ea */
}
