/* ROM 0x03697A: block, then action 8 * random 1..3; ends in 0x0367D6 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03697A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x036992u: goto L_036992;
    default: goto L_03697A;
    }

L_03697A:
    push_long(m, r, 0x036980u);                                        /* 0x03697A jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x036984u);                                        /* 0x036980 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x036984 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_03697A;                        /* 0x036988 beq.b $3697a */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 3));   /* 0x03698A lsl.w #$3, d0 */
    push_long(m, r, 0x036992u);                                        /* 0x03698C jsr $2ab1e.l */
    return leave(r, 0x02AB1Eu);
L_036992:
    return leave(r, 0x0367D6u);                                        /* 0x036992 bra.w $367d6 */
}
