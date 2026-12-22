/* ROM 0x03B942: AI handlers 0x03B942-0x03B9EB (targets of the weight table 0x03B736), ending in 0x03B6E0, 0x03B856 */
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

/* ROM 0x02AA22 up to its first yield: action D0.w to A2+0x58, 8-frame counter in D1. */
static int s_02AA22(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);                       /* 0x02AA22 move.w d0, $58(a2) */
    r->d[1] = 7u;                                                      /* 0x02AA26 moveq #$8, d1; 0x02AA28 subq.w #$1, d1 */
    push_long(m, r, 0x02AA32u);                                        /* 0x02AA2E jsr $2a8a2(pc) */
    return yield_02A8A2(m, r);
}

/* ROM 0x02AAB8 up to its first yield: save D0.w/D1/D4 and start the action in D0's high word. */
static int s_02AAB8(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[0]);                                /* 0x02AAB8 move.w d0, -(a7) */
    push_long(m, r, r->d[1]);                                          /* 0x02AABA move.l d1, -(a7) */
    push_long(m, r, r->d[4]);                                          /* 0x02AABC move.l d4, -(a7) */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02AABE swap d0 */
    push_long(m, r, 0x02AAC4u);                                        /* 0x02AAC0 jsr $2aa22(pc) */
    return s_02AA22(m, r);
}

int Kk_03B942(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03B98Eu: goto L_03B98E;   /* other entry of this span */
    case 0x03B9D4u: goto L_03B9D4;   /* other entry of this span */
    case 0x03B960u: goto L_03B960;
    case 0x03B980u: goto L_03B980;
    case 0x03B98Au: goto L_03B98A;
    case 0x03B9BCu: goto L_03B9BC;
    case 0x03B9D0u: goto L_03B9D0;
    case 0x03B9E8u: goto L_03B9E8;
    default: goto L_03B942;
    }

L_03B942:
    if (rd16(m, r->a[3] + 0x1Au) != 0u) return leave(r, 0x03B856u);    /* 0x03B942 tst.w $1a(a3); 0x03B946 bne.w $3b856 */
    push_long(m, r, 0x03B94Eu);                                        /* 0x03B94A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03B94E andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 4));   /* 0x03B952 lsl.w #$4, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03B954 swap d0 */
    r->d[0] = set_word(r->d[0], 0x48u);                                /* 0x03B956 move.w #$48, d0 */
    push_long(m, r, 0x03B960u);                                        /* 0x03B95A jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03B960:
    if ((r->sr & 4u) != 0u) return leave(r, 0x03B6E0u);                /* 0x03B960 beq.w $3b6e0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x03B964 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x03B968 btst.b #$0, $c(a2); 0x03B96E beq.b $3b974 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x03B970 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03B974 swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x03B976 move.w #$9, d0 */
    push_long(m, r, 0x03B980u);                                        /* 0x03B97A jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03B980:
    r->d[0] = set_word(r->d[0], 6u);                                   /* 0x03B980 move.w #$6, d0 */
    push_long(m, r, 0x03B98Au);                                        /* 0x03B984 jsr $2aa3c.l */
    return leave(r, 0x02AA3Cu);
L_03B98A:
    return leave(r, 0x03B6E0u);                                        /* 0x03B98A bra.w $3b6e0 */
L_03B98E:
    if ((r->d[6] & 0x4000000u) != 0u) return leave(r, 0x03B856u);      /* 0x03B98E btst.b #$1a, d6; 0x03B992 bne.w $3b856 */
    if ((r->d[6] & 0x40000000u) != 0u) goto L_03B942;                  /* 0x03B996 btst.b #$1e, d6; 0x03B99A bne.b $3b942 */
    wr8(m, r->a[2] + 0x67u, 0xFBu);                                    /* 0x03B99C move.b #$fb, $67(a2) */
    r->d[0] = 0x22u;                                                   /* 0x03B9A2 moveq #$22, d0 */
    r->d[0] = r->d[0] | 0x50000u;                                      /* 0x03B9A4 ori.l #$50000, d0 */
    r->d[1] = 0x900030u;                                               /* 0x03B9AA move.l #$900030, d1 */
    r->d[4] = 0x740048u;                                               /* 0x03B9B0 move.l #$740048, d4 */
    push_long(m, r, 0x03B9BCu);                                        /* 0x03B9B6 jsr $2aab8.l */
    return s_02AAB8(m, r);
L_03B9BC:
    if ((r->sr & 4u) != 0u) return leave(r, 0x03B6E0u);                /* 0x03B9BC beq.w $3b6e0 */
    if ((int32_t)r->d[6] < 0) return leave(r, 0x03B6E0u);              /* 0x03B9C0 tst.l d6; 0x03B9C2 bmi.w $3b6e0 */
    r->d[0] = set_word(r->d[0], 0x18u);                                /* 0x03B9C6 move.w #$18, d0 */
    push_long(m, r, 0x03B9D0u);                                        /* 0x03B9CA jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03B9D0:
    return leave(r, 0x03B6E0u);                                        /* 0x03B9D0 bra.w $3b6e0 */
L_03B9D4:
    push_long(m, r, 0x03B9D8u);                                        /* 0x03B9D4 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03B9D8 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x03B9DC add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x03B9ECu + (uint32_t)(int16_t)r->d[0])); /* 0x03B9DE move.w $3b9ec(pc, d0.w), d0 */
    push_long(m, r, 0x03B9E8u);                                        /* 0x03B9E2 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03B9E8:
    return leave(r, 0x03B6E0u);                                        /* 0x03B9E8 bra.w $3b6e0 */
}
