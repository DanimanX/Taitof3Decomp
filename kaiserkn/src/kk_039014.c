/* ROM 0x039014: AI handlers 0x039014-0x03902F (targets of the weight table 0x038F18), ending in 0x038EBA */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_039014(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03902Cu: goto L_03902C;
    default: goto L_039014;
    }

L_039014:
    push_long(m, r, 0x039018u);                                        /* 0x039014 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x039018 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_039014;                        /* 0x03901C beq.b $39014 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 3));   /* 0x03901E lsl.w #$3, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x039020 swap d0 */
    r->d[0] = set_word(r->d[0], 0xE0u);                                /* 0x039022 move.w #$e0, d0 */
    push_long(m, r, 0x03902Cu);                                        /* 0x039026 jsr $2ac20.l */
    if ((r->pc = 0x02AC20u, Kk_02AC20(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03902C:
    return leave(r, 0x038EBAu);                                        /* 0x03902C bra.w $38eba */
}
