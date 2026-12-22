/* ROM 0x0361C2: AI handlers 0x0361C2-0x0361DD (beq 0361CE), ending in 0x0341F4 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0361C2(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x0361C2 move.b #$ff, $67(a2) */
    push_long(m, r, 0x0361CEu);                                        /* 0x0361C8 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] != 0u) {                                     /* 0x0361CE beq.b $361d6 */
        push_long(m, r, 0x0361D6u);                                    /* 0x0361D0 jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) return -1;
    }
    r->a[0] = 0x0361DEu;                                               /* 0x0361D6 lea.l $361de(pc), a0 */
    return leave(r, 0x0341F4u);                                        /* 0x0361DA bra.w $341f4 */
}
