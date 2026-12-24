/* ROM 0x037CF0: draw nonzero RNG step (1..3) via Kk_001FFA, pack (step<<3)<<16 | 0xE0 into D0, call 0x02AC20 (yields at 0x000A86 via 0x02ABB0/0x02A8A2 when |D2.w| < 0xE0), else exit to 0x037B98. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_037CF0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x037D08u: goto L_037D08;
    default: goto L_037CF0;
    }

L_037CF0:
    push_long(m, r, 0x037CF4u);                                        /* 0x037CF0 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x037CF4 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_037CF0;                        /* 0x037CF8 beq.b $37cf0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 3));   /* 0x037CFA lsl.w #$3, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x037CFC swap d0 */
    r->d[0] = set_word(r->d[0], 0xE0u);                                /* 0x037CFE move.w #$e0, d0 */
    push_long(m, r, 0x037D08u);                                        /* 0x037D02 jsr $2ac20.l */
    if ((r->pc = 0x02AC20u, Kk_02AC20(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037D08:
    return leave(r, 0x037B98u);                                        /* 0x037D08 bra.w $37b98 */
}
