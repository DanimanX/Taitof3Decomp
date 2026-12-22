/* ROM 0x02C22E: Update guard and retry until the random action index is nonzero, then use action 8, 16 or 24. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02C22E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02C246u: goto L_02C246;
    default: goto L_02C22E;
    }

L_02C22E:
    push_long(m, r, 0x02C234u);                                        /* 0x02C22E jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x02C238u);                                        /* 0x02C234 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x02C238 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02C22E;                        /* 0x02C23C beq.b $2c22e */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 3));   /* 0x02C23E lsl.w #$3, d0 */
    push_long(m, r, 0x02C246u);                                        /* 0x02C240 jsr $2ab1e.l */
    return leave(r, 0x02AB1Eu);
L_02C246:
    return leave(r, 0x02C068u);                                        /* 0x02C246 bra.w $2c068 */
}
