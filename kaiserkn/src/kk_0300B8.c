/* ROM 0x0300B8: AI handlers 0x0300B8-0x0300E9 (targets of the weight table 0x02FE3A), ending in 0x02FDDE */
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

int Kk_0300B8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0300CAu: goto L_0300CA;
    case 0x0300E2u: goto L_0300E2;
    case 0x0300FCu: goto L_0300FC;
    default: goto L_0300B8;
    }

L_0300B8:
    if ((uint16_t)r->d[2] >= 0x4Eu) goto L_0300D0;                     /* 0x0300B8 cmpi.w #$4e, d2; 0x0300BC bcc.b $300d0 */
    r->d[0] = 0x120004Eu;                                              /* 0x0300BE move.l #$120004e, d0 */
    push_long(m, r, 0x0300CAu);                                        /* 0x0300C4 jsr $2ac20.l */
    if (s_02AC20(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0300CA:
    if ((r->sr & 4u) != 0u) return leave(r, 0x02FDDEu);                /* 0x0300CA beq.w $2fdde */
    goto L_0300E6;                                                     /* 0x0300CE bra.b $300e6 */
L_0300D0:
    if ((uint16_t)r->d[2] <= 0x9Eu) goto L_0300E6;                     /* 0x0300D0 cmpi.w #$9e, d2; 0x0300D4 bls.b $300e6 */
    r->d[0] = 0x120009Eu;                                              /* 0x0300D6 move.l #$120009e, d0 */
    push_long(m, r, 0x0300E2u);                                        /* 0x0300DC jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0300E2:
    if ((r->sr & 4u) != 0u) return leave(r, 0x02FDDEu);                /* 0x0300E2 beq.w $2fdde */
L_0300E6:
    push_long(m, r, 0x0300EAu);                                        /* 0x0300E6 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));             /* 0x0300EA andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) return leave(r, 0x02FDDEu);           /* 0x0300EE bne.w $2fdde */
    r->d[0] = set_word(r->d[0], 0xEu);                                 /* 0x0300F2 move.w #$e, d0 */
    push_long(m, r, 0x0300FCu);                                        /* 0x0300F6 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0300FC:
    return leave(r, 0x02FDDEu);                                        /* 0x0300FC bra.w $2fdde */
}
