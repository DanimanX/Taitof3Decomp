/* ROM 0x0353B0: AI handlers 0x0353B0-0x0353DF (ptr targets of the jump table 0x03381A), ending in 0x0338FE, 0x03541E */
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

int Kk_0353B0(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x0353B0 clr.w $138(a2) */
    push_long(m, r, 0x0353BAu);                                        /* 0x0353B4 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0338FEu);           /* 0x0353BA beq.w $338fe */
    if ((uint16_t)r->d[2] > 0xA0u) return leave(r, 0x03541Eu);         /* 0x0353BE cmpi.w #$a0, d2; 0x0353C2 bhi.w $3541e */
    if ((uint16_t)r->d[2] < 0x40u) return leave(r, 0x03541Eu);         /* 0x0353C6 cmpi.w #$40, d2; 0x0353CA bcs.w $3541e */
    push_long(m, r, 0x0353D2u);                                        /* 0x0353CE jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));             /* 0x0353D2 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x0353D6 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x0353D8 add.w d0, d0 */
    r->a[0] = rd32(m, 0x0353E0u + (uint32_t)(int16_t)r->d[0]);         /* 0x0353DA movea.l $353e0(pc, d0.w), a0 */
    return leave(r, r->a[0]);                                          /* 0x0353DE jmp (a0) */
}
