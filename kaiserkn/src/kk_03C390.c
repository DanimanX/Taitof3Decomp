/* ROM 0x03C390: AI handlers 0x03C390-0x03C483 (targets of the jump table 0x03BCAE), ending in 0x03B6E0 */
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

int Kk_03C390(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03C45Eu: goto L_03C45E;   /* other entry of this span */
    case 0x03C3F6u: goto L_03C3F6;
    case 0x03C408u: goto L_03C408;
    case 0x03C420u: goto L_03C420;
    case 0x03C42Eu: goto L_03C42E;
    case 0x03C446u: goto L_03C446;
    case 0x03C45Au: goto L_03C45A;
    case 0x03C472u: goto L_03C472;
    case 0x03C480u: goto L_03C480;
    default: goto L_03C390;
    }

L_03C390:
    push_long(m, r, 0x03C396u);                                        /* 0x03C390 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x03C52Eu);           /* 0x03C396 beq.w $3c52e */
    if ((uint16_t)r->d[2] <= 0x40u) goto L_03C424;                     /* 0x03C39A cmpi.w #$40, d2; 0x03C39E bls.w $3c424 */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_03C40C; /* 0x03C3A2 tst.b ([$2c, a3], $1); 0x03C3AA bmi.w $3c40c */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) < 0) goto L_03C40C; /* 0x03C3AE tst.b ([$30, a3], $1); 0x03C3B6 bmi.w $3c40c */
    if ((uint16_t)r->d[2] > 0xB0u) goto L_03C432;                      /* 0x03C3BA cmpi.w #$b0, d2; 0x03C3BE bhi.w $3c432 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 6) goto L_03C40C;          /* 0x03C3C2 cmpi.w #$6, $62(a3); 0x03C3C8 bgt.b $3c40c */
    wr8(m, r->a[2] + 0x67u, 0xFDu);                                    /* 0x03C3CA move.b #$fd, $67(a2) */
    push_long(m, r, 0x03C3D4u);                                        /* 0x03C3D0 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = r->d[0] & 1u;                                            /* 0x03C3D4 andi.l #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x22u));          /* 0x03C3DA addi.w #$22, d0 */
    r->d[0] = r->d[0] | 0x50000u;                                      /* 0x03C3DE ori.l #$50000, d0 */
    r->d[1] = 0x900030u;                                               /* 0x03C3E4 move.l #$900030, d1 */
    r->d[4] = 0x900050u;                                               /* 0x03C3EA move.l #$900050, d4 */
    push_long(m, r, 0x03C3F6u);                                        /* 0x03C3F0 jsr $2aab8.l */
    return s_02AAB8(m, r);
L_03C3F6:
    if ((uint16_t)r->d[2] > 0x68u) return leave(r, 0x03B6E0u);         /* 0x03C3F6 cmpi.w #$68, d2; 0x03C3FA bhi.w $3b6e0 */
    r->d[0] = set_word(r->d[0], 0x1Du);                                /* 0x03C3FE move.w #$1d, d0 */
    push_long(m, r, 0x03C408u);                                        /* 0x03C402 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03C408:
    return leave(r, 0x03B6E0u);                                        /* 0x03C408 bra.w $3b6e0 */
L_03C40C:
    if ((int8_t)rd8(m, rd32(m, r->a[2] + 0x2Cu) + 1u) < 0) goto L_03C44A; /* 0x03C40C tst.b ([$2c, a2], $1); 0x03C414 bmi.b $3c44a */
    r->d[0] = set_word(r->d[0], 0xAu);                                 /* 0x03C416 move.w #$a, d0 */
    push_long(m, r, 0x03C420u);                                        /* 0x03C41A jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03C420:
    return leave(r, 0x03B6E0u);                                        /* 0x03C420 bra.w $3b6e0 */
L_03C424:
    r->d[0] = set_word(r->d[0], 0x1Du);                                /* 0x03C424 move.w #$1d, d0 */
    push_long(m, r, 0x03C42Eu);                                        /* 0x03C428 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03C42E:
    return leave(r, 0x03B6E0u);                                        /* 0x03C42E bra.w $3b6e0 */
L_03C432:
    if ((int8_t)rd8(m, rd32(m, r->a[2] + 0x2Cu) + 1u) < 0) goto L_03C44A; /* 0x03C432 tst.b ([$2c, a2], $1); 0x03C43A bmi.b $3c44a */
    r->d[0] = set_word(r->d[0], 0xAu);                                 /* 0x03C43C move.w #$a, d0 */
    push_long(m, r, 0x03C446u);                                        /* 0x03C440 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03C446:
    return leave(r, 0x03B6E0u);                                        /* 0x03C446 bra.w $3b6e0 */
L_03C44A:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03C44A clr.w $58(a2) */
    push_long(m, r, 0x03C454u);                                        /* 0x03C44E jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x03C45Au);                                        /* 0x03C454 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03C45A:
    return leave(r, 0x03B6E0u);                                        /* 0x03C45A bra.w $3b6e0 */
L_03C45E:
    push_long(m, r, 0x03C462u);                                        /* 0x03C45E jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03C462 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_03C476;                        /* 0x03C466 beq.b $3c476 */
    r->d[0] = set_word(r->d[0], 0x1Du);                                /* 0x03C468 move.w #$1d, d0 */
    push_long(m, r, 0x03C472u);                                        /* 0x03C46C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03C472:
    return leave(r, 0x03B6E0u);                                        /* 0x03C472 bra.w $3b6e0 */
L_03C476:
    r->d[0] = set_word(r->d[0], 0x1Au);                                /* 0x03C476 move.w #$1a, d0 */
    push_long(m, r, 0x03C480u);                                        /* 0x03C47A jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03C480:
    return leave(r, 0x03B6E0u);                                        /* 0x03C480 bra.w $3b6e0 */
}
