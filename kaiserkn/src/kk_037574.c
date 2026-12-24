/* ROM 0x037574: AI handlers 0x037574-0x0376BD (targets of the jump table 0x036F1A), ending in 0x0367D6, 0x037B4A */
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

int Kk_037574(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x037610u: goto L_037610;
    case 0x0375E2u: goto L_0375E2;   /* other entry of this span */
    case 0x03762Cu: goto L_03762C;   /* other entry of this span */
    case 0x03768Eu: goto L_03768E;   /* other entry of this span */
    case 0x0375A0u: goto L_0375A0;
    case 0x0375B0u: goto L_0375B0;
    case 0x0375D0u: goto L_0375D0;
    case 0x0375DEu: goto L_0375DE;
    case 0x03760Eu: goto L_03760E;
    case 0x03762Au: goto L_03762A;
    case 0x037664u: goto L_037664;
    case 0x037672u: goto L_037672;
    case 0x03768Au: goto L_03768A;
    case 0x0376BCu: goto L_0376BC;
    default: goto L_037574;
    }

L_037574:
    push_long(m, r, 0x03757Au);                                        /* 0x037574 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x037B4Au);           /* 0x03757A beq.w $37b4a */
    push_long(m, r, 0x037584u);                                        /* 0x03757E jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
L_037584:
    if (rd16(m, r->a[3] + 0x5Cu) != 2u) return leave(r, 0x0367D6u);    /* 0x037584 cmpi.w #$2, $5c(a3); 0x03758A bne.w $367d6 */
    if ((uint16_t)r->d[2] <= 0x3Eu) goto L_0375A2;                     /* 0x03758E cmpi.w #$3e, d2; 0x037592 bls.b $375a2 */
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x037594 move.w #$1, $58(a2) */
    push_long(m, r, 0x0375A0u);                                        /* 0x03759A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0375A0:
    goto L_037584;                                                     /* 0x0375A0 bra.b $37584 */
L_0375A2:
    if ((int32_t)r->d[6] >= 0) goto L_0375B2;                          /* 0x0375A2 tst.l d6; 0x0375A4 bpl.b $375b2 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0375A6 clr.w $58(a2) */
    push_long(m, r, 0x0375B0u);                                        /* 0x0375AA jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0375B0:
    goto L_0375A2;                                                     /* 0x0375B0 bra.b $375a2 */
L_0375B2:
    r->d[0] = 0u;                                                      /* 0x0375B2 moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x0375B4 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x0375B8 btst.b #$0, $c(a2); 0x0375BE beq.b $375c4 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x0375C0 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x0375C4 swap d0 */
    r->d[0] = set_word(r->d[0], 0x17u);                                /* 0x0375C6 move.w #$17, d0 */
    push_long(m, r, 0x0375D0u);                                        /* 0x0375CA jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0375D0:
    if ((r->sr & 4u) != 0u) return leave(r, 0x0367D6u);                /* 0x0375D0 beq.w $367d6 */
    r->d[0] = set_word(r->d[0], 6u);                                   /* 0x0375D4 move.w #$6, d0 */
    push_long(m, r, 0x0375DEu);                                        /* 0x0375D8 jsr $2aa3c.l */
    return leave(r, 0x02AA3Cu);
L_0375DE:
    return leave(r, 0x0367D6u);                                        /* 0x0375DE bra.w $367d6 */
L_0375E2:
    push_long(m, r, 0x0375E8u);                                        /* 0x0375E2 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x037B4Au);           /* 0x0375E8 beq.w $37b4a */
    push_long(m, r, 0x0375F0u);                                        /* 0x0375EC jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x0375F0 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_037610;                        /* 0x0375F4 beq.b $37610 */
L_0375F6:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x0367D6u);     /* 0x0375F6 btst.b #$1d, d6; 0x0375FA beq.w $367d6 */
    push_long(m, r, 0x037604u);                                        /* 0x0375FE jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x037604 clr.w $58(a2) */
    push_long(m, r, 0x03760Eu);                                        /* 0x037608 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03760E:
    goto L_0375F6;                                                     /* 0x03760E bra.b $375f6 */
L_037610:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x0367D6u);     /* 0x037610 btst.b #$1d, d6; 0x037614 beq.w $367d6 */
    push_long(m, r, 0x03761Eu);                                        /* 0x037618 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0x1Bu);                                   /* 0x03761E move.w #$1b, $58(a2) */
    push_long(m, r, 0x03762Au);                                        /* 0x037624 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03762A:
    goto L_037610;                                                     /* 0x03762A bra.b $37610 */
L_03762C:
    push_long(m, r, 0x037632u);                                        /* 0x03762C jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x037B4Au);           /* 0x037632 beq.w $37b4a */
    if ((uint16_t)r->d[2] <= 0x70u) goto L_037676;                     /* 0x037636 cmpi.w #$70, d2; 0x03763A bls.b $37676 */
    if (rd16(m, r->a[3] + 0x58u) == 0x1Cu) goto L_037676;              /* 0x03763C cmpi.w #$1c, $58(a3); 0x037642 beq.b $37676 */
    if ((uint16_t)r->d[2] < 0x94u) goto L_037668;                      /* 0x037644 cmpi.w #$94, d2; 0x037648 bcs.b $37668 */
    push_long(m, r, 0x03764Eu);                                        /* 0x03764A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_037668;                           /* 0x03764E bmi.b $37668 */
L_037650:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_037668; /* 0x037650 tst.b ([$2c, a3], $1); 0x037658 bmi.b $37668 */
    r->d[0] = set_word(r->d[0], 0x39u);                                /* 0x03765A move.w #$39, d0 */
    push_long(m, r, 0x037664u);                                        /* 0x03765E jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037664:
    return leave(r, 0x0367D6u);                                        /* 0x037664 bra.w $367d6 */
L_037668:
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x037668 move.w #$33, d0 */
    push_long(m, r, 0x037672u);                                        /* 0x03766C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037672:
    return leave(r, 0x0367D6u);                                        /* 0x037672 bra.w $367d6 */
L_037676:
    push_long(m, r, 0x03767Au);                                        /* 0x037676 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03767A andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_037610;                        /* 0x03767E beq.b $37610 */
    r->d[0] = set_word(r->d[0], 0x34u);                                /* 0x037680 move.w #$34, d0 */
    push_long(m, r, 0x03768Au);                                        /* 0x037684 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03768A:
    return leave(r, 0x0367D6u);                                        /* 0x03768A bra.w $367d6 */
L_03768E:
    push_long(m, r, 0x037694u);                                        /* 0x03768E jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x037B4Au);           /* 0x037694 beq.w $37b4a */
    push_long(m, r, 0x03769Cu);                                        /* 0x037698 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03769C andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_037650;                        /* 0x0376A0 beq.b $37650 */
L_0376A2:
    if (rd16(m, r->a[3] + 0x5Cu) != 4u) return leave(r, 0x0367D6u);    /* 0x0376A2 cmpi.w #$4, $5c(a3); 0x0376A8 bne.w $367d6 */
    if ((uint16_t)r->d[2] <= 0x44u) goto L_037668;                     /* 0x0376AC cmpi.w #$44, d2; 0x0376B0 bls.b $37668 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0376B2 clr.w $58(a2) */
    push_long(m, r, 0x0376BCu);                                        /* 0x0376B6 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0376BC:
    goto L_0376A2;                                                     /* 0x0376BC bra.b $376a2 */
}
