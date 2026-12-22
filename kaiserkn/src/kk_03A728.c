/* ROM 0x03A728: wait until the opponent is down (A3+0x5A = 0xF), go to its side and attack; back to 0x03A03E */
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

/* ROM 0x02AC2E: done (D0 = -1) when |D2.w| <= D0.w, else walk; r->pc = 0x000A86 when it yields. */
static int s_02AC2E(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)r->d[2] < 0) r->d[2] = set_word(r->d[2], (uint16_t)-(uint16_t)r->d[2]); /* 0x02AC2E tst.w d2; 0x02AC32 neg.w d2 */
    if ((uint16_t)r->d[2] <= (uint16_t)r->d[0]) return Kk_02A516(m, r); /* 0x02AC34 cmp.w d0, d2; 0x02AC36 bls.w $2a516 */
    return s_02ABB0(m, r);                                             /* 0x02AC3A bra.w $2abb0 */
}

int Kk_03A728(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03A73Au: goto L_03A73A;
    case 0x03A750u: goto L_03A750;
    case 0x03A76Eu: goto L_03A76E;
    case 0x03A778u: goto L_03A778;
    case 0x03A780u: goto L_03A780;
    case 0x03A790u: goto L_03A790;
    case 0x03A7A0u: goto L_03A7A0;
    case 0x03A7A6u: goto L_03A7A6;
    default: goto L_03A728;
    }

L_03A728:
    if (rd16(m, r->a[3] + 0x5Au) == 0xFu) goto L_03A73C;               /* 0x03A728 cmpi.w #$f, $5a(a3); 0x03A72E beq.b $3a73c */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03A730 clr.w $58(a2) */
    push_long(m, r, 0x03A73Au);                                        /* 0x03A734 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03A73A:
    goto L_03A728;                                                     /* 0x03A73A bra.b $3a728 */
L_03A73C:
    push_long(m, r, 0x03A742u);                                        /* 0x03A73C jsr $39fc8.l */
    if (Kk_039FC8(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_03A784;                        /* 0x03A742 beq.b $3a784 */
    r->d[0] = 0x1000080u;                                              /* 0x03A744 move.l #$1000080, d0 */
    push_long(m, r, 0x03A750u);                                        /* 0x03A74A jsr $2abaa.l */
    if (s_02ABAA(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03A750:
    if (rd16(m, r->a[3] + 0x5Au) != 0xFu) return leave(r, 0x03A03Eu);  /* 0x03A750 cmpi.w #$f, $5a(a3); 0x03A756 bne.w $3a03e */
    r->d[0] = 5u;                                                      /* 0x03A75A moveq #$5, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03A75C swap d0 */
    r->d[0] = set_word(r->d[0], 0x15u);                                /* 0x03A75E move.w #$15, d0 */
    r->d[1] = 0x600038u;                                               /* 0x03A762 move.l #$600038, d1 */
    push_long(m, r, 0x03A76Eu);                                        /* 0x03A768 jsr $2aa50.l */
    r->pc = 0x02AA50u;
    if (Kk_02AA50(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03A76E:
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x03A76E move.w #$9, d0 */
    push_long(m, r, 0x03A778u);                                        /* 0x03A772 jsr $2a998.l */
    r->pc = 0x02A998u;
    if (Kk_02A998(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03A778:
    if ((r->sr & 4u) != 0u) return leave(r, 0x03A03Eu);                /* 0x03A778 beq.w $3a03e */
    push_long(m, r, 0x03A780u);                                        /* 0x03A77C jsr $3a65a(pc) */
    return leave(r, 0x03A65Au);
L_03A780:
    return leave(r, 0x03A03Eu);                                        /* 0x03A780 bra.w $3a03e */
L_03A784:
    r->d[0] = 0x800048u;                                               /* 0x03A784 move.l #$800048, d0 */
    push_long(m, r, 0x03A790u);                                        /* 0x03A78A jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03A790:
    if ((r->d[6] & 0x4000000u) == 0u) goto L_03A7A2;                   /* 0x03A790 btst.b #$1a, d6; 0x03A794 beq.b $3a7a2 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03A796 clr.w $58(a2) */
    push_long(m, r, 0x03A7A0u);                                        /* 0x03A79A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03A7A0:
    goto L_03A790;                                                     /* 0x03A7A0 bra.b $3a790 */
L_03A7A2:
    push_long(m, r, 0x03A7A6u);                                        /* 0x03A7A2 jsr $3a668(pc) */
    return leave(r, 0x03A668u);
L_03A7A6:
    return leave(r, 0x03A03Eu);                                        /* 0x03A7A6 bra.w $3a03e */
}
