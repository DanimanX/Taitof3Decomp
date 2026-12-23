/* ROM 0x03C186: AI handlers 0x03C186-0x03C2F1 (targets of the jump table 0x03BCAE), ending in 0x03B6E0 */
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

int Kk_03C186(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03C2D0u: goto L_03C2D0;   /* entry: handler in the weight table 0x03BFCE */
    case 0x03C22Au: goto L_03C22A;   /* other entry of this span */
    case 0x03C1ACu: goto L_03C1AC;
    case 0x03C1DAu: goto L_03C1DA;
    case 0x03C1EAu: goto L_03C1EA;
    case 0x03C214u: goto L_03C214;
    case 0x03C226u: goto L_03C226;
    case 0x03C250u: goto L_03C250;
    case 0x03C27Eu: goto L_03C27E;
    case 0x03C290u: goto L_03C290;
    case 0x03C2BAu: goto L_03C2BA;
    case 0x03C2CCu: goto L_03C2CC;
    case 0x03C2E0u: goto L_03C2E0;
    case 0x03C2EEu: goto L_03C2EE;
    default: goto L_03C186;
    }

L_03C186:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x03B6E0u);             /* 0x03C186 tst.l d6; 0x03C188 bpl.w $3b6e0 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_03C2D0;                 /* 0x03C18C cmpi.w #$6, $5c(a3); 0x03C192 beq.w $3c2d0 */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) < 0) goto L_03C1AE;          /* 0x03C196 tst.l $3c(a3); 0x03C19A bmi.b $3c1ae */
    push_long(m, r, 0x03C1A2u);                                        /* 0x03C19C jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03C1A2 clr.w $58(a2) */
    push_long(m, r, 0x03C1ACu);                                        /* 0x03C1A6 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03C1AC:
    goto L_03C186;                                                     /* 0x03C1AC bra.b $3c186 */
L_03C1AE:
    if ((uint16_t)r->d[2] < 0x68u) goto L_03C1EE;                      /* 0x03C1AE cmpi.w #$68, d2; 0x03C1B2 bcs.b $3c1ee */
L_03C1B4:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x03B6E0u);             /* 0x03C1B4 tst.l d6; 0x03C1B6 bpl.w $3b6e0 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_03C2D0;                 /* 0x03C1BA cmpi.w #$6, $5c(a3); 0x03C1C0 beq.w $3c2d0 */
    if ((uint16_t)r->d[2] <= 0x70u) goto L_03C1DC;                     /* 0x03C1C4 cmpi.w #$70, d2; 0x03C1C8 bls.b $3c1dc */
L_03C1CA:
    push_long(m, r, 0x03C1D0u);                                        /* 0x03C1CA jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03C1D0 clr.w $58(a2) */
    push_long(m, r, 0x03C1DAu);                                        /* 0x03C1D4 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03C1DA:
    goto L_03C1B4;                                                     /* 0x03C1DA bra.b $3c1b4 */
L_03C1DC:
    if ((int16_t)r->d[3] > 0x54) goto L_03C1CA;                        /* 0x03C1DC cmpi.w #$54, d3; 0x03C1E0 bgt.b $3c1ca */
    r->d[0] = 9u;                                                      /* 0x03C1E2 moveq #$9, d0 */
    push_long(m, r, 0x03C1EAu);                                        /* 0x03C1E4 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03C1EA:
    return leave(r, 0x03B6E0u);                                        /* 0x03C1EA bra.w $3b6e0 */
L_03C1EE:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x03B6E0u);             /* 0x03C1EE tst.l d6; 0x03C1F0 bpl.w $3b6e0 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_03C2D0;                 /* 0x03C1F4 cmpi.w #$6, $5c(a3); 0x03C1FA beq.w $3c2d0 */
    if ((uint16_t)r->d[2] <= 0x48u) goto L_03C216;                     /* 0x03C1FE cmpi.w #$48, d2; 0x03C202 bls.b $3c216 */
L_03C204:
    push_long(m, r, 0x03C20Au);                                        /* 0x03C204 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03C20A clr.w $58(a2) */
    push_long(m, r, 0x03C214u);                                        /* 0x03C20E jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03C214:
    goto L_03C1EE;                                                     /* 0x03C214 bra.b $3c1ee */
L_03C216:
    if ((int16_t)r->d[3] > 0x58) goto L_03C204;                        /* 0x03C216 cmpi.w #$58, d3; 0x03C21A bgt.b $3c204 */
    r->d[0] = set_word(r->d[0], 0xEu);                                 /* 0x03C21C move.w #$e, d0 */
    push_long(m, r, 0x03C226u);                                        /* 0x03C220 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03C226:
    return leave(r, 0x03B6E0u);                                        /* 0x03C226 bra.w $3b6e0 */
