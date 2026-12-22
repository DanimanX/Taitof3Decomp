/* ROM 0x03B16A: AI handlers 0x03B16A-0x03B2E9 (reached by call 0x03B16A), ending in 0x02A96A, 0x03A03E, 0x03A548 */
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

/* ROM 0x02ABAA: walk until |D2.w| == D0.w; r->pc = 0x000A86 when it yields. */
static int s_02ABAA(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)r->d[2] < 0) r->d[2] = set_word(r->d[2], (uint16_t)-(uint16_t)r->d[2]); /* 0x02ABAA tst.w d2; 0x02ABAE neg.w d2 */
    return s_02ABB0(m, r);
}

int Kk_03B16A(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

    switch (r->pc) {
    case 0x03B200u: goto L_03B200;   /* other entry of this span */
    case 0x03B170u: goto L_03B170;
    case 0x03B19Eu: goto L_03B19E;
    case 0x03B1FEu: goto L_03B1FE;
    case 0x03B260u: goto L_03B260;
    case 0x03B2A8u: goto L_03B2A8;
    case 0x03B2D4u: goto L_03B2D4;
    default: goto L_03B16A;
    }

L_03B16A:
    push_long(m, r, 0x03B170u);                                        /* 0x03B16A jsr $39fda.l */
    return leave(r, 0x039FDAu);
L_03B170:
    if ((r->sr & 4u) != 0u) return leave(r, 0x03B692u);                /* 0x03B170 beq.w $3b692 */
    push_long(m, r, 0x03B17Au);                                        /* 0x03B174 jsr $39fe6.l */
    if (Kk_039FE6(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x03A694u);           /* 0x03B17A beq.w $3a694 */
    if ((uint16_t)r->d[2] <= 0x4Cu) return leave(r, 0x03A668u);        /* 0x03B17E cmpi.w #$4c, d2; 0x03B182 bls.w $3a668 */
    if ((uint16_t)r->d[2] <= 0x8Cu) goto L_03B1C6;                     /* 0x03B186 cmpi.w #$8c, d2; 0x03B18A bls.w $3b1c6 */
    r->d[0] = set_word(r->d[0], 0x8Cu);                                /* 0x03B18E move.w #$8c, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03B192 swap d0 */
    r->d[0] = set_word(r->d[0], 0x8Cu);                                /* 0x03B194 move.w #$8c, d0 */
    push_long(m, r, 0x03B19Eu);                                        /* 0x03B198 jsr $2abaa.l */
    if (s_02ABAA(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03B19E:
    if (rd16(m, r->a[3] + 0x5Cu) != 5u) return leave(r, 0x03A03Eu);    /* 0x03B19E cmpi.w #$5, $5c(a3); 0x03B1A4 bne.w $3a03e */
    if (rd16(m, r->a[3] + 0x56u) == 4u) return leave(r, 0x03A65Au);    /* 0x03B1A8 cmpi.w #$4, $56(a3); 0x03B1AE beq.w $3a65a */
    push_long(m, r, 0x03B1B6u);                                        /* 0x03B1B2 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] < 0x8000u) return leave(r, 0x03A65Au);       /* 0x03B1B6 cmpi.w #$8000, d0; 0x03B1BA bcs.w $3a65a */
    r->d[0] = 0x1Au;                                                   /* 0x03B1BE moveq #$1a, d0 */
    return leave(r, 0x02A96Au);                                        /* 0x03B1C0 jmp $2a96a.l */
L_03B1C6:
    push_long(m, r, 0x03B1CAu);                                        /* 0x03B1C6 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] < 0x6666u) return leave(r, 0x03A55Au);       /* 0x03B1CA cmpi.w #$6666, d0; 0x03B1CE bcs.w $3a55a */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x18u));          /* 0x03B1D2 andi.w #$18, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 8u));             /* 0x03B1D6 addq.w #$8, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                    /* 0x03B1D8 move.w d0, d1 */
L_03B1DA:
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));             /* 0x03B1DA subq.w #$1, d1 */
    if ((int16_t)r->d[1] < 0) return leave(r, 0x03A03Eu);              /* 0x03B1DC bmi.w $3a03e */
    if (rd16(m, r->a[3] + 0x5Cu) != 5u) return leave(r, 0x03A03Eu);    /* 0x03B1E0 cmpi.w #$5, $5c(a3); 0x03B1E6 bne.w $3a03e */
    if ((uint16_t)r->d[2] > 0x8Cu) return leave(r, 0x03A03Eu);         /* 0x03B1EA cmpi.w #$8c, d2; 0x03B1EE bhi.w $3a03e */
    wr16(m, r->a[2] + 0x58u, 2u);                                      /* 0x03B1F2 move.w #$2, $58(a2) */
    push_long(m, r, 0x03B1FEu);                                        /* 0x03B1F8 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03B1FE:
    goto L_03B1DA;                                                     /* 0x03B1FE bra.b $3b1da */
