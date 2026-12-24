/* ROM 0x030A40: AI handlers 0x030A40-0x030B85 (targets of the jump table 0x0304D6), ending in 0x02FDDE */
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

int Kk_030A40(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x030B7Cu: goto L_030B7C;
    case 0x030B4Au: goto L_030B4A;   /* entry: handler in the weight table 0x0307F2 */
    case 0x030A86u: goto L_030A86;   /* other entry of this span */
    case 0x030A70u: goto L_030A70;
    case 0x030A82u: goto L_030A82;
    case 0x030AB6u: goto L_030AB6;
    case 0x030AEEu: goto L_030AEE;
    case 0x030B00u: goto L_030B00;
    case 0x030B34u: goto L_030B34;
    case 0x030B46u: goto L_030B46;
    case 0x030B6Cu: goto L_030B6C;
    case 0x030B78u: goto L_030B78;
    default: goto L_030A40;
    }

L_030A40:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x02FDDEu);             /* 0x030A40 tst.l d6; 0x030A42 bpl.w $2fdde */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_030B7C;                 /* 0x030A46 cmpi.w #$6, $5c(a3); 0x030A4C beq.w $30b7c */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x030E5Au);  /* 0x030A50 cmpi.w #$b, $5c(a3); 0x030A56 beq.w $30e5a */
    if ((uint16_t)r->d[2] <= 0x48u) goto L_030A72;                     /* 0x030A5A cmpi.w #$48, d2; 0x030A5E bls.b $30a72 */
L_030A60:
    push_long(m, r, 0x030A66u);                                        /* 0x030A60 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x030A66 clr.w $58(a2) */
    push_long(m, r, 0x030A70u);                                        /* 0x030A6A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030A70:
    goto L_030A40;                                                     /* 0x030A70 bra.b $30a40 */
L_030A72:
    if ((int16_t)r->d[3] > 0x5A) goto L_030A60;                        /* 0x030A72 cmpi.w #$5a, d3; 0x030A76 bgt.b $30a60 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x030A78 move.w #$9, d0 */
    push_long(m, r, 0x030A82u);                                        /* 0x030A7C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030A82:
    return leave(r, 0x02FDDEu);                                        /* 0x030A82 bra.w $2fdde */
L_030A86:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x02FDDEu);             /* 0x030A86 tst.l d6; 0x030A88 bpl.w $2fdde */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_030B7C;                 /* 0x030A8C cmpi.w #$6, $5c(a3); 0x030A92 beq.w $30b7c */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x030E5Au);  /* 0x030A96 cmpi.w #$b, $5c(a3); 0x030A9C beq.w $30e5a */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) < 0) goto L_030AB8;          /* 0x030AA0 tst.l $3c(a3); 0x030AA4 bmi.b $30ab8 */
    push_long(m, r, 0x030AACu);                                        /* 0x030AA6 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x030AAC clr.w $58(a2) */
    push_long(m, r, 0x030AB6u);                                        /* 0x030AB0 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030AB6:
    goto L_030A86;                                                     /* 0x030AB6 bra.b $30a86 */
L_030AB8:
    if ((uint16_t)r->d[2] < 0x84u) goto L_030B04;                      /* 0x030AB8 cmpi.w #$84, d2; 0x030ABC bcs.b $30b04 */
L_030ABE:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x02FDDEu);             /* 0x030ABE tst.l d6; 0x030AC0 bpl.w $2fdde */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_030B7C;                 /* 0x030AC4 cmpi.w #$6, $5c(a3); 0x030ACA beq.w $30b7c */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x030E5Au);  /* 0x030ACE cmpi.w #$b, $5c(a3); 0x030AD4 beq.w $30e5a */
    if ((uint16_t)r->d[2] <= 0x80u) goto L_030AF0;                     /* 0x030AD8 cmpi.w #$80, d2; 0x030ADC bls.b $30af0 */
L_030ADE:
    push_long(m, r, 0x030AE4u);                                        /* 0x030ADE jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x030AE4 clr.w $58(a2) */
    push_long(m, r, 0x030AEEu);                                        /* 0x030AE8 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030AEE:
    goto L_030ABE;                                                     /* 0x030AEE bra.b $30abe */
L_030AF0:
    if ((int16_t)r->d[3] > 0x54) goto L_030ADE;                        /* 0x030AF0 cmpi.w #$54, d3; 0x030AF4 bgt.b $30ade */
    r->d[0] = set_word(r->d[0], 0x18u);                                /* 0x030AF6 move.w #$18, d0 */
    push_long(m, r, 0x030B00u);                                        /* 0x030AFA jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030B00:
    return leave(r, 0x02FDDEu);                                        /* 0x030B00 bra.w $2fdde */
L_030B04:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x02FDDEu);             /* 0x030B04 tst.l d6; 0x030B06 bpl.w $2fdde */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_030B7C;                 /* 0x030B0A cmpi.w #$6, $5c(a3); 0x030B10 beq.w $30b7c */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x030E5Au);  /* 0x030B14 cmpi.w #$b, $5c(a3); 0x030B1A beq.w $30e5a */
    if ((uint16_t)r->d[2] <= 0x80u) goto L_030B36;                     /* 0x030B1E cmpi.w #$80, d2; 0x030B22 bls.b $30b36 */
L_030B24:
    push_long(m, r, 0x030B2Au);                                        /* 0x030B24 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x030B2A clr.w $58(a2) */
    push_long(m, r, 0x030B34u);                                        /* 0x030B2E jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030B34:
    goto L_030B04;                                                     /* 0x030B34 bra.b $30b04 */
L_030B36:
    if ((int16_t)r->d[3] > 0x58) goto L_030B24;                        /* 0x030B36 cmpi.w #$58, d3; 0x030B3A bgt.b $30b24 */
    r->d[0] = set_word(r->d[0], 0xFu);                                 /* 0x030B3C move.w #$f, d0 */
    push_long(m, r, 0x030B46u);                                        /* 0x030B40 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030B46:
    return leave(r, 0x02FDDEu);                                        /* 0x030B46 bra.w $2fdde */
L_030B4A:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x02FDDEu);             /* 0x030B4A tst.l d6; 0x030B4C bpl.w $2fdde */
    if ((uint16_t)r->d[2] <= 0x60u) {                                  /* 0x030B50 cmpi.w #$60, d2; 0x030B54 bhi.b $30b5c */
        if ((int16_t)r->d[3] <= 0x54) goto L_030B6E;                   /* 0x030B56 cmpi.w #$54, d3; 0x030B5A ble.b $30b6e */
    }
    push_long(m, r, 0x030B62u);                                        /* 0x030B5C jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x030B62 clr.w $58(a2) */
    push_long(m, r, 0x030B6Cu);                                        /* 0x030B66 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030B6C:
    goto L_030B4A;                                                     /* 0x030B6C bra.b $30b4a */
L_030B6E:
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x030B6E move.w #$33, d0 */
    push_long(m, r, 0x030B78u);                                        /* 0x030B72 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030B78:
    return leave(r, 0x02FDDEu);                                        /* 0x030B78 bra.w $2fdde */
L_030B7C:
    push_long(m, r, 0x030B80u);                                        /* 0x030B7C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x030916u);              /* 0x030B80 bmi.w $30916 */
    goto L_030B4A;                                                     /* 0x030B84 bra.b $30b4a */
}
