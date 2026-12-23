/* ROM 0x035858: block while bit 29 of D6 lasts, then maybe the counter move 0x10; 0x0357D2 is the no-block start */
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

int Kk_035858(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0357C4u: goto L_0357C4;   /* entry: handler in the weight table 0x035624 */
    case 0x0357D2u: goto L_0357D2;   /* other entry of this span */
    case 0x0357CEu: goto L_0357CE;
    case 0x0357ECu: goto L_0357EC;
    case 0x035878u: goto L_035878;
    default: goto L_035858;
    }

L_0357C4:
    r->d[0] = set_word(r->d[0], 0x10u);                                /* 0x0357C4 move.w #$10, d0 */
    push_long(m, r, 0x0357CEu);                                        /* 0x0357C8 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0357CE:
    return leave(r, 0x0337C8u);                                        /* 0x0357CE bra.w $337c8 */
L_0357D2:
    if ((r->d[7] & 0x10000u) != 0u) goto L_035858;                     /* 0x0357D2 btst.b #$10, d7; 0x0357D6 bne.w $35858 */
    if ((r->d[7] & 0x20000u) != 0u) goto L_035858;                     /* 0x0357DA btst.b #$11, d7; 0x0357DE bne.w $35858 */
    r->d[0] = set_word(r->d[0], 6u);                                   /* 0x0357E2 move.w #$6, d0 */
    push_long(m, r, 0x0357ECu);                                        /* 0x0357E6 jsr $2aa3c.l */
    return leave(r, 0x02AA3Cu);
L_0357EC:
    return leave(r, 0x0337C8u);                                        /* 0x0357EC bra.w $337c8 */
L_035858:
    if (rd16(m, r->a[2] + 0x138u) == 0u) return leave(r, 0x0337C8u);   /* 0x035858 tst.w $138(a2); 0x03585C beq.w $337c8 */
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x0337C8u);     /* 0x035860 btst.b #$1d, d6; 0x035864 beq.w $337c8 */
L_035868:
    push_long(m, r, 0x03586Eu);                                        /* 0x035868 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03586E clr.w $58(a2) */
    push_long(m, r, 0x035878u);                                        /* 0x035872 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_035878:
    if ((r->d[6] & 0x20000000u) != 0u) goto L_035868;                  /* 0x035878 btst.b #$1d, d6; 0x03587C bne.w $35868 */
    if ((uint16_t)r->d[2] > 0xA0u) return leave(r, 0x0337C8u);         /* 0x035880 cmpi.w #$a0, d2; 0x035884 bhi.w $337c8 */
    push_long(m, r, 0x03588Cu);                                        /* 0x035888 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((r->d[0] & 0x1u) == 0u) goto L_0357C4;                         /* 0x03588C btst.b #$0, d0; 0x035890 beq.w $357c4 */
    return leave(r, 0x0337C8u);                                        /* 0x035894 bra.w $337c8 */
}
