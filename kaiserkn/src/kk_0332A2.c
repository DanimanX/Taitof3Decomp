/* ROM 0x0332A2: AI handlers 0x0332A2-0x0332BB (reached by call 0x0332A2), ending in 0x030FBC, 0x0332BC */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* ROM 0x001FF4: two PRNG steps: D0 = first word in the high half, second word in the low half. */
static int s_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                    /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* falls into 0x001FFA */
}

int Kk_0332A2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0332B8u: goto L_0332B8;
    default: goto L_0332A2;
    }

L_0332A2:
    push_long(m, r, 0x0332A8u);                                        /* 0x0332A2 jsr $1ff4.l */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFu));           /* 0x0332A8 andi.w #$f, d0 */
    if ((uint16_t)r->d[0] != 0u) return leave(r, 0x0332BCu);           /* 0x0332AC bne.b $332bc */
    r->d[0] = set_word(r->d[0], 0x43u);                                /* 0x0332AE move.w #$43, d0 */
    push_long(m, r, 0x0332B8u);                                        /* 0x0332B2 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0332B8:
    return leave(r, 0x030FBCu);                                        /* 0x0332B8 bra.w $30fbc */
}
