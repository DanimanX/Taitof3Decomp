/* ROM 0x033376: AI handlers 0x033376-0x0333EF (targets of the weight table 0x0330FA), ending in 0x030FBC, 0x030FF6, 0x032C46 */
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

int Kk_033376(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x033384u: goto L_033384;
    case 0x033392u: goto L_033392;
    case 0x0333A2u: goto L_0333A2;
    case 0x0333C0u: goto L_0333C0;
    case 0x0333ECu: goto L_0333EC;
    default: goto L_033376;
    }

L_033376:
    push_long(m, r, 0x03337Cu);                                        /* 0x033376 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_0333A8;                        /* 0x03337C beq.b $333a8 */
    push_long(m, r, 0x033384u);                                        /* 0x03337E jsr $334d6.l */
    return leave(r, 0x0334D6u);
L_033384:
    if ((r->sr & 4u) != 0u) return leave(r, 0x030FF6u);                /* 0x033384 beq.w $30ff6 */
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x033388 move.w #$2e, d0 */
    push_long(m, r, 0x033392u);                                        /* 0x03338C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033392:
    if ((r->sr & 4u) != 0u) return leave(r, 0x030FBCu);                /* 0x033392 beq.w $30fbc */
    r->d[0] = 0x200090u;                                               /* 0x033396 move.l #$200090, d0 */
    push_long(m, r, 0x0333A2u);                                        /* 0x03339C jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0333A2:
    if ((r->sr & 4u) != 0u) return leave(r, 0x030FF6u);                /* 0x0333A2 beq.w $30ff6 */
    goto L_0333B6;                                                     /* 0x0333A6 bra.b $333b6 */
L_0333A8:
    if ((uint16_t)r->d[2] > 0x90u) return leave(r, 0x030FBCu);         /* 0x0333A8 cmpi.w #$90, d2; 0x0333AC bhi.w $30fbc */
    push_long(m, r, 0x0333B6u);                                        /* 0x0333B0 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
L_0333B6:
    r->d[0] = set_word(r->d[0], 0x34u);                                /* 0x0333B6 move.w #$34, d0 */
    push_long(m, r, 0x0333C0u);                                        /* 0x0333BA jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0333C0:
    if ((r->sr & 4u) != 0u) return leave(r, 0x030FBCu);                /* 0x0333C0 beq.w $30fbc */
    push_long(m, r, 0x0333CAu);                                        /* 0x0333C4 jsr $1ff4.l */
    if (s_001FF4(m, r) < 0) return -1;
    if ((r->d[0] & 0x1u) == 0u) return leave(r, 0x030FBCu);            /* 0x0333CA btst.b #$0, d0; 0x0333CE beq.w $30fbc */
    if ((uint16_t)r->d[2] < 0x32u) return leave(r, 0x032C46u);         /* 0x0333D2 cmpi.w #$32, d2; 0x0333D6 bcs.w $32c46 */
    if ((uint16_t)r->d[2] > 0x60u) return leave(r, 0x030FBCu);         /* 0x0333DA cmpi.w #$60, d2; 0x0333DE bhi.w $30fbc */
    r->d[0] = set_word(r->d[0], 0x1Bu);                                /* 0x0333E2 move.w #$1b, d0 */
    push_long(m, r, 0x0333ECu);                                        /* 0x0333E6 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0333EC:
    return leave(r, 0x030FBCu);                                        /* 0x0333EC bra.w $30fbc */
}
