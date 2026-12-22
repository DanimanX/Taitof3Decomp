/* ROM 0x02FF90: Update guard and retry until the random action index is nonzero, then use action 8, 16 or 24. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02FF90(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02FFA8u: goto L_02FFA8;
    default: goto L_02FF90;
    }

L_02FF90:
    push_long(m, r, 0x02FF96u);                                        /* 0x02FF90 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x02FF9Au);                                        /* 0x02FF96 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x02FF9A andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02FF90;                        /* 0x02FF9E beq.b $2ff90 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 3));   /* 0x02FFA0 lsl.w #$3, d0 */
    push_long(m, r, 0x02FFA8u);                                        /* 0x02FFA2 jsr $2ab1e.l */
    return leave(r, 0x02AB1Eu);
L_02FFA8:
    return leave(r, 0x02FDDEu);                                        /* 0x02FFA8 bra.w $2fdde */
}
