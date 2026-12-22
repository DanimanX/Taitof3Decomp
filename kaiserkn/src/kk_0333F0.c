/* ROM 0x0333F0: AI handlers 0x0333F0-0x03340B (reached by call 0x0333F0), ending in 0x030FBC */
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

int Kk_0333F0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x033408u: goto L_033408;
    default: goto L_0333F0;
    }

L_0333F0:
    push_long(m, r, 0x0333F4u);                                        /* 0x0333F0 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));             /* 0x0333F4 andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x0333F8 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x0333FA add.w d0, d0 */
    r->a[0] = rd32(m, 0x03340Cu + (uint32_t)(int16_t)r->d[0]);         /* 0x0333FC movea.l $3340c(pc, d0.w), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x033400 move.w (a0), d0 */
    push_long(m, r, 0x033408u);                                        /* 0x033402 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033408:
    return leave(r, 0x030FBCu);                                        /* 0x033408 bra.w $30fbc */
}
