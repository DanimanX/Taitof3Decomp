/* ROM 0x038AF8: AI fighter decision routine (yields via 0x02AAB8/0x02A96A/0x02A8A2 -> 0x000A86, or exits to 0x038E6C / 0x037B98). */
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

int Kk_038AF8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x038B8Au: goto L_038B8A;   /* other entry of this span */
    case 0x038B58u: goto L_038B58;
    case 0x038B6Au: goto L_038B6A;
    case 0x038B86u: goto L_038B86;
    case 0x038B94u: goto L_038B94;
    case 0x038BA8u: goto L_038BA8;
    default: goto L_038AF8;
    }

L_038AF8:
    push_long(m, r, 0x038AFEu);                                        /* 0x038AF8 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x038E6Cu);           /* 0x038AFE beq.w $38e6c */
    if ((uint16_t)r->d[2] <= 0x90u) goto L_038B6E;                     /* 0x038B02 cmpi.w #$90, d2; 0x038B06 bls.w $38b6e */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_038B6E; /* 0x038B0A tst.b ([$2c, a3], $1); 0x038B12 bmi.w $38b6e */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) < 0) goto L_038B6E; /* 0x038B16 tst.b ([$30, a3], $1); 0x038B1E bmi.w $38b6e */
    push_long(m, r, 0x038B26u);                                        /* 0x038B22 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x038B26 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_038B6E;                        /* 0x038B2A beq.b $38b6e */
    wr8(m, r->a[2] + 0x67u, 0xFDu);                                    /* 0x038B2C move.b #$fd, $67(a2) */
    push_long(m, r, 0x038B36u);                                        /* 0x038B32 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = r->d[0] & 1u;                                            /* 0x038B36 andi.l #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x22u));          /* 0x038B3C addi.w #$22, d0 */
    r->d[0] = r->d[0] | 0x50000u;                                      /* 0x038B40 ori.l #$50000, d0 */
    r->d[1] = 0x900030u;                                               /* 0x038B46 move.l #$900030, d1 */
    r->d[4] = 0x900050u;                                               /* 0x038B4C move.l #$900050, d4 */
    push_long(m, r, 0x038B58u);                                        /* 0x038B52 jsr $2aab8.l */
    return s_02AAB8(m, r);
L_038B58:
    if ((uint16_t)r->d[2] > 0x68u) return leave(r, 0x037B98u);         /* 0x038B58 cmpi.w #$68, d2; 0x038B5C bhi.w $37b98 */
    r->d[0] = set_word(r->d[0], 0x1Du);                                /* 0x038B60 move.w #$1d, d0 */
    push_long(m, r, 0x038B6Au);                                        /* 0x038B64 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038B6A:
    return leave(r, 0x037B98u);                                        /* 0x038B6A bra.w $37b98 */
L_038B6E:
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 6) goto L_038B98;          /* 0x038B6E cmpi.w #$6, $62(a3); 0x038B74 bgt.b $38b98 */
    push_long(m, r, 0x038B7Au);                                        /* 0x038B76 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x038B7A andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) return leave(r, 0x037B98u);           /* 0x038B7E bne.w $37b98 */
    push_long(m, r, 0x038B86u);                                        /* 0x038B82 jsr $37f1c(pc) */
    r->pc = 0x037F1Cu;
    if (Kk_037F1C(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038B86:
    return leave(r, 0x037B98u);                                        /* 0x038B86 bra.w $37b98 */
L_038B8A:
    r->d[0] = set_word(r->d[0], 0x3Fu);                                /* 0x038B8A move.w #$3f, d0 */
    push_long(m, r, 0x038B94u);                                        /* 0x038B8E jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038B94:
    return leave(r, 0x037B98u);                                        /* 0x038B94 bra.w $37b98 */
L_038B98:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x038B98 clr.w $58(a2) */
    push_long(m, r, 0x038BA2u);                                        /* 0x038B9C jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x038BA8u);                                        /* 0x038BA2 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_038BA8:
    if (rd16(m, r->a[2] + 0x5Cu) == 0u) return leave(r, 0x037B98u);    /* 0x038BA8 tst.w $5c(a2); 0x038BAC beq.w $37b98 */
    goto L_038B98;                                                     /* 0x038BB0 bra.b $38b98 */
}
