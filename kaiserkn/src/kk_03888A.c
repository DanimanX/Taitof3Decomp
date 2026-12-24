/* ROM 0x03888A: AI fighter distance/state check; dispatches to 0x037B98, 0x038CE4, 0x038766, Kk_02A96A (yields at 0x000A86), or Kk_02A770 + 0x02A8A2 (yields at 0x000A86). */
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

int Kk_03888A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03895Cu: goto L_03895C;
    case 0x038902u: goto L_038902;   /* other entry of this span */
    case 0x0388BAu: goto L_0388BA;
    case 0x0388ECu: goto L_0388EC;
    case 0x0388FEu: goto L_0388FE;
    case 0x038924u: goto L_038924;
    case 0x038930u: goto L_038930;
    case 0x038958u: goto L_038958;
    default: goto L_03888A;
    }

L_03888A:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x037B98u);             /* 0x03888A tst.l d6; 0x03888C bpl.w $37b98 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_03895C;                 /* 0x038890 cmpi.w #$6, $5c(a3); 0x038896 beq.w $3895c */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x038CE4u);  /* 0x03889A cmpi.w #$b, $5c(a3); 0x0388A0 beq.w $38ce4 */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) < 0) goto L_0388BC;          /* 0x0388A4 tst.l $3c(a3); 0x0388A8 bmi.b $388bc */
    push_long(m, r, 0x0388B0u);                                        /* 0x0388AA jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0388B0 clr.w $58(a2) */
    push_long(m, r, 0x0388BAu);                                        /* 0x0388B4 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0388BA:
    goto L_03888A;                                                     /* 0x0388BA bra.b $3888a */
L_0388BC:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x037B98u);             /* 0x0388BC tst.l d6; 0x0388BE bpl.w $37b98 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_03895C;                 /* 0x0388C2 cmpi.w #$6, $5c(a3); 0x0388C8 beq.w $3895c */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x038CE4u);  /* 0x0388CC cmpi.w #$b, $5c(a3); 0x0388D2 beq.w $38ce4 */
    if ((uint16_t)r->d[2] <= 0x50u) goto L_0388EE;                     /* 0x0388D6 cmpi.w #$50, d2; 0x0388DA bls.b $388ee */
L_0388DC:
    push_long(m, r, 0x0388E2u);                                        /* 0x0388DC jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0388E2 clr.w $58(a2) */
    push_long(m, r, 0x0388ECu);                                        /* 0x0388E6 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0388EC:
    goto L_0388BC;                                                     /* 0x0388EC bra.b $388bc */
L_0388EE:
    if ((int16_t)r->d[3] > 0x58) goto L_0388DC;                        /* 0x0388EE cmpi.w #$58, d3; 0x0388F2 bgt.b $388dc */
    r->d[0] = set_word(r->d[0], 0x18u);                                /* 0x0388F4 move.w #$18, d0 */
    push_long(m, r, 0x0388FEu);                                        /* 0x0388F8 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0388FE:
    return leave(r, 0x037B98u);                                        /* 0x0388FE bra.w $37b98 */
L_038902:
    if ((int32_t)r->d[6] >= 0) goto L_038934;                          /* 0x038902 tst.l d6; 0x038904 bpl.w $38934 */
    if ((uint16_t)r->d[2] <= 0x40u) {                                  /* 0x038908 cmpi.w #$40, d2; 0x03890C bhi.b $38914 */
        if ((int16_t)r->d[3] <= 0x50) goto L_038926;                   /* 0x03890E cmpi.w #$50, d3; 0x038912 ble.b $38926 */
    }
    push_long(m, r, 0x03891Au);                                        /* 0x038914 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03891A clr.w $58(a2) */
    push_long(m, r, 0x038924u);                                        /* 0x03891E jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_038924:
    goto L_038902;                                                     /* 0x038924 bra.b $38902 */
L_038926:
    r->d[0] = set_word(r->d[0], 0x38u);                                /* 0x038926 move.w #$38, d0 */
    push_long(m, r, 0x038930u);                                        /* 0x03892A jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038930:
    return leave(r, 0x037B98u);                                        /* 0x038930 bra.w $37b98 */
L_038934:
    if ((uint16_t)r->d[2] > 0x3Eu) return leave(r, 0x037B98u);         /* 0x038934 cmpi.w #$3e, d2; 0x038938 bhi.w $37b98 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x03893C move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x038940 btst.b #$0, $c(a2); 0x038946 beq.b $3894c */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x038948 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03894C swap d0 */
    r->d[0] = set_word(r->d[0], 8u);                                   /* 0x03894E move.w #$8, d0 */
    push_long(m, r, 0x038958u);                                        /* 0x038952 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038958:
    return leave(r, 0x037B98u);                                        /* 0x038958 bra.w $37b98 */
L_03895C:
    push_long(m, r, 0x038960u);                                        /* 0x03895C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x038766u);              /* 0x038960 bmi.w $38766 */
    goto L_038902;                                                     /* 0x038964 bra.b $38902 */
}
