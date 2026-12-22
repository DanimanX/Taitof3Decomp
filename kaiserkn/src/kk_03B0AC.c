/* ROM 0x03B0AC: AI handlers 0x03B0AC-0x03B0C9 (reached by call 0x03B0AC), ending in 0x03A684, 0x03A694, 0x03B692 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03B0AC(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

    switch (r->pc) {
    case 0x03B0B2u: goto L_03B0B2;
    default: goto L_03B0AC;
    }

L_03B0AC:
    push_long(m, r, 0x03B0B2u);                                        /* 0x03B0AC jsr $39fda.l */
    return leave(r, 0x039FDAu);
L_03B0B2:
    if ((r->sr & 4u) != 0u) return leave(r, 0x03B692u);                /* 0x03B0B2 beq.w $3b692 */
    push_long(m, r, 0x03B0BAu);                                        /* 0x03B0B6 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    borrow = (uint16_t)r->d[0] < 0x8000u;                              /* 0x03B0BA subi.w #$8000, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x8000u));
    if (borrow) return leave(r, 0x03A694u);                            /* 0x03B0BE bcs.w $3a694 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x8000u));        /* 0x03B0C2 subi.w #$8000, d0 */
    return leave(r, 0x03A684u);                                        /* 0x03B0C6 bra.w $3a684 */
}
