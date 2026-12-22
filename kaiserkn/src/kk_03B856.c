/* ROM 0x03B856: AI handlers 0x03B856-0x03B939 (targets of the weight table 0x03B736), ending in 0x03B6E0 */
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

/* ROM 0x02ABB0: walk forward/backward until |dx| reaches D0.w; up to its first yield. */
static int s_02ABB0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0], d2w = (uint16_t)r->d[2];
    if (d2w == d0w) return Kk_02A516(m, r);                            /* 0x02ABB0 cmp.w d0, d2; 0x02ABB4 beq.w $2a516 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02ABB8 / 0x02ABEC swap d0 */
    push_long(m, r, r->d[0]);                                          /* 0x02ABBA / 0x02ABEE move.l d0, -(a7) */
    wr16(m, r->a[2] + 0x58u, d2w > d0w ? 1u : 2u);                     /* 0x02ABF0 move.w #$1, $58(a2) / 0x02ABBC move.w #$2, $58(a2) */
    push_long(m, r, d2w > d0w ? 0x02ABFAu : 0x02ABC6u);                /* 0x02ABF6 / 0x02ABC2 jsr $2a8a2(pc) */
    return yield_02A8A2(m, r);
}

/* ROM 0x02AC2E: done (D0 = -1) when |D2.w| <= D0.w, else walk; r->pc = 0x000A86 when it yields. */
static int s_02AC2E(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)r->d[2] < 0) r->d[2] = set_word(r->d[2], (uint16_t)-(uint16_t)r->d[2]); /* 0x02AC2E tst.w d2; 0x02AC32 neg.w d2 */
    if ((uint16_t)r->d[2] <= (uint16_t)r->d[0]) return Kk_02A516(m, r); /* 0x02AC34 cmp.w d0, d2; 0x02AC36 bls.w $2a516 */
    return s_02ABB0(m, r);                                             /* 0x02AC3A bra.w $2abb0 */
}

/* ROM 0x02AC20: done (D0 = -1) when |D2.w| >= D0.w, else walk; r->pc = 0x000A86 when it yields. */
static int s_02AC20(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)r->d[2] < 0) r->d[2] = set_word(r->d[2], (uint16_t)-(uint16_t)r->d[2]); /* 0x02AC20 tst.w d2; 0x02AC24 neg.w d2 */
    if ((uint16_t)r->d[2] >= (uint16_t)r->d[0]) return Kk_02A516(m, r); /* 0x02AC26 cmp.w d0, d2; 0x02AC28 bcc.w $2a516 */
    return s_02ABB0(m, r);                                             /* 0x02AC2C bra.b $2abb0 */
}

int Kk_03B856(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03B870u: goto L_03B870;   /* other entry of this span */
    case 0x03B89Eu: goto L_03B89E;   /* other entry of this span */
    case 0x03B8CCu: goto L_03B8CC;   /* other entry of this span */
    case 0x03B8FAu: goto L_03B8FA;   /* other entry of this span */
    case 0x03B86Cu: goto L_03B86C;
    case 0x03B88Cu: goto L_03B88C;
    case 0x03B89Au: goto L_03B89A;
    case 0x03B8BAu: goto L_03B8BA;
    case 0x03B8C8u: goto L_03B8C8;
    case 0x03B8E8u: goto L_03B8E8;
    case 0x03B8F6u: goto L_03B8F6;
    case 0x03B91Au: goto L_03B91A;
    case 0x03B936u: goto L_03B936;
    default: goto L_03B856;
    }

