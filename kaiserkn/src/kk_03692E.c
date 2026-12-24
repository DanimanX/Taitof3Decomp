/* ROM 0x03692E: roll non-zero 2-bit PRNG wait count, run approach check via Kk_02AC20, and exit to 0x0367D6 when Kk_02AE04 misses or D2.w > 0x70. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03692E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x036946u: goto L_036946;
    case 0x036962u: goto L_036962;
    default: goto L_03692E;
    }

L_03692E:
    push_long(m, r, 0x036932u);                                        /* 0x03692E jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x036932 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_03692E;                        /* 0x036936 beq.b $3692e */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 3));   /* 0x036938 lsl.w #$3, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03693A swap d0 */
    r->d[0] = set_word(r->d[0], 0xE0u);                                /* 0x03693C move.w #$e0, d0 */
    push_long(m, r, 0x036946u);                                        /* 0x036940 jsr $2ac20.l */
    if ((r->pc = 0x02AC20u, Kk_02AC20(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036946:
    push_long(m, r, 0x03694Cu);                                        /* 0x036946 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0367D6u);           /* 0x03694C beq.w $367d6 */
    if ((uint16_t)r->d[2] > 0x70u) return leave(r, 0x0367D6u);         /* 0x036950 cmpi.w #$70, d2; 0x036954 bhi.w $367d6 */
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x036958 move.w #$33, d0 */
    push_long(m, r, 0x036962u);                                        /* 0x03695C jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_036962:
    return leave(r, 0x0367D6u);                                        /* 0x036962 bra.w $367d6 */
}
