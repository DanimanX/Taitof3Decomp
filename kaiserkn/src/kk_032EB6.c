/* ROM 0x032EB6: draw 32-bit RNG via 0x001FF4, index word table 0x032ED2 by (D0 & 7)*2, and call Kk_02A96A (yields at 0x000A86 via 0x02A8A2). */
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

int Kk_032EB6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x032ECAu: goto L_032ECA;
    default: goto L_032EB6;
    }

L_032EB6:
    push_long(m, r, 0x032EBAu);                                        /* 0x032EB6 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));             /* 0x032EBA andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x032EBE add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x032ED2u + (uint32_t)(int16_t)r->d[0])); /* 0x032EC0 move.w $32ed2(pc, d0.w), d0 */
    push_long(m, r, 0x032ECAu);                                        /* 0x032EC4 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_032ECA:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x032ECA clr.w $138(a2) */
    return leave(r, 0x030FBCu);                                        /* 0x032ECE bra.w $30fbc */
}