L_03B856:
    push_long(m, r, 0x03B85Au);                                        /* 0x03B856 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03B85A andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 3));   /* 0x03B85E lsl.w #$3, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03B860 swap d0 */
    r->d[0] = set_word(r->d[0], 0xE0u);                                /* 0x03B862 move.w #$e0, d0 */
    push_long(m, r, 0x03B86Cu);                                        /* 0x03B866 jsr $2ac20.l */
    if (s_02AC20(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03B86C:
    return leave(r, 0x03B6E0u);                                        /* 0x03B86C bra.w $3b6e0 */
L_03B870:
    if ((r->d[6] & 0x4000000u) != 0u) goto L_03B856;                   /* 0x03B870 btst.b #$1a, d6; 0x03B874 bne.b $3b856 */
    push_long(m, r, 0x03B87Au);                                        /* 0x03B876 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03B87A andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 2));   /* 0x03B87E lsl.w #$2, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03B880 swap d0 */
    r->d[0] = set_word(r->d[0], 0x88u);                                /* 0x03B882 move.w #$88, d0 */
    push_long(m, r, 0x03B88Cu);                                        /* 0x03B886 jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03B88C:
    if ((r->sr & 4u) != 0u) return leave(r, 0x03B6E0u);                /* 0x03B88C beq.w $3b6e0 */
    r->d[0] = set_word(r->d[0], 0x18u);                                /* 0x03B890 move.w #$18, d0 */
    push_long(m, r, 0x03B89Au);                                        /* 0x03B894 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03B89A:
    return leave(r, 0x03B6E0u);                                        /* 0x03B89A bra.w $3b6e0 */
L_03B89E:
    if ((r->d[6] & 0x4000000u) != 0u) goto L_03B856;                   /* 0x03B89E btst.b #$1a, d6; 0x03B8A2 bne.b $3b856 */
    push_long(m, r, 0x03B8A8u);                                        /* 0x03B8A4 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03B8A8 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 2));   /* 0x03B8AC lsl.w #$2, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03B8AE swap d0 */
    r->d[0] = set_word(r->d[0], 0x72u);                                /* 0x03B8B0 move.w #$72, d0 */
    push_long(m, r, 0x03B8BAu);                                        /* 0x03B8B4 jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03B8BA:
    if ((r->sr & 4u) != 0u) return leave(r, 0x03B6E0u);                /* 0x03B8BA beq.w $3b6e0 */
    r->d[0] = set_word(r->d[0], 0xEu);                                 /* 0x03B8BE move.w #$e, d0 */
    push_long(m, r, 0x03B8C8u);                                        /* 0x03B8C2 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03B8C8:
    return leave(r, 0x03B6E0u);                                        /* 0x03B8C8 bra.w $3b6e0 */
L_03B8CC:
    if ((r->d[6] & 0x4000000u) != 0u) goto L_03B856;                   /* 0x03B8CC btst.b #$1a, d6; 0x03B8D0 bne.b $3b856 */
    push_long(m, r, 0x03B8D6u);                                        /* 0x03B8D2 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03B8D6 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 2));   /* 0x03B8DA lsl.w #$2, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03B8DC swap d0 */
    r->d[0] = set_word(r->d[0], 0xB0u);                                /* 0x03B8DE move.w #$b0, d0 */
    push_long(m, r, 0x03B8E8u);                                        /* 0x03B8E2 jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03B8E8:
    if ((r->sr & 4u) != 0u) return leave(r, 0x03B6E0u);                /* 0x03B8E8 beq.w $3b6e0 */
    r->d[0] = set_word(r->d[0], 0x1Du);                                /* 0x03B8EC move.w #$1d, d0 */
    push_long(m, r, 0x03B8F6u);                                        /* 0x03B8F0 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03B8F6:
    return leave(r, 0x03B6E0u);                                        /* 0x03B8F6 bra.w $3b6e0 */
L_03B8FA:
    if ((r->d[6] & 0x4000000u) != 0u) goto L_03B856;                   /* 0x03B8FA btst.b #$1a, d6; 0x03B8FE bne.w $3b856 */
    push_long(m, r, 0x03B906u);                                        /* 0x03B902 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03B906 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_03B8CC;                        /* 0x03B90A beq.b $3b8cc */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 2));   /* 0x03B90C lsl.w #$2, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03B90E swap d0 */
    r->d[0] = set_word(r->d[0], 0x60u);                                /* 0x03B910 move.w #$60, d0 */
    push_long(m, r, 0x03B91Au);                                        /* 0x03B914 jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03B91A:
    if ((r->sr & 4u) != 0u) return leave(r, 0x03B6E0u);                /* 0x03B91A beq.w $3b6e0 */
    push_long(m, r, 0x03B922u);                                        /* 0x03B91E jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x03B6E0u);              /* 0x03B922 bmi.w $3b6e0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03B926 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x03B92A add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x03B93Au + (uint32_t)(int16_t)r->d[0])); /* 0x03B92C move.w $3b93a(pc, d0.w), d0 */
    push_long(m, r, 0x03B936u);                                        /* 0x03B930 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03B936:
    return leave(r, 0x03B6E0u);                                        /* 0x03B936 bra.w $3b6e0 */
}
