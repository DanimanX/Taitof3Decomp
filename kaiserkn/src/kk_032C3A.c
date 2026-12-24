/* ROM 0x032C3A: random choice between two approach + special move plans (distance 0x42 or 0x40); ends in 0x030FBC */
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

int Kk_032C3A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x032C46u: goto L_032C46;
    case 0x032C5Au: goto L_032C5A;
    case 0x032C80u: goto L_032C80;
    case 0x032C98u: goto L_032C98;
    case 0x032CBEu: goto L_032CBE;
    default: goto L_032C3A;
    }

L_032C3A:
    push_long(m, r, 0x032C3Eu);                                        /* 0x032C3A jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((r->d[0] & 0x1u) == 0u) goto L_032C84;                         /* 0x032C3E btst.b #$0, d0; 0x032C42 beq.w $32c84 */
L_032C46:
    if ((uint16_t)r->d[2] > 0x64u) return leave(r, 0x030FBCu);         /* 0x032C46 cmpi.w #$64, d2; 0x032C4A bhi.w $30fbc */
L_032C4E:
    r->d[0] = 0xC00042u;                                               /* 0x032C4E move.l #$c00042, d0 */
    push_long(m, r, 0x032C5Au);                                        /* 0x032C54 jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_032C5A:
    if ((r->sr & 8u) == 0u) {                                          /* 0x032C5A bmi.w $32c62 */
        goto L_032C4E;                                                 /* 0x032C5E bra.w $32c4e */
    }
    r->d[0] = 0xFBFB0000u;                                             /* 0x032C62 move.l #$fbfb0000, d0 */
    if ((rd8(m, r->a[2] + 0xDu) & 0x1u) != 0u) {                       /* 0x032C68 btst.b #$0, $d(a2); 0x032C6E beq.b $32c76 */
        r->d[0] = 0xF7F70000u;                                         /* 0x032C70 move.l #$f7f70000, d0 */
    }
    r->d[0] = set_word(r->d[0], 8u);                                   /* 0x032C76 move.w #$8, d0 */
    push_long(m, r, 0x032C80u);                                        /* 0x032C7A jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_032C80:
    return leave(r, 0x030FBCu);                                        /* 0x032C80 bra.w $30fbc */
L_032C84:
    if ((uint16_t)r->d[2] > 0x60u) return leave(r, 0x030FBCu);         /* 0x032C84 cmpi.w #$60, d2; 0x032C88 bhi.w $30fbc */
L_032C8C:
    r->d[0] = 0xC00040u;                                               /* 0x032C8C move.l #$c00040, d0 */
    push_long(m, r, 0x032C98u);                                        /* 0x032C92 jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_032C98:
    if ((r->sr & 8u) == 0u) {                                          /* 0x032C98 bmi.w $32ca0 */
        goto L_032C8C;                                                 /* 0x032C9C bra.w $32c8c */
    }
    r->d[0] = 0xFBFB0000u;                                             /* 0x032CA0 move.l #$fbfb0000, d0 */
    if ((rd8(m, r->a[2] + 0xDu) & 0x1u) != 0u) {                       /* 0x032CA6 btst.b #$0, $d(a2); 0x032CAC beq.b $32cb4 */
        r->d[0] = 0xF7F70000u;                                         /* 0x032CAE move.l #$f7f70000, d0 */
    }
    r->d[0] = set_word(r->d[0], 0x17u);                                /* 0x032CB4 move.w #$17, d0 */
    push_long(m, r, 0x032CBEu);                                        /* 0x032CB8 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_032CBE:
    return leave(r, 0x030FBCu);                                        /* 0x032CBE bra.w $30fbc */
}
