/* ROM 0x0399B2: AI handlers 0x0399B2-0x039AE3 (targets of the jump table 0x0394AA), ending in 0x038EBA, 0x0395A4, 0x039762 */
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

int Kk_0399B2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x039ADAu: goto L_039ADA;
    case 0x039A6Eu: goto L_039A6E;   /* entry: handler in the weight table 0x0397EE */
    case 0x039A28u: goto L_039A28;   /* other entry of this span */
    case 0x0399E2u: goto L_0399E2;
    case 0x039A14u: goto L_039A14;
    case 0x039A24u: goto L_039A24;
    case 0x039A58u: goto L_039A58;
    case 0x039A6Au: goto L_039A6A;
    case 0x039AA2u: goto L_039AA2;
    case 0x039AAEu: goto L_039AAE;
    case 0x039AD6u: goto L_039AD6;
    default: goto L_0399B2;
    }

L_0399B2:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x038EBAu);             /* 0x0399B2 tst.l d6; 0x0399B4 bpl.w $38eba */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_039ADA;                 /* 0x0399B8 cmpi.w #$6, $5c(a3); 0x0399BE beq.w $39ada */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x039E80u);  /* 0x0399C2 cmpi.w #$b, $5c(a3); 0x0399C8 beq.w $39e80 */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) < 0) goto L_0399E4;          /* 0x0399CC tst.l $3c(a3); 0x0399D0 bmi.b $399e4 */
    push_long(m, r, 0x0399D8u);                                        /* 0x0399D2 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0399D8 clr.w $58(a2) */
    push_long(m, r, 0x0399E2u);                                        /* 0x0399DC jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0399E2:
    goto L_0399B2;                                                     /* 0x0399E2 bra.b $399b2 */
L_0399E4:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x038EBAu);             /* 0x0399E4 tst.l d6; 0x0399E6 bpl.w $38eba */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_039ADA;                 /* 0x0399EA cmpi.w #$6, $5c(a3); 0x0399F0 beq.w $39ada */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x039E80u);  /* 0x0399F4 cmpi.w #$b, $5c(a3); 0x0399FA beq.w $39e80 */
    if ((uint16_t)r->d[2] <= 0x40u) goto L_039A16;                     /* 0x0399FE cmpi.w #$40, d2; 0x039A02 bls.b $39a16 */
L_039A04:
    push_long(m, r, 0x039A0Au);                                        /* 0x039A04 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x039A0A clr.w $58(a2) */
    push_long(m, r, 0x039A14u);                                        /* 0x039A0E jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_039A14:
    goto L_0399E4;                                                     /* 0x039A14 bra.b $399e4 */
L_039A16:
    if ((int16_t)r->d[3] > 0x54) goto L_039A04;                        /* 0x039A16 cmpi.w #$54, d3; 0x039A1A bgt.b $39a04 */
    r->d[0] = 8u;                                                      /* 0x039A1C moveq #$8, d0 */
    push_long(m, r, 0x039A24u);                                        /* 0x039A1E jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039A24:
    return leave(r, 0x038EBAu);                                        /* 0x039A24 bra.w $38eba */
L_039A28:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x038EBAu);             /* 0x039A28 tst.l d6; 0x039A2A bpl.w $38eba */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_039ADA;                 /* 0x039A2E cmpi.w #$6, $5c(a3); 0x039A34 beq.w $39ada */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x039E80u);  /* 0x039A38 cmpi.w #$b, $5c(a3); 0x039A3E beq.w $39e80 */
    if ((uint16_t)r->d[2] <= 0x78u) goto L_039A5A;                     /* 0x039A42 cmpi.w #$78, d2; 0x039A46 bls.b $39a5a */
L_039A48:
    push_long(m, r, 0x039A4Eu);                                        /* 0x039A48 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x039A4E clr.w $58(a2) */
    push_long(m, r, 0x039A58u);                                        /* 0x039A52 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_039A58:
    goto L_039A28;                                                     /* 0x039A58 bra.b $39a28 */
L_039A5A:
    if ((int16_t)r->d[3] > 0x54) goto L_039A48;                        /* 0x039A5A cmpi.w #$54, d3; 0x039A5E bgt.b $39a48 */
    r->d[0] = set_word(r->d[0], 0x1Au);                                /* 0x039A60 move.w #$1a, d0 */
    push_long(m, r, 0x039A6Au);                                        /* 0x039A64 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039A6A:
    return leave(r, 0x038EBAu);                                        /* 0x039A6A bra.w $38eba */
L_039A6E:
    if ((int32_t)r->d[6] >= 0) goto L_039AB2;                          /* 0x039A6E tst.l d6; 0x039A70 bpl.w $39ab2 */
    if (rd16(m, r->a[3] + 0x56u) != 0xAu) {                            /* 0x039A74 cmpi.w #$a, $56(a3); 0x039A7A beq.b $39a8a */
        if ((uint16_t)r->d[2] > 0x40u) goto L_039A92;                  /* 0x039A7C cmpi.w #$40, d2; 0x039A80 bhi.b $39a92 */
        if ((int16_t)r->d[3] <= 0x50) goto L_039AA4;                   /* 0x039A82 cmpi.w #$50, d3; 0x039A86 ble.b $39aa4 */
        goto L_039A92;                                                 /* 0x039A88 bra.b $39a92 */
    }
    if ((uint16_t)r->d[2] <= 0x94u) goto L_039AA4;                     /* 0x039A8A cmpi.w #$94, d2; 0x039A8E bls.w $39aa4 */
L_039A92:
    push_long(m, r, 0x039A98u);                                        /* 0x039A92 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x039A98 clr.w $58(a2) */
    push_long(m, r, 0x039AA2u);                                        /* 0x039A9C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_039AA2:
    goto L_039A6E;                                                     /* 0x039AA2 bra.b $39a6e */
L_039AA4:
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x039AA4 move.w #$2e, d0 */
    push_long(m, r, 0x039AAEu);                                        /* 0x039AA8 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039AAE:
    return leave(r, 0x038EBAu);                                        /* 0x039AAE bra.w $38eba */
L_039AB2:
    if ((int16_t)r->d[2] > 0x44) return leave(r, 0x038EBAu);           /* 0x039AB2 cmpi.w #$44, d2; 0x039AB6 bgt.w $38eba */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x039ABA move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x039ABE btst.b #$0, $c(a2); 0x039AC4 beq.b $39aca */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x039AC6 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x039ACA swap d0 */
    r->d[0] = set_word(r->d[0], 8u);                                   /* 0x039ACC move.w #$8, d0 */
    push_long(m, r, 0x039AD6u);                                        /* 0x039AD0 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_039AD6:
    return leave(r, 0x038EBAu);                                        /* 0x039AD6 bra.w $38eba */
L_039ADA:
    push_long(m, r, 0x039ADEu);                                        /* 0x039ADA jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x039912u);              /* 0x039ADE bmi.w $39912 */
    goto L_039A6E;                                                     /* 0x039AE2 bra.b $39a6e */
}