L_03B200:
    push_long(m, r, 0x03B206u);                                        /* 0x03B200 jsr $39fc8.l */
    if (Kk_039FC8(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x03B692u);           /* 0x03B206 beq.w $3b692 */
    if ((uint16_t)r->d[2] <= 0x4Cu) return leave(r, 0x03A668u);        /* 0x03B20A cmpi.w #$4c, d2; 0x03B20E bls.w $3a668 */
    if (rd16(m, r->a[3] + 0x56u) != 3u) {                              /* 0x03B212 cmpi.w #$3, $56(a3); 0x03B218 beq.b $3b228 */
        push_long(m, r, 0x03B220u);                                    /* 0x03B21A jsr $2acb4.l */
        if (Kk_02ACB4(m, r) < 0) return -1;
        if ((uint16_t)r->d[0] <= 0x70u) goto L_03B2D6;                 /* 0x03B220 cmpi.w #$70, d0; 0x03B224 bls.w $3b2d6 */
    }
    if (rd16(m, r->a[3] + 0x62u) > 0xDu) goto L_03B2AC;                /* 0x03B228 cmpi.w #$d, $62(a3); 0x03B22E bhi.w $3b2ac */
    if ((uint16_t)r->d[2] <= 0x60u) goto L_03B268;                     /* 0x03B232 cmpi.w #$60, d2; 0x03B236 bls.w $3b268 */
    if ((int16_t)r->d[2] >= 0xA8) goto L_03B292;                       /* 0x03B23A cmpi.w #$a8, d2; 0x03B23E bge.w $3b292 */
    push_long(m, r, 0x03B246u);                                        /* 0x03B242 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    borrow = (uint16_t)r->d[0] < 0x6DB6u;                              /* 0x03B246 subi.w #$6db6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x6DB6u));
    if (borrow) return leave(r, 0x03A694u);                            /* 0x03B24A bcs.w $3a694 */
    borrow = (uint16_t)r->d[0] < 0x4924u;                              /* 0x03B24E subi.w #$4924, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x4924u));
    if (borrow) goto L_03B264;                                         /* 0x03B252 bcs.b $3b264 */
    borrow = (uint16_t)r->d[0] < 0x3333u;                              /* 0x03B254 subi.w #$3333, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x3333u));
    if (borrow) return leave(r, 0x03A65Au);                            /* 0x03B258 bcs.w $3a65a */
L_03B25C:
    push_long(m, r, 0x03B260u);                                        /* 0x03B25C jsr $3a5ea(pc) */
    return leave(r, 0x03A5EAu);
L_03B260:
    if ((r->sr & 4u) == 0u) return leave(r, 0x03A640u);                /* 0x03B260 bne.w $3a640 */
L_03B264:
    return leave(r, 0x03A548u);                                        /* 0x03B264 bra.w $3a548 */
L_03B268:
    push_long(m, r, 0x03B26Cu);                                        /* 0x03B268 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    borrow = (uint16_t)r->d[0] < 0xB6DBu;                              /* 0x03B26C subi.w #$b6db, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0xB6DBu));
    if (borrow) return leave(r, 0x03A694u);                            /* 0x03B270 bcs.w $3a694 */
    borrow = (uint16_t)r->d[0] < 0x2492u;                              /* 0x03B274 subi.w #$2492, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x2492u));
    if (borrow) goto L_03B25C;                                         /* 0x03B278 bcs.b $3b25c */
    if (rd16(m, r->a[3] + 0x62u) >= 5u) return leave(r, 0x03A5CCu);    /* 0x03B27A cmpi.w #$5, $62(a3); 0x03B280 bcc.w $3a5cc */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));             /* 0x03B284 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x17u));          /* 0x03B288 addi.w #$17, d0 */
    return leave(r, 0x02A96Au);                                        /* 0x03B28C jmp $2a96a.l */
L_03B292:
    push_long(m, r, 0x03B296u);                                        /* 0x03B292 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    borrow = (uint16_t)r->d[0] < 0x6DB6u;                              /* 0x03B296 subi.w #$6db6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x6DB6u));
    if (borrow) return leave(r, 0x03A694u);                            /* 0x03B29A bcs.w $3a694 */
    borrow = (uint16_t)r->d[0] < 0x4000u;                              /* 0x03B29E subi.w #$4000, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x4000u));
    if (borrow) goto L_03B2AC;                                         /* 0x03B2A2 bcs.b $3b2ac */
    push_long(m, r, 0x03B2A8u);                                        /* 0x03B2A4 jsr $3a5ea(pc) */
    return leave(r, 0x03A5EAu);
L_03B2A8:
    if ((r->sr & 4u) == 0u) return leave(r, 0x03A640u);                /* 0x03B2A8 bne.w $3a640 */
L_03B2AC:
    if (rd16(m, r->a[3] + 0x5Cu) != 1u) return leave(r, 0x03A03Eu);    /* 0x03B2AC cmpi.w #$1, $5c(a3); 0x03B2B2 bne.w $3a03e */
    push_long(m, r, 0x03B2BCu);                                        /* 0x03B2B6 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] <= 0xA0u) return leave(r, 0x03AA94u);        /* 0x03B2BC cmpi.w #$a0, d0; 0x03B2C0 bls.w $3aa94 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03B2C4 clr.w $58(a2) */
    push_long(m, r, 0x03B2CEu);                                        /* 0x03B2C8 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x03B2D4u);                                        /* 0x03B2CE jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03B2D4:
    goto L_03B2AC;                                                     /* 0x03B2D4 bra.b $3b2ac */
L_03B2D6:
    push_long(m, r, 0x03B2DAu);                                        /* 0x03B2D6 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    borrow = (uint16_t)r->d[0] < 0x8000u;                              /* 0x03B2DA subi.w #$8000, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x8000u));
    if (borrow) return leave(r, 0x03A636u);                            /* 0x03B2DE bcs.w $3a636 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x4000u));        /* 0x03B2E2 subi.w #$4000, d0 */
    return leave(r, 0x03A632u);                                        /* 0x03B2E6 bra.w $3a632 */
}
