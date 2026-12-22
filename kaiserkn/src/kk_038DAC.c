/* ROM 0x038DAC: AI handlers 0x038DAC-0x038E6B (targets of the jump table 0x038304), ending in 0x037B98, 0x038A30, 0x038E6C */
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

int Kk_038DAC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x038DECu: goto L_038DEC;   /* other entry of this span */
    case 0x038E3Au: goto L_038E3A;   /* other entry of this span */
    case 0x038DCAu: goto L_038DCA;
    case 0x038DE8u: goto L_038DE8;
    case 0x038E1Cu: goto L_038E1C;
    case 0x038E28u: goto L_038E28;
    case 0x038E36u: goto L_038E36;
    case 0x038E5Cu: goto L_038E5C;
    case 0x038E68u: goto L_038E68;
    default: goto L_038DAC;
    }

L_038DAC:
    push_long(m, r, 0x038DB2u);                                        /* 0x038DAC jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x038E6Cu);           /* 0x038DB2 beq.w $38e6c */
    push_long(m, r, 0x038DBAu);                                        /* 0x038DB6 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x038DBA andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_038DCE;                        /* 0x038DBE beq.b $38dce */
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x038DC0 move.w #$33, d0 */
    push_long(m, r, 0x038DCAu);                                        /* 0x038DC4 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038DCA:
    return leave(r, 0x037B98u);                                        /* 0x038DCA bra.w $37b98 */
L_038DCE:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x037B98u);     /* 0x038DCE btst.b #$1d, d6; 0x038DD2 beq.w $37b98 */
    push_long(m, r, 0x038DDCu);                                        /* 0x038DD6 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0xCu);                                    /* 0x038DDC move.w #$c, $58(a2) */
    push_long(m, r, 0x038DE8u);                                        /* 0x038DE2 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_038DE8:
    return leave(r, 0x038A30u);                                        /* 0x038DE8 bra.w $38a30 */
L_038DEC:
    push_long(m, r, 0x038DF2u);                                        /* 0x038DEC jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x038E6Cu);           /* 0x038DF2 beq.b $38e6c */
    if ((uint16_t)r->d[2] <= 0x70u) goto L_038E2C;                     /* 0x038DF4 cmpi.w #$70, d2; 0x038DF8 bls.b $38e2c */
L_038DFA:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x16u));             /* 0x038DFA move.w $16(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0xECu));          /* 0x038DFE addi.w #$ec, d0 */
    if ((uint16_t)r->d[0] == rd16(m, r->a[3] + 0x18u)) goto L_038E1E;  /* 0x038E02 cmp.w $18(a3), d0; 0x038E06 beq.b $38e1e */
    if (rd16(m, r->a[3] + 0x5Cu) != 0xFu) return leave(r, 0x037B98u);  /* 0x038E08 cmpi.w #$f, $5c(a3); 0x038E0E bne.w $37b98 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x038E12 clr.w $58(a2) */
    push_long(m, r, 0x038E1Cu);                                        /* 0x038E16 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_038E1C:
    goto L_038DFA;                                                     /* 0x038E1C bra.b $38dfa */
L_038E1E:
    r->d[0] = set_word(r->d[0], 0x3Du);                                /* 0x038E1E move.w #$3d, d0 */
    push_long(m, r, 0x038E28u);                                        /* 0x038E22 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038E28:
    return leave(r, 0x037B98u);                                        /* 0x038E28 bra.w $37b98 */
L_038E2C:
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x038E2C move.w #$2e, d0 */
    push_long(m, r, 0x038E36u);                                        /* 0x038E30 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038E36:
    return leave(r, 0x037B98u);                                        /* 0x038E36 bra.w $37b98 */
L_038E3A:
    push_long(m, r, 0x038E40u);                                        /* 0x038E3A jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x038E6Cu);           /* 0x038E40 beq.b $38e6c */
L_038E42:
    if (rd16(m, r->a[3] + 0x5Cu) != 0xEu) return leave(r, 0x037B98u);  /* 0x038E42 cmpi.w #$e, $5c(a3); 0x038E48 bne.w $37b98 */
    if ((uint16_t)r->d[2] <= 0x70u) goto L_038E5E;                     /* 0x038E4C cmpi.w #$70, d2; 0x038E50 bls.b $38e5e */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x038E52 clr.w $58(a2) */
    push_long(m, r, 0x038E5Cu);                                        /* 0x038E56 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_038E5C:
    goto L_038E42;                                                     /* 0x038E5C bra.b $38e42 */
L_038E5E:
    r->d[0] = set_word(r->d[0], 0x38u);                                /* 0x038E5E move.w #$38, d0 */
    push_long(m, r, 0x038E68u);                                        /* 0x038E62 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038E68:
    return leave(r, 0x037B98u);                                        /* 0x038E68 bra.w $37b98 */
}
