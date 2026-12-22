/* ROM 0x030CAA: AI handlers 0x030CAA-0x030DA7 (targets of the jump table 0x0304D6), ending in 0x02FDDE */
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

int Kk_030CAA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x030D22u: goto L_030D22;   /* other entry of this span */
    case 0x030D92u: goto L_030D92;   /* other entry of this span */
    case 0x030CCAu: goto L_030CCA;
    case 0x030CE8u: goto L_030CE8;
    case 0x030CFEu: goto L_030CFE;
    case 0x030D16u: goto L_030D16;
    case 0x030D42u: goto L_030D42;
    case 0x030D48u: goto L_030D48;
    case 0x030D5Eu: goto L_030D5E;
    case 0x030D74u: goto L_030D74;
    case 0x030D88u: goto L_030D88;
    case 0x030DA4u: goto L_030DA4;
    default: goto L_030CAA;
    }

L_030CAA:
    push_long(m, r, 0x030CB0u);                                        /* 0x030CAA jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x030F64u);           /* 0x030CB0 beq.w $30f64 */
    if ((uint16_t)r->d[2] < 0x76u) goto L_030CEC;                      /* 0x030CB4 cmpi.w #$76, d2; 0x030CB8 bcs.b $30cec */
    if ((uint16_t)r->d[2] <= 0xA0u) {                                  /* 0x030CBA cmpi.w #$a0, d2; 0x030CBE bhi.b $30cca */
        r->d[0] = set_word(r->d[0], 6u);                               /* 0x030CC0 move.w #$6, d0 */
        push_long(m, r, 0x030CCAu);                                    /* 0x030CC4 jsr $2aa3c.l */
        return leave(r, 0x02AA3Cu);
    }
L_030CCA:
    if (rd16(m, r->a[3] + 0x5Cu) != 5u) return leave(r, 0x02FDDEu);    /* 0x030CCA cmpi.w #$5, $5c(a3); 0x030CD0 bne.w $2fdde */
    if ((int8_t)rd8(m, rd32(m, r->a[2] + 0x2Cu) + 1u) < 0) goto L_030D02; /* 0x030CD4 tst.b ([$2c, a2], $1); 0x030CDC bmi.b $30d02 */
    r->d[0] = set_word(r->d[0], 0x32u);                                /* 0x030CDE move.w #$32, d0 */
    push_long(m, r, 0x030CE8u);                                        /* 0x030CE2 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030CE8:
    return leave(r, 0x02FDDEu);                                        /* 0x030CE8 bra.w $2fdde */
L_030CEC:
    if (rd16(m, r->a[3] + 0x56u) == 4u) goto L_030D02;                 /* 0x030CEC cmpi.w #$4, $56(a3); 0x030CF2 beq.b $30d02 */
    r->d[0] = set_word(r->d[0], 0x1Fu);                                /* 0x030CF4 move.w #$1f, d0 */
    push_long(m, r, 0x030CFEu);                                        /* 0x030CF8 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030CFE:
    return leave(r, 0x02FDDEu);                                        /* 0x030CFE bra.w $2fdde */
L_030D02:
    if (rd16(m, r->a[3] + 0x5Cu) != 5u) return leave(r, 0x02FDDEu);    /* 0x030D02 cmpi.w #$5, $5c(a3); 0x030D08 bne.w $2fdde */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x030D0C clr.w $58(a2) */
    push_long(m, r, 0x030D16u);                                        /* 0x030D10 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030D16:
    if ((int8_t)rd8(m, rd32(m, r->a[2] + 0x2Cu) + 1u) >= 0) goto L_030CCA; /* 0x030D16 tst.b ([$2c, a2], $1); 0x030D1E bpl.b $30cca */
    goto L_030D02;                                                     /* 0x030D20 bra.b $30d02 */
L_030D22:
    push_long(m, r, 0x030D28u);                                        /* 0x030D22 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x030F64u);           /* 0x030D28 beq.w $30f64 */
    if ((uint16_t)r->d[2] > 0xF0u) goto L_030D62;                      /* 0x030D2C cmpi.w #$f0, d2; 0x030D30 bhi.b $30d62 */
    if ((uint16_t)r->d[2] <= 0x9Eu) return leave(r, 0x030C54u);        /* 0x030D32 cmpi.w #$9e, d2; 0x030D36 bls.w $30c54 */
    r->d[0] = 5u;                                                      /* 0x030D3A moveq #$5, d0 */
    push_long(m, r, 0x030D42u);                                        /* 0x030D3C jsr $2aa22.l */
    return s_02AA22(m, r);
L_030D42:
    push_long(m, r, 0x030D48u);                                        /* 0x030D42 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030D48:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x02FDDEu);             /* 0x030D48 tst.l d7; 0x030D4A bpl.w $2fdde */
    if ((uint16_t)r->d[2] > 0xCAu) goto L_030D42;                      /* 0x030D4E cmpi.w #$ca, d2; 0x030D52 bhi.b $30d42 */
    r->d[0] = set_word(r->d[0], 0x14u);                                /* 0x030D54 move.w #$14, d0 */
    push_long(m, r, 0x030D5Eu);                                        /* 0x030D58 jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_030D5E:
    return leave(r, 0x02FDDEu);                                        /* 0x030D5E bra.w $2fdde */
L_030D62:
    push_long(m, r, 0x030D68u);                                        /* 0x030D62 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] <= 0xA0u) goto L_030D78;                     /* 0x030D68 cmpi.w #$a0, d0; 0x030D6C bls.w $30d78 */
    push_long(m, r, 0x030D74u);                                        /* 0x030D70 jsr $30100(pc) */
    return leave(r, 0x030100u);
L_030D74:
    return leave(r, 0x02FDDEu);                                        /* 0x030D74 bra.w $2fdde */
L_030D78:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x030D78 clr.w $58(a2) */
    push_long(m, r, 0x030D82u);                                        /* 0x030D7C jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x030D88u);                                        /* 0x030D82 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030D88:
    if (rd16(m, r->a[3] + 0x5Cu) == 0u) return leave(r, 0x02FDDEu);    /* 0x030D88 tst.w $5c(a3); 0x030D8C beq.w $2fdde */
    goto L_030D78;                                                     /* 0x030D90 bra.b $30d78 */
L_030D92:
    push_long(m, r, 0x030D96u);                                        /* 0x030D92 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));             /* 0x030D96 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x1Cu));          /* 0x030D9A addi.w #$1c, d0 */
    push_long(m, r, 0x030DA4u);                                        /* 0x030D9E jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030DA4:
    return leave(r, 0x02FDDEu);                                        /* 0x030DA4 bra.w $2fdde */
}
