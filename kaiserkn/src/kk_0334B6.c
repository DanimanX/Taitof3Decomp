/* ROM 0x0334B6: AI handlers 0x0334B6-0x0334D5 (targets of the weight table 0x0330FA), ending in 0x030FBC, 0x030FF6 */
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

int Kk_0334B6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0334CEu: goto L_0334CE;
    default: goto L_0334B6;
    }

L_0334B6:
    push_long(m, r, 0x0334BAu);                                        /* 0x0334B6 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x0334BA andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_0334B6;                        /* 0x0334BE beq.b $334b6 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 3));   /* 0x0334C0 lsl.w #$3, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x0334C2 swap d0 */
    r->d[0] = set_word(r->d[0], 0xE0u);                                /* 0x0334C4 move.w #$e0, d0 */
    push_long(m, r, 0x0334CEu);                                        /* 0x0334C8 jsr $2ac20.l */
    if ((r->pc = 0x02AC20u, Kk_02AC20(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0334CE:
    if ((r->sr & 4u) != 0u) return leave(r, 0x030FF6u);                /* 0x0334CE beq.w $30ff6 */
    return leave(r, 0x030FBCu);                                        /* 0x0334D2 bra.w $30fbc */
}
