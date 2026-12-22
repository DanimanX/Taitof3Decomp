/* ROM 0x034D46: AI handlers 0x034D46-0x034D75 (targets of the weight table 0x03493E), ending in 0x0337C8 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* 0x02A8A2 up to its jsr $A86.w: give the frame back to the scheduler */
static int yield_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x02A8AAu);                                    /* 0x02A8A6 jsr $a86.w */
    return leave(r, 0x000A86u);
}

/* ROM 0x001FF4: two PRNG steps: D0 = first word in the high half, second word in the low half. */
static int s_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                    /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* falls into 0x001FFA */
}

int Kk_034D46(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x034D4Au: goto L_034D4A;
    case 0x034D5Cu: goto L_034D5C;
    case 0x034D72u: goto L_034D72;
    default: goto L_034D46;
    }

L_034D46:
    push_long(m, r, 0x034D4Au);                                        /* 0x034D46 jsr $347fc(pc) */
    return leave(r, 0x0347FCu);
L_034D4A:
    if ((r->sr & 4u) != 0u) goto L_034D60;                             /* 0x034D4A beq.b $34d60 */
    push_long(m, r, 0x034D52u);                                        /* 0x034D4C jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x034D52 clr.w $58(a2) */
    push_long(m, r, 0x034D5Cu);                                        /* 0x034D56 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_034D5C:
    goto L_034D46;                                                     /* 0x034D5C bra.w $34d46 */
L_034D60:
    push_long(m, r, 0x034D64u);                                        /* 0x034D60 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x034D64 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x2Eu));          /* 0x034D68 addi.w #$2e, d0 */
    push_long(m, r, 0x034D72u);                                        /* 0x034D6C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_034D72:
    return leave(r, 0x0337C8u);                                        /* 0x034D72 bra.w $337c8 */
}
