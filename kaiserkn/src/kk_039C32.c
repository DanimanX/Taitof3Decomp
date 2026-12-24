/* ROM 0x039C32: AI handlers 0x039C32-0x039D83 (targets of the jump table 0x0394AA), ending in 0x038EBA, 0x0395A4, 0x039762 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_039C32(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x039C86u: goto L_039C86;   /* other entry of this span */
    case 0x039D54u: goto L_039D54;   /* other entry of this span */
    case 0x039C50u: goto L_039C50;
    case 0x039C74u: goto L_039C74;
    case 0x039C82u: goto L_039C82;
    case 0x039D04u: goto L_039D04;
    case 0x039D16u: goto L_039D16;
    case 0x039D24u: goto L_039D24;
    case 0x039D4Au: goto L_039D4A;
    case 0x039D72u: goto L_039D72;
    case 0x039D80u: goto L_039D80;
    default: goto L_039C32;
    }

L_039C32:
    push_long(m, r, 0x039C38u);                                        /* 0x039C32 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x039FB0u);           /* 0x039C38 beq.w $39fb0 */
    push_long(m, r, 0x039C40u);                                        /* 0x039C3C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x039FB0u);              /* 0x039C40 bmi.w $39fb0 */
    r->d[0] = 0x1000078u;                                              /* 0x039C44 move.l #$1000078, d0 */
    push_long(m, r, 0x039C50u);                                        /* 0x039C4A jsr $2ac2e.l */
    if ((r->pc = 0x02AC2Eu, Kk_02AC2E(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039C50:
    if ((r->sr & 4u) != 0u) return leave(r, 0x038EBAu);                /* 0x039C50 beq.w $38eba */
    if (rd16(m, r->a[3] + 0x5Cu) != 5u) return leave(r, 0x038EBAu);    /* 0x039C54 cmpi.w #$5, $5c(a3); 0x039C5A bne.w $38eba */
    push_long(m, r, 0x039C62u);                                        /* 0x039C5E jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_039C78;                        /* 0x039C62 beq.b $39c78 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x039C64 move.b #$fb, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x039C68 swap d0 */
    r->d[0] = set_word(r->d[0], 0x18u);                                /* 0x039C6A move.w #$18, d0 */
    push_long(m, r, 0x039C74u);                                        /* 0x039C6E jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039C74:
    return leave(r, 0x038EBAu);                                        /* 0x039C74 bra.w $38eba */
L_039C78:
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x039C78 move.w #$2e, d0 */
    push_long(m, r, 0x039C82u);                                        /* 0x039C7C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039C82:
    return leave(r, 0x038EBAu);                                        /* 0x039C82 bra.w $38eba */
L_039C86:
    push_long(m, r, 0x039C8Cu);                                        /* 0x039C86 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x039FB0u);           /* 0x039C8C beq.w $39fb0 */
    push_long(m, r, 0x039C94u);                                        /* 0x039C90 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x039FB0u);              /* 0x039C94 bmi.w $39fb0 */
    if ((int32_t)r->d[6] < 0) return leave(r, 0x039762u);              /* 0x039C98 tst.l d6; 0x039C9A bmi.w $39762 */
    if ((uint16_t)r->d[2] <= 0x60u) goto L_039D1A;                     /* 0x039C9E cmpi.w #$60, d2; 0x039CA2 bls.w $39d1a */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_039D1A; /* 0x039CA6 tst.b ([$2c, a3], $1); 0x039CAE bmi.w $39d1a */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) < 0) goto L_039D1A; /* 0x039CB2 tst.b ([$30, a3], $1); 0x039CBA bmi.w $39d1a */
    if ((uint16_t)r->d[2] > 0xA0u) goto L_039D28;                      /* 0x039CBE cmpi.w #$a0, d2; 0x039CC2 bhi.w $39d28 */
    push_long(m, r, 0x039CCAu);                                        /* 0x039CC6 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x039CCA andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_039D1A;                        /* 0x039CCE beq.b $39d1a */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 6) goto L_039D1A;          /* 0x039CD0 cmpi.w #$6, $62(a3); 0x039CD6 bgt.b $39d1a */
    wr8(m, r->a[2] + 0x67u, 0xFDu);                                    /* 0x039CD8 move.b #$fd, $67(a2) */
    push_long(m, r, 0x039CE2u);                                        /* 0x039CDE jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = r->d[0] & 1u;                                            /* 0x039CE2 andi.l #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x22u));          /* 0x039CE8 addi.w #$22, d0 */
    r->d[0] = r->d[0] | 0x50000u;                                      /* 0x039CEC ori.l #$50000, d0 */
    r->d[1] = 0x900030u;                                               /* 0x039CF2 move.l #$900030, d1 */
    r->d[4] = 0x900050u;                                               /* 0x039CF8 move.l #$900050, d4 */
    push_long(m, r, 0x039D04u);                                        /* 0x039CFE jsr $2aab8.l */
    return (r->pc = 0x02AAB8u, Kk_02AAB8(m, r));
L_039D04:
    if ((uint16_t)r->d[2] > 0x68u) return leave(r, 0x038EBAu);         /* 0x039D04 cmpi.w #$68, d2; 0x039D08 bhi.w $38eba */
    r->d[0] = set_word(r->d[0], 0xEu);                                 /* 0x039D0C move.w #$e, d0 */
    push_long(m, r, 0x039D16u);                                        /* 0x039D10 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039D16:
    return leave(r, 0x038EBAu);                                        /* 0x039D16 bra.w $38eba */
L_039D1A:
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x039D1A move.w #$2e, d0 */
    push_long(m, r, 0x039D24u);                                        /* 0x039D1E jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039D24:
    return leave(r, 0x038EBAu);                                        /* 0x039D24 bra.w $38eba */
L_039D28:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) return leave(r, 0x0395A4u); /* 0x039D28 tst.b ([$2c, a3], $1); 0x039D30 bmi.w $395a4 */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) < 0) return leave(r, 0x0395A4u); /* 0x039D34 tst.b ([$30, a3], $1); 0x039D3C bmi.w $395a4 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x039D40 clr.w $58(a2) */
    push_long(m, r, 0x039D4Au);                                        /* 0x039D44 jsr $2a8a2.l */
    return (r->pc = 0x02A8A2u, Kk_02A8A2(m, r));
L_039D4A:
    if (rd16(m, r->a[3] + 0x5Cu) == 0u) return leave(r, 0x038EBAu);    /* 0x039D4A tst.w $5c(a3); 0x039D4E beq.w $38eba */
    goto L_039D28;                                                     /* 0x039D52 bra.b $39d28 */
L_039D54:
    push_long(m, r, 0x039D58u);                                        /* 0x039D54 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x039D58 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_039D76;                        /* 0x039D5C beq.b $39d76 */
    if ((uint16_t)r->d[0] == 3u) goto L_039D76;                        /* 0x039D5E cmpi.w #$3, d0; 0x039D62 beq.b $39d76 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));             /* 0x039D64 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x1Cu));          /* 0x039D68 addi.w #$1c, d0 */
    push_long(m, r, 0x039D72u);                                        /* 0x039D6C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039D72:
    return leave(r, 0x038EBAu);                                        /* 0x039D72 bra.w $38eba */
L_039D76:
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x039D76 move.w #$2e, d0 */
    push_long(m, r, 0x039D80u);                                        /* 0x039D7A jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039D80:
    return leave(r, 0x038EBAu);                                        /* 0x039D80 bra.w $38eba */
}
