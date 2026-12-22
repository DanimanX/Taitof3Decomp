/* ROM 0x03640A: AI handlers 0x03640A-0x036493 (targets of the weight table 0x0361DE), ending in 0x0337C8, 0x036676, 0x036708 */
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

/* ROM 0x001FF4: two PRNG steps: D0 = first word in the high half, second word in the low half. */
static int s_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                    /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* falls into 0x001FFA */
}

int Kk_03640A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x036446u: goto L_036446;   /* other entry of this span */
    case 0x03642Cu: goto L_03642C;
    case 0x036442u: goto L_036442;
    case 0x036474u: goto L_036474;
    default: goto L_03640A;
    }

L_03640A:
    wr32(m, r->a[2] + 0x134u, 0x3640Au);                               /* 0x03640A move.l #$3640a, $134(a2) */
    push_long(m, r, 0x036416u);                                        /* 0x036412 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x036416 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_03640A;                        /* 0x03641A beq.w $3640a */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 2));   /* 0x03641E lsl.w #$2, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x036420 swap d0 */
    r->d[0] = set_word(r->d[0], 0x68u);                                /* 0x036422 move.w #$68, d0 */
    push_long(m, r, 0x03642Cu);                                        /* 0x036426 jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03642C:
    if ((r->sr & 4u) != 0u) return leave(r, 0x036708u);                /* 0x03642C beq.w $36708 */
    if ((uint16_t)r->d[2] > 0x68u) return leave(r, 0x0337C8u);         /* 0x036430 cmpi.w #$68, d2; 0x036434 bhi.w $337c8 */
    r->d[0] = set_word(r->d[0], 7u);                                   /* 0x036438 move.w #$7, d0 */
    push_long(m, r, 0x036442u);                                        /* 0x03643C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036442:
    return leave(r, 0x0337C8u);                                        /* 0x036442 bra.w $337c8 */
L_036446:
    if (rd8(m, r->a[5] + 0x1398u) == 1u) goto L_036478;                /* 0x036446 cmpi.b #$1, $1398(a5); 0x03644C beq.b $36478 */
    if (rd16(m, r->a[5] + 0x13A6u) == 1u) goto L_036478;               /* 0x03644E cmpi.w #$1, $13a6(a5); 0x036454 beq.b $36478 */
    if ((int16_t)(rd16(m, r->a[2] + 0x60u) - 0x22u) >= 0) goto L_036478; /* 0x036456 cmpi.w #$22, $60(a2); 0x03645C bpl.b $36478 */
    push_long(m, r, 0x036464u);                                        /* 0x03645E jsr $1ff4.l */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFu));           /* 0x036464 andi.w #$f, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_036478;                        /* 0x036468 bne.b $36478 */
    r->d[0] = set_word(r->d[0], 0x42u);                                /* 0x03646A move.w #$42, d0 */
    push_long(m, r, 0x036474u);                                        /* 0x03646E jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036474:
    return leave(r, 0x0337C8u);                                        /* 0x036474 bra.w $337c8 */
L_036478:
    push_long(m, r, 0x03647Eu);                                        /* 0x036478 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x036482u);                                        /* 0x03647E jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));             /* 0x036482 andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x036486 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x036488 add.w d0, d0 */
    r->a[0] = rd32(m, 0x036494u + (uint32_t)(int16_t)r->d[0]);         /* 0x03648A movem.l $36492(pc, d0.w), a0 */
    return leave(r, 0x036676u);                                        /* 0x036490 bra.w $36676 */
}
