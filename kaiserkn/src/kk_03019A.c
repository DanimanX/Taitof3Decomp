/* ROM 0x03019A: AI handlers 0x03019A-0x03022F (bmi 030168), ending in 0x02FDDE, 0x030166 */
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

int Kk_03019A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0301CCu: goto L_0301CC;   /* other entry of this span */
    case 0x0301AAu: goto L_0301AA;
    case 0x0301B8u: goto L_0301B8;
    case 0x0301E6u: goto L_0301E6;
    case 0x0301F2u: goto L_0301F2;
    case 0x03020Cu: goto L_03020C;
    case 0x03021Eu: goto L_03021E;
    case 0x03022Cu: goto L_03022C;
    default: goto L_03019A;
    }

L_03019A:
    if ((int16_t)r->d[3] < 0x34) goto L_0301AE;                        /* 0x03019A cmpi.w #$34, d3; 0x03019E blt.b $301ae */
    r->d[0] = set_word(r->d[0], 0x37u);                                /* 0x0301A0 move.w #$37, d0 */
    push_long(m, r, 0x0301AAu);                                        /* 0x0301A4 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0301AA:
    return leave(r, 0x02FDDEu);                                        /* 0x0301AA bra.w $2fdde */
L_0301AE:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0301AE clr.w $58(a2) */
    push_long(m, r, 0x0301B8u);                                        /* 0x0301B2 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0301B8:
    if ((int32_t)r->d[6] < 0) goto L_0301AE;                           /* 0x0301B8 tst.l d6; 0x0301BA bmi.b $301ae */
    if ((int16_t)r->d[2] < 0) return leave(r, 0x02FDDEu);              /* 0x0301BC tst.w d2; 0x0301BE bmi.w $2fdde */
    if ((uint16_t)r->d[2] > 0x48u) return leave(r, 0x02FDDEu);         /* 0x0301C2 cmpi.w #$48, d2; 0x0301C6 bhi.w $2fdde */
    return leave(r, 0x030166u);                                        /* 0x0301CA bra.b $30166 */
L_0301CC:
    push_long(m, r, 0x0301D0u);                                        /* 0x0301CC jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_0301F6;                           /* 0x0301D0 bmi.b $301f6 */
    if ((int16_t)rd16(m, r->a[2] + 8u) >= 0x35) goto L_0301E8;         /* 0x0301D2 cmpi.w #$35, $8(a2); 0x0301D8 bge.b $301e8 */
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x02FDDEu);             /* 0x0301DA tst.l d7; 0x0301DC bpl.w $2fdde */
    push_long(m, r, 0x0301E6u);                                        /* 0x0301E0 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0301E6:
    goto L_0301CC;                                                     /* 0x0301E6 bra.b $301cc */
L_0301E8:
    r->d[0] = set_word(r->d[0], 0x2Cu);                                /* 0x0301E8 move.w #$2c, d0 */
    push_long(m, r, 0x0301F2u);                                        /* 0x0301EC jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_0301F2:
    return leave(r, 0x02FDDEu);                                        /* 0x0301F2 bra.w $2fdde */
L_0301F6:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x02FDDEu);             /* 0x0301F6 tst.l d7; 0x0301F8 bpl.w $2fdde */
    if ((int32_t)r->d[6] >= 0) goto L_030222;                          /* 0x0301FC tst.l d6; 0x0301FE bpl.b $30222 */
    if ((uint16_t)r->d[2] <= 0x50u) goto L_03020E;                     /* 0x030200 cmpi.w #$50, d2; 0x030204 bls.b $3020e */
L_030206:
    push_long(m, r, 0x03020Cu);                                        /* 0x030206 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03020C:
    goto L_0301F6;                                                     /* 0x03020C bra.b $301f6 */
L_03020E:
    if ((uint16_t)r->d[3] > 0x30u) goto L_030206;                      /* 0x03020E cmpi.w #$30, d3; 0x030212 bhi.b $30206 */
    r->d[0] = set_word(r->d[0], 0x13u);                                /* 0x030214 move.w #$13, d0 */
    push_long(m, r, 0x03021Eu);                                        /* 0x030218 jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_03021E:
    return leave(r, 0x02FDDEu);                                        /* 0x03021E bra.w $2fdde */
L_030222:
    r->d[0] = set_word(r->d[0], 0x14u);                                /* 0x030222 move.w #$14, d0 */
    push_long(m, r, 0x03022Cu);                                        /* 0x030226 jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_03022C:
    return leave(r, 0x02FDDEu);                                        /* 0x03022C bra.w $2fdde */
}
