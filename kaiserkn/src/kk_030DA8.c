/* ROM 0x030DA8: AI handlers 0x030DA8-0x030E8D (targets of the jump table 0x0304D6), ending in 0x02FDDE */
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

int Kk_030DA8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x030DEAu: goto L_030DEA;   /* other entry of this span */
    case 0x030E22u: goto L_030E22;   /* other entry of this span */
    case 0x030E5Au: goto L_030E5A;   /* other entry of this span */
    case 0x030DD6u: goto L_030DD6;
    case 0x030DE2u: goto L_030DE2;
    case 0x030DFAu: goto L_030DFA;
    case 0x030E1Eu: goto L_030E1E;
    case 0x030E32u: goto L_030E32;
    case 0x030E56u: goto L_030E56;
    case 0x030E6Au: goto L_030E6A;
    case 0x030E8Au: goto L_030E8A;
    default: goto L_030DA8;
    }

L_030DA8:
    push_long(m, r, 0x030DAEu);                                        /* 0x030DA8 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x030F64u);           /* 0x030DAE beq.w $30f64 */
L_030DB2:
    if (rd16(m, r->a[3] + 0x5Cu) == 0u) return leave(r, 0x02FDDEu);    /* 0x030DB2 tst.w $5c(a3); 0x030DB6 beq.w $2fdde */
    if ((uint16_t)r->d[2] <= 0x5Eu) {                                  /* 0x030DBA cmpi.w #$5e, d2; 0x030DBE bhi.b $30dc6 */
        if ((int16_t)r->d[3] <= 0x54) goto L_030DD8;                   /* 0x030DC0 cmpi.w #$54, d3; 0x030DC4 ble.b $30dd8 */
    }
    push_long(m, r, 0x030DCCu);                                        /* 0x030DC6 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x030DCC clr.w $58(a2) */
    push_long(m, r, 0x030DD6u);                                        /* 0x030DD0 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030DD6:
    goto L_030DB2;                                                     /* 0x030DD6 bra.b $30db2 */
L_030DD8:
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x030DD8 move.w #$33, d0 */
    push_long(m, r, 0x030DE2u);                                        /* 0x030DDC jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030DE2:
    if ((int32_t)r->d[6] < 0) goto L_030DD8;                           /* 0x030DE2 tst.l d6; 0x030DE4 bmi.b $30dd8 */
    return leave(r, 0x02FDDEu);                                        /* 0x030DE6 bra.w $2fdde */
L_030DEA:
    push_long(m, r, 0x030DF0u);                                        /* 0x030DEA jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x030F64u);           /* 0x030DF0 beq.w $30f64 */
L_030DF4:
    push_long(m, r, 0x030DFAu);                                        /* 0x030DF4 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030DFA:
    push_long(m, r, 0x030DFEu);                                        /* 0x030DFA jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x030F64u);              /* 0x030DFE bmi.w $30f64 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) <= 0xA) goto L_030DF4;       /* 0x030E02 cmpi.w #$a, $62(a3); 0x030E08 ble.b $30df4 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 0x18) return leave(r, 0x02FDDEu); /* 0x030E0A cmpi.w #$18, $62(a3); 0x030E10 bgt.w $2fdde */
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x030E14 move.w #$33, d0 */
    push_long(m, r, 0x030E1Eu);                                        /* 0x030E18 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030E1E:
    return leave(r, 0x02FDDEu);                                        /* 0x030E1E bra.w $2fdde */
L_030E22:
    push_long(m, r, 0x030E28u);                                        /* 0x030E22 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x030F64u);           /* 0x030E28 beq.w $30f64 */
L_030E2C:
    push_long(m, r, 0x030E32u);                                        /* 0x030E2C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030E32:
    push_long(m, r, 0x030E36u);                                        /* 0x030E32 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x030F64u);              /* 0x030E36 bmi.w $30f64 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) <= 5) goto L_030E2C;         /* 0x030E3A cmpi.w #$5, $62(a3); 0x030E40 ble.b $30e2c */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 0xF) return leave(r, 0x02FDDEu); /* 0x030E42 cmpi.w #$f, $62(a3); 0x030E48 bgt.w $2fdde */
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x030E4C move.w #$33, d0 */
    push_long(m, r, 0x030E56u);                                        /* 0x030E50 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030E56:
    return leave(r, 0x02FDDEu);                                        /* 0x030E56 bra.w $2fdde */
L_030E5A:
    push_long(m, r, 0x030E60u);                                        /* 0x030E5A jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x030F64u);           /* 0x030E60 beq.w $30f64 */
L_030E64:
    push_long(m, r, 0x030E6Au);                                        /* 0x030E64 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030E6A:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x02FDDEu);             /* 0x030E6A tst.l d6; 0x030E6C bpl.w $2fdde */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 0x16) return leave(r, 0x02FDDEu); /* 0x030E70 cmpi.w #$16, $62(a3); 0x030E76 bgt.w $2fdde */
    if ((uint16_t)r->d[2] > 0x9Au) goto L_030E64;                      /* 0x030E7A cmpi.w #$9a, d2; 0x030E7E bhi.b $30e64 */
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x030E80 move.w #$33, d0 */
    push_long(m, r, 0x030E8Au);                                        /* 0x030E84 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030E8A:
    return leave(r, 0x02FDDEu);                                        /* 0x030E8A bra.w $2fdde */
}