L_03C22A:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x03B6E0u);             /* 0x03C22A tst.l d6; 0x03C22C bpl.w $3b6e0 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_03C2D0;                 /* 0x03C230 cmpi.w #$6, $5c(a3); 0x03C236 beq.w $3c2d0 */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) < 0) goto L_03C252;          /* 0x03C23A tst.l $3c(a3); 0x03C23E bmi.b $3c252 */
    push_long(m, r, 0x03C246u);                                        /* 0x03C240 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03C246 clr.w $58(a2) */
    push_long(m, r, 0x03C250u);                                        /* 0x03C24A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03C250:
    goto L_03C22A;                                                     /* 0x03C250 bra.b $3c22a */
L_03C252:
    if ((uint16_t)r->d[2] < 0x68u) goto L_03C294;                      /* 0x03C252 cmpi.w #$68, d2; 0x03C256 bcs.b $3c294 */
L_03C258:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x03B6E0u);             /* 0x03C258 tst.l d6; 0x03C25A bpl.w $3b6e0 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_03C2D0;                 /* 0x03C25E cmpi.w #$6, $5c(a3); 0x03C264 beq.w $3c2d0 */
    if ((uint16_t)r->d[2] <= 0x70u) goto L_03C280;                     /* 0x03C268 cmpi.w #$70, d2; 0x03C26C bls.b $3c280 */
L_03C26E:
    push_long(m, r, 0x03C274u);                                        /* 0x03C26E jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03C274 clr.w $58(a2) */
    push_long(m, r, 0x03C27Eu);                                        /* 0x03C278 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03C27E:
    goto L_03C258;                                                     /* 0x03C27E bra.b $3c258 */
L_03C280:
    if ((int16_t)r->d[3] > 0x54) goto L_03C26E;                        /* 0x03C280 cmpi.w #$54, d3; 0x03C284 bgt.b $3c26e */
    r->d[0] = set_word(r->d[0], 0x18u);                                /* 0x03C286 move.w #$18, d0 */
    push_long(m, r, 0x03C290u);                                        /* 0x03C28A jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03C290:
    return leave(r, 0x03B6E0u);                                        /* 0x03C290 bra.w $3b6e0 */
L_03C294:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x03B6E0u);             /* 0x03C294 tst.l d6; 0x03C296 bpl.w $3b6e0 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_03C2D0;                 /* 0x03C29A cmpi.w #$6, $5c(a3); 0x03C2A0 beq.w $3c2d0 */
    if ((uint16_t)r->d[2] <= 0x48u) goto L_03C2BC;                     /* 0x03C2A4 cmpi.w #$48, d2; 0x03C2A8 bls.b $3c2bc */
L_03C2AA:
    push_long(m, r, 0x03C2B0u);                                        /* 0x03C2AA jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03C2B0 clr.w $58(a2) */
    push_long(m, r, 0x03C2BAu);                                        /* 0x03C2B4 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03C2BA:
    goto L_03C294;                                                     /* 0x03C2BA bra.b $3c294 */
L_03C2BC:
    if ((int16_t)r->d[3] > 0x58) goto L_03C2AA;                        /* 0x03C2BC cmpi.w #$58, d3; 0x03C2C0 bgt.b $3c2aa */
    r->d[0] = set_word(r->d[0], 0x18u);                                /* 0x03C2C2 move.w #$18, d0 */
    push_long(m, r, 0x03C2CCu);                                        /* 0x03C2C6 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03C2CC:
    return leave(r, 0x03B6E0u);                                        /* 0x03C2CC bra.w $3b6e0 */
L_03C2D0:
    push_long(m, r, 0x03C2D4u);                                        /* 0x03C2D0 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_03C2E4;                        /* 0x03C2D4 beq.b $3c2e4 */
    r->d[0] = set_word(r->d[0], 0xBu);                                 /* 0x03C2D6 move.w #$b, d0 */
    push_long(m, r, 0x03C2E0u);                                        /* 0x03C2DA jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03C2E0:
    return leave(r, 0x03B6E0u);                                        /* 0x03C2E0 bra.w $3b6e0 */
L_03C2E4:
    r->d[0] = set_word(r->d[0], 0x1Au);                                /* 0x03C2E4 move.w #$1a, d0 */
    push_long(m, r, 0x03C2EEu);                                        /* 0x03C2E8 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03C2EE:
    return leave(r, 0x03B6E0u);                                        /* 0x03C2EE bra.w $3b6e0 */
}
