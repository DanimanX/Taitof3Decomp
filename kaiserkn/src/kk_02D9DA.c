/* ROM 0x02D9DA: Wait for opponent state 15, then choose a ranged approach or a facing-dependent close action. */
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

int Kk_02D9DA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02D9ECu: goto L_02D9EC;
    case 0x02DA0Au: goto L_02DA0A;
    case 0x02DA1Au: goto L_02DA1A;
    case 0x02DA3Au: goto L_02DA3A;
    case 0x02DA44u: goto L_02DA44;
    case 0x02DA52u: goto L_02DA52;
    case 0x02DA62u: goto L_02DA62;
    case 0x02DA7Eu: goto L_02DA7E;
    case 0x02DA86u: goto L_02DA86;
    default: goto L_02D9DA;
    }

L_02D9DA:
    if (rd16(m, r->a[3] + 0x5Au) == 0xFu) goto L_02D9EE;               /* 0x02D9DA cmpi.w #$f, $5a(a3); 0x02D9E0 beq.b $2d9ee */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02D9E2 clr.w $58(a2) */
    push_long(m, r, 0x02D9ECu);                                        /* 0x02D9E6 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_02D9EC:
    goto L_02D9DA;                                                     /* 0x02D9EC bra.b $2d9da */
L_02D9EE:
    push_long(m, r, 0x02D9F4u);                                        /* 0x02D9EE jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_02DA56;                        /* 0x02D9F4 beq.b $2da56 */
    if ((uint16_t)r->d[2] == 0x88u) goto L_02DA1A;                     /* 0x02D9F6 cmpi.w #$88, d2; 0x02D9FA beq.b $2da1a */
    if ((int16_t)r->d[2] < 0x88) goto L_02DA0E;                        /* 0x02D9FC blt.b $2da0e */
    r->d[0] = 0x1000088u;                                              /* 0x02D9FE move.l #$1000088, d0 */
    push_long(m, r, 0x02DA0Au);                                        /* 0x02DA04 jsr $2ac2e.l */
    r->pc = 0x02AC2Eu;
    if (Kk_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_02DA0A:
    goto L_02DA1A;                                                     /* 0x02DA0A bra.w $2da1a */
L_02DA0E:
    r->d[0] = 0x1000088u;                                              /* 0x02DA0E move.l #$1000088, d0 */
    push_long(m, r, 0x02DA1Au);                                        /* 0x02DA14 jsr $2ac20.l */
    r->pc = 0x02AC20u;
    if (Kk_02AC20(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_02DA1A:
    if (rd16(m, r->a[3] + 0x5Au) != 0xFu) return leave(r, 0x02D4D8u);  /* 0x02DA1A cmpi.w #$f, $5a(a3); 0x02DA20 bne.w $2d4d8 */
    r->d[0] = set_word(r->d[0], 5u);                                   /* 0x02DA24 move.w #$5, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02DA28 swap d0 */
    r->d[0] = set_word(r->d[0], 0x15u);                                /* 0x02DA2A move.w #$15, d0 */
    r->d[1] = 0x700044u;                                               /* 0x02DA2E move.l #$700044, d1 */
    push_long(m, r, 0x02DA3Au);                                        /* 0x02DA34 jsr $2aa50.l */
    r->pc = 0x02AA50u;
    if (Kk_02AA50(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_02DA3A:
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x02DA3A move.w #$9, d0 */
    push_long(m, r, 0x02DA44u);                                        /* 0x02DA3E jsr $2a998.l */
    r->pc = 0x02A998u;
    if (Kk_02A998(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_02DA44:
    if ((r->sr & 4u) != 0u) return leave(r, 0x02D4D8u);                /* 0x02DA44 beq.w $2d4d8 */
    r->d[0] = set_word(r->d[0], 0x30u);                                /* 0x02DA48 move.w #$30, d0 */
    push_long(m, r, 0x02DA52u);                                        /* 0x02DA4C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_02DA52:
    return leave(r, 0x02D4D8u);                                        /* 0x02DA52 bra.w $2d4d8 */
L_02DA56:
    r->d[0] = 0xF000040u;                                              /* 0x02DA56 move.l #$f000040, d0 */
    push_long(m, r, 0x02DA62u);                                        /* 0x02DA5C jsr $2ac2e.l */
    r->pc = 0x02AC2Eu;
    if (Kk_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_02DA62:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                         /* 0x02DA62 move.b #$f7, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x02DA66 btst.b #$0, $c(a2); 0x02DA6C beq.b $2da72 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                     /* 0x02DA6E move.b #$fb, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02DA72 swap d0 */
    r->d[0] = set_word(r->d[0], 0x18u);                                /* 0x02DA74 move.w #$18, d0 */
    push_long(m, r, 0x02DA7Eu);                                        /* 0x02DA78 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_02DA7E:
    r->d[0] = 6u;                                                      /* 0x02DA7E moveq #$6, d0 */
    push_long(m, r, 0x02DA86u);                                        /* 0x02DA80 jsr $2aa3c.l */
    return leave(r, 0x02AA3Cu);
L_02DA86:
    return leave(r, 0x02D4D8u);                                        /* 0x02DA86 bra.w $2d4d8 */
}
