/* ROM 0x032EE2: AI handlers 0x032EE2-0x032F0B (bmi 032EEC), ending in 0x030FBC */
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

int Kk_032EE2(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x032EE2 clr.w $138(a2) */
    push_long(m, r, 0x032EECu);                                        /* 0x032EE6 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((int16_t)r->d[0] >= 0) {                                       /* 0x032EEC bmi.w $32efa */
        wr16(m, r->a[2] + 0x13Bu, 0x60u);                              /* 0x032EF0 move.w #$60, $13b(a2) */
        return leave(r, 0x030FBCu);                                    /* 0x032EF6 bra.w $30fbc */
    }
    push_long(m, r, 0x032EFEu);                                        /* 0x032EFA jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x032EFE andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x032F02 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x032F04 add.w d0, d0 */
    r->a[0] = rd32(m, 0x032F0Cu + (uint32_t)(int16_t)r->d[0]);         /* 0x032F06 movea.l $32f0c(pc, d0.w), a0 */
    return leave(r, r->a[0]);                                          /* 0x032F0A jmp (a0) */
}
