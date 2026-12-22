/* ROM 0x039044: AI handlers 0x039044-0x03909D (targets of the weight table 0x038F18), ending in 0x038EBA */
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

int Kk_039044(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x039060u: goto L_039060;   /* other entry of this span */
    case 0x03905Cu: goto L_03905C;
    case 0x039078u: goto L_039078;
    case 0x03909Au: goto L_03909A;
    default: goto L_039044;
    }

L_039044:
    push_long(m, r, 0x03904Au);                                        /* 0x039044 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x03904Eu);                                        /* 0x03904A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03904E andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_039044;                        /* 0x039052 beq.b $39044 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 3));   /* 0x039054 lsl.w #$3, d0 */
    push_long(m, r, 0x03905Cu);                                        /* 0x039056 jsr $2ab1e.l */
    return leave(r, 0x02AB1Eu);
L_03905C:
    return leave(r, 0x038EBAu);                                        /* 0x03905C bra.w $38eba */
L_039060:
    push_long(m, r, 0x039064u);                                        /* 0x039060 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x039064 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_039060;                        /* 0x039068 beq.b $39060 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 2));   /* 0x03906A lsl.w #$2, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03906C swap d0 */
    r->d[0] = set_word(r->d[0], 0x58u);                                /* 0x03906E move.w #$58, d0 */
    push_long(m, r, 0x039078u);                                        /* 0x039072 jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039078:
    if ((r->sr & 4u) != 0u) return leave(r, 0x038EBAu);                /* 0x039078 beq.w $38eba */
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x038EBAu);             /* 0x03907C tst.l d6; 0x03907E bpl.w $38eba */
    push_long(m, r, 0x039086u);                                        /* 0x039082 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x038EBAu);              /* 0x039086 bmi.w $38eba */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));             /* 0x03908A andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x03908E add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x03909Eu + (uint32_t)(int16_t)r->d[0])); /* 0x039090 move.w $3909e(pc, d0.w), d0 */
    push_long(m, r, 0x03909Au);                                        /* 0x039094 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03909A:
    return leave(r, 0x038EBAu);                                        /* 0x03909A bra.w $38eba */
}
