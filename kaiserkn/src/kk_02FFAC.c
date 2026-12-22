/* ROM 0x02FFAC: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02FFAC(const f3mem_t *m, f3regs_t *r)
{
L_02FFAC:
    push_long(m, r, 0x0002FFB0u);                                        /* 0x02FFAC jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x02FFB0 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02FFAC;                        /* 0x02FFB4 beq.b $2ffac */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 2));   /* 0x02FFB6 lsl.w #$2, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02FFB8 swap d0 */
    r->d[0] = set_word(r->d[0], 0x78u);                                /* 0x02FFBA move.w #$78, d0 */
    return leave(r, 0x0002FFBEu);
}
