/* ROM 0x037762: AI handlers 0x037762-0x03784F (targets of the jump table 0x036F1A), ending in 0x0367D6, 0x037B4A */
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

int Kk_037762(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0377CCu: goto L_0377CC;
    case 0x0377DCu: goto L_0377DC;
    case 0x037806u: goto L_037806;
    case 0x037824u: goto L_037824;
    case 0x037832u: goto L_037832;
    case 0x037846u: goto L_037846;
    default: goto L_037762;
    }

L_037762:
    push_long(m, r, 0x037768u);                                        /* 0x037762 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x037B4Au);           /* 0x037768 beq.w $37b4a */
    if ((uint16_t)r->d[2] <= 0x78u) goto L_037828;                     /* 0x03776C cmpi.w #$78, d2; 0x037770 bls.w $37828 */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_0377E0; /* 0x037774 tst.b ([$2c, a3], $1); 0x03777C bmi.w $377e0 */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) < 0) goto L_0377E0; /* 0x037780 tst.b ([$30, a3], $1); 0x037788 bmi.w $377e0 */
    push_long(m, r, 0x037790u);                                        /* 0x03778C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x037790 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_0377E0;                        /* 0x037794 beq.b $377e0 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 6) goto L_037836;          /* 0x037796 cmpi.w #$6, $62(a3); 0x03779C bgt.w $37836 */
    wr8(m, r->a[2] + 0x67u, 0xFDu);                                    /* 0x0377A0 move.b #$fd, $67(a2) */
    push_long(m, r, 0x0377AAu);                                        /* 0x0377A6 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = r->d[0] & 1u;                                            /* 0x0377AA andi.l #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x22u));          /* 0x0377B0 addi.w #$22, d0 */
    r->d[0] = r->d[0] | 0x50000u;                                      /* 0x0377B4 ori.l #$50000, d0 */
    r->d[1] = 0x900030u;                                               /* 0x0377BA move.l #$900030, d1 */
    r->d[4] = 0x900050u;                                               /* 0x0377C0 move.l #$900050, d4 */
    push_long(m, r, 0x0377CCu);                                        /* 0x0377C6 jsr $2aab8.l */
    return s_02AAB8(m, r);
L_0377CC:
    push_long(m, r, 0x0377D0u);                                        /* 0x0377CC jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x0377D0 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) return leave(r, 0x0367D6u);           /* 0x0377D4 bne.w $367d6 */
    push_long(m, r, 0x0377DCu);                                        /* 0x0377D8 jsr $36b40(pc) */
    return leave(r, 0x036B40u);
L_0377DC:
    return leave(r, 0x0367D6u);                                        /* 0x0377DC bra.w $367d6 */
L_0377E0:
    if ((uint16_t)r->d[2] <= 0x78u) goto L_037828;                     /* 0x0377E0 cmpi.w #$78, d2; 0x0377E4 bls.b $37828 */
    push_long(m, r, 0x0377ECu);                                        /* 0x0377E6 jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                    /* 0x0377EC move.w d0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 0x1Cu));          /* 0x0377EE addi.w #$1c, d4 */
    push_long(m, r, 0x0377F8u);                                        /* 0x0377F2 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] <= (uint16_t)r->d[4]) goto L_037810;         /* 0x0377F8 cmp.w d4, d0; 0x0377FA bls.b $37810 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0377FC clr.w $58(a2) */
    push_long(m, r, 0x037806u);                                        /* 0x037800 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_037806:
    if (rd16(m, r->a[3] + 0x5Cu) == 0u) return leave(r, 0x0367D6u);    /* 0x037806 tst.w $5c(a3); 0x03780A beq.w $367d6 */
    goto L_0377E0;                                                     /* 0x03780E bra.b $377e0 */
L_037810:
    push_long(m, r, 0x037814u);                                        /* 0x037810 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x037814 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_037836;                        /* 0x037818 beq.b $37836 */
    r->d[0] = set_word(r->d[0], 0x3Du);                                /* 0x03781A move.w #$3d, d0 */
    push_long(m, r, 0x037824u);                                        /* 0x03781E jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037824:
    return leave(r, 0x0367D6u);                                        /* 0x037824 bra.w $367d6 */
L_037828:
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x037828 move.w #$33, d0 */
    push_long(m, r, 0x037832u);                                        /* 0x03782C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037832:
    return leave(r, 0x0367D6u);                                        /* 0x037832 bra.w $367d6 */
L_037836:
    push_long(m, r, 0x03783Cu);                                        /* 0x037836 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03783C clr.w $58(a2) */
    push_long(m, r, 0x037846u);                                        /* 0x037840 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_037846:
    if (rd16(m, r->a[3] + 0x5Cu) == 0u) return leave(r, 0x0367D6u);    /* 0x037846 tst.w $5c(a3); 0x03784A beq.w $367d6 */
    goto L_037836;                                                     /* 0x03784E bra.b $37836 */
}
