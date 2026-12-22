/* ROM 0x03692E: roll non-zero 2-bit PRNG wait count, run approach check via Kk_02AC20, and exit to 0x0367D6 when Kk_02AE04 misses or D2.w > 0x70. */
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

/* ROM 0x02AC20: done (D0 = -1) when |D2.w| >= D0.w, else walk; r->pc = 0x000A86 when it yields. */
static int s_02AC20(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)r->d[2] < 0) r->d[2] = set_word(r->d[2], (uint16_t)-(uint16_t)r->d[2]); /* 0x02AC20 tst.w d2; 0x02AC24 neg.w d2 */
    if ((uint16_t)r->d[2] >= (uint16_t)r->d[0]) return Kk_02A516(m, r); /* 0x02AC26 cmp.w d0, d2; 0x02AC28 bcc.w $2a516 */
    return s_02ABB0(m, r);                                             /* 0x02AC2C bra.b $2abb0 */
}

int Kk_03692E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x036946u: goto L_036946;
    case 0x036962u: goto L_036962;
    default: goto L_03692E;
    }

L_03692E:
    push_long(m, r, 0x036932u);                                        /* 0x03692E jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x036932 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_03692E;                        /* 0x036936 beq.b $3692e */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 3));   /* 0x036938 lsl.w #$3, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03693A swap d0 */
    r->d[0] = set_word(r->d[0], 0xE0u);                                /* 0x03693C move.w #$e0, d0 */
    push_long(m, r, 0x036946u);                                        /* 0x036940 jsr $2ac20.l */
    if (s_02AC20(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036946:
    push_long(m, r, 0x03694Cu);                                        /* 0x036946 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0367D6u);           /* 0x03694C beq.w $367d6 */
    if ((uint16_t)r->d[2] > 0x70u) return leave(r, 0x0367D6u);         /* 0x036950 cmpi.w #$70, d2; 0x036954 bhi.w $367d6 */
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x036958 move.w #$33, d0 */
    push_long(m, r, 0x036962u);                                        /* 0x03695C jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_036962:
    return leave(r, 0x0367D6u);                                        /* 0x036962 bra.w $367d6 */
}
