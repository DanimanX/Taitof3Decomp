/* ROM 0x00656A: also translated in this file (lines with its addresses) */
/* ROM 0x0063C8: also translated in this file (lines with its addresses) */
/* ROM 0x006360: air throw of A3 by A2: hold it along the offsets of A1 until the script ends or 0x50 frames pass, release it, then go to the landing 0x005D4A. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x000C34: end the tasks with this ID, then start a new one (0x000C3E) */
static int sub_000C34(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, rd16(m, r->a[7] + 4u));                          /* 0x000C34 move.w $4(a7), -(a7) */
    CALL(Kk_000B56, 0x000B56u, 0x000C3Cu);                           /* 0x000C38 jsr $b56(pc) */
    r->a[7] += 2u;                                                   /* 0x000C3C addq.l #$2, a7 */
    r->pc = 0x000C3Eu; return Kk_000C3E(m, r);
}

/* 0x00656A: struggle: new inputs of the thrower speed the script up (and take 1 from D6), those of the held opponent add 2 to D6 */
static int sub_00656A(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[5] + 0x139Au) != 0u) goto L_006626;              /* 0x00656A tst.b $139a(a5) ; 0x00656E bne.w $6626 */
    if (rd8(m, r->a[4] + 6u) != 0u) goto L_0065D4;                   /* 0x006572 tst.b $6(a4) ; 0x006576 bne.b $65d4 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4]));                   /* 0x006578 move.w $0(a4), d2 */
    if ((uint16_t)r->d[2] == rd16(m, r->a[2] + 0x62u)) goto L_0065D4; /* 0x00657C cmp.w $62(a2), d2 ; 0x006580 beq.b $65d4 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[2] + 0x66u))); /* 0x006582 move.b $66(a2), d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[2] + 0x67u))); /* 0x006586 move.b $67(a2), d1 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & 0xFu));          /* 0x00658A andi.b #$f, d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] & 0xFu));          /* 0x00658E andi.b #$f, d1 */
    if ((uint8_t)r->d[1] == (uint8_t)r->d[0]) goto L_0065A2;         /* 0x006592 cmp.b d0, d1 ; 0x006594 beq.b $65a2 */
    wr16(m, r->a[2] + 0x62u, rd16(m, r->a[2] + 0x62u) + 1u);         /* 0x006596 addq.w #$1, $62(a2) */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u));           /* 0x00659A subq.w #$1, d6 */
    if ((uint16_t)r->d[2] == rd16(m, r->a[2] + 0x62u)) goto L_0065D4; /* 0x00659C cmp.w $62(a2), d2 ; 0x0065A0 beq.b $65d4 */
L_0065A2:
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[2] + 0x66u))); /* 0x0065A2 move.b $66(a2), d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[2] + 0x67u))); /* 0x0065A6 move.b $67(a2), d1 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & 0x70u));         /* 0x0065AA andi.b #$70, d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] & 0x70u));         /* 0x0065AE andi.b #$70, d1 */
    if ((uint8_t)r->d[1] == (uint8_t)r->d[0]) goto L_0065C2;         /* 0x0065B2 cmp.b d0, d1 ; 0x0065B4 beq.b $65c2 */
    wr16(m, r->a[2] + 0x62u, rd16(m, r->a[2] + 0x62u) + 1u);         /* 0x0065B6 addq.w #$1, $62(a2) */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u));           /* 0x0065BA subq.w #$1, d6 */
    if ((uint16_t)r->d[2] == rd16(m, r->a[2] + 0x62u)) goto L_0065D4; /* 0x0065BC cmp.w $62(a2), d2 ; 0x0065C0 beq.b $65d4 */
L_0065C2:
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[2] + 0x68u))); /* 0x0065C2 move.b $68(a2), d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[2] + 0x69u))); /* 0x0065C6 move.b $69(a2), d1 */
    if ((uint8_t)r->d[1] == (uint8_t)r->d[0]) goto L_0065D4;         /* 0x0065CA cmp.b d0, d1 ; 0x0065CC beq.b $65d4 */
    wr16(m, r->a[2] + 0x62u, rd16(m, r->a[2] + 0x62u) + 1u);         /* 0x0065CE addq.w #$1, $62(a2) */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u));           /* 0x0065D2 subq.w #$1, d6 */
L_0065D4:
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, rd32(m, r->a[2] + 0x6Cu) + 0x66u))); /* 0x0065D4 move.b ([$6c, a2], $66), d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, rd32(m, r->a[2] + 0x6Cu) + 0x67u))); /* 0x0065DC move.b ([$6c, a2], $67), d1 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & 0xFu));          /* 0x0065E4 andi.b #$f, d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] & 0xFu));          /* 0x0065E8 andi.b #$f, d1 */
    if ((uint8_t)r->d[1] == (uint8_t)r->d[0]) goto L_0065F2;         /* 0x0065EC cmp.b d0, d1 ; 0x0065EE beq.b $65f2 */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 2u));           /* 0x0065F0 addq.w #$2, d6 */
L_0065F2:
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, rd32(m, r->a[2] + 0x6Cu) + 0x66u))); /* 0x0065F2 move.b ([$6c, a2], $66), d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, rd32(m, r->a[2] + 0x6Cu) + 0x67u))); /* 0x0065FA move.b ([$6c, a2], $67), d1 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & 0x70u));         /* 0x006602 andi.b #$70, d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] & 0x70u));         /* 0x006606 andi.b #$70, d1 */
    if ((uint8_t)r->d[1] == (uint8_t)r->d[0]) goto L_006610;         /* 0x00660A cmp.b d0, d1 ; 0x00660C beq.b $6610 */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 2u));           /* 0x00660E addq.w #$2, d6 */
L_006610:
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, rd32(m, r->a[2] + 0x6Cu) + 0x68u))); /* 0x006610 move.b ([$6c, a2], $68), d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, rd32(m, r->a[2] + 0x6Cu) + 0x69u))); /* 0x006618 move.b ([$6c, a2], $69), d1 */
    if ((uint8_t)r->d[1] == (uint8_t)r->d[0]) goto L_006626;         /* 0x006620 cmp.b d0, d1 ; 0x006622 beq.b $6626 */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 2u));           /* 0x006624 addq.w #$2, d6 */
L_006626:
    r->pc = rd32(m, r->a[7]);                                        /* 0x006626 rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x007C68: add D0.w to the stun counter of A3 */
static int sub_007C68(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[3] + 0xEAu, rd16(m, r->a[3] + 0xEAu) + (uint16_t)r->d[0]); /* 0x007C68 add.w d0, $ea(a3) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x007C6C rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_006360(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x0064FEu) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x0064FEu: goto L_0064FE;
    default: break;
    }
    CALL(Kk_0066D0, 0x0066D0u, 0x006364u);                           /* 0x006360 jsr $66d0(pc) */
    push_long(m, r, r->d[0]);                                        /* 0x006364 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));           /* 0x006368 move.w $14(a3), d0 */
    CALL(Kk_007C2E, 0x007C2Eu, 0x006372u);                           /* 0x00636C jsr $7c2e.l */
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x006372 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    wr8(m, r->a[3], rd8(m, r->a[3]) | 0x04u);                        /* 0x006376 bset.b #$2, $0(a3) */
    wr8(m, r->a[3] + 1u, rd8(m, r->a[3] + 1u) & 0xEFu);              /* 0x00637C bclr.b #$4, $1(a3) */
    wr8(m, r->a[2] + 2u, rd8(m, r->a[2] + 2u) | 0x04u);              /* 0x006382 bset.b #$2, $2(a2) */
    wr8(m, r->a[3] + 2u, rd8(m, r->a[3] + 2u) & 0xEFu);              /* 0x006388 bclr.b #$4, $2(a3) */
    wr32(m, r->a[3] + 4u, rd32(m, r->a[2] + 4u));                    /* 0x00638E move.l $4(a2), $4(a3) */
    wr32(m, r->a[2] + 0x34u, 0u);                                    /* 0x006394 clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                    /* 0x006398 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                    /* 0x00639C clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                    /* 0x0063A0 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                    /* 0x0063A4 clr.w $62(a2) */
    wr16(m, r->a[2] + 0x1Eu, 0u);                                    /* 0x0063A8 clr.w $1e(a2) */
    r->d[6] = 0u;                                                    /* 0x0063AC moveq #$0, d6 */
    r->d[7] = 0u;                                                    /* 0x0063AE moveq #$0, d7 */
    r->d[0] = set_word(r->d[0], 0x1Eu);                              /* 0x0063B0 move.w #$1e, d0 */
    CALL(sub_007C68, 0x007C68u, 0x0063B8u);                           /* 0x0063B4 jsr $7c68.w */
L_0063B8:
    CALL(sub_00656A, 0x00656Au, 0x0063BCu);                           /* 0x0063B8 jsr $656a(pc) */
    if (rd16(m, r->a[2] + 0x5Eu) != 0u) goto L_0063C8;               /* 0x0063BC tst.w $5e(a2) ; 0x0063C0 bne.b $63c8 */
    if ((int16_t)r->d[6] < 0x50) goto L_006432;                      /* 0x0063C2 cmpi.w #$50, d6 ; 0x0063C6 blt.b $6432 */
L_0063C8:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 4u));              /* 0x0063C8 move.w $4(a1), d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) != 0u) goto L_0063D6;          /* 0x0063CC btst.b #$0, $c(a2) ; 0x0063D2 bne.b $63d6 */
    r->d[0] = set_word(r->d[0], (uint16_t)-(int32_t)r->d[0]);        /* 0x0063D4 neg.w d0 */
L_0063D6:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, r->a[2] + 4u))); /* 0x0063D6 add.w $4(a2), d0 */
    wr16(m, r->a[3] + 4u, (uint16_t)r->d[0]);                        /* 0x0063DA move.w d0, $4(a3) */
    push_long(m, r, r->a[3]);                                        /* 0x0063DE move.l a3, -(a7) */
    push_word(m, r, rd16(m, r->a[3] + 0x14u));                       /* 0x0063E0 move.w $14(a3), -(a7) */
    CALL(sub_000C34, 0x000C34u, 0x0063E8u);                           /* 0x0063E4 jsr $c34.w */
    r->a[7] += 6u;                                                   /* 0x0063E8 addq.l #$6, a7 */
    r->d[2] = rd32(m, r->a[4] - 4u);                                 /* 0x0063EA move.l -$4(a4), d2 */
    if (r->d[2] == 0u) goto L_0063F6;                                /* 0x0063EE beq.b $63f6 */
    r->a[4] = r->a[4] - 0x1Au;                                       /* 0x0063F0 lea.l -$1a(a4), a4 */
    goto L_0063FA;                                                   /* 0x0063F4 bra.b $63fa */
L_0063F6:
    r->a[4] = r->a[4] - 0x10u;                                       /* 0x0063F6 lea.l -$10(a4), a4 */
L_0063FA:
    CALL(Kk_00631A, 0x00631Au, 0x0063FEu);                           /* 0x0063FA jsr $631a(pc) */
    wr8(m, r->a[2] + 2u, rd8(m, r->a[2] + 2u) & 0xFBu);              /* 0x0063FE bclr.b #$2, $2(a2) */
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0xFEu);              /* 0x006404 bclr.b #$0, $3(a2) */
    wr16(m, r->a[2] + 0x1Cu, rd16(m, r->a[2] + 0xBCu));              /* 0x00640A move.w $bc(a2), $1c(a2) */
    wr16(m, r->a[2] + 0x1Eu, rd16(m, r->a[2] + 0x20u));              /* 0x006410 move.w $20(a2), $1e(a2) */
    wr8(m, r->a[5] + 0x3C25u, 0xFFu);                                /* 0x006416 st.b $3c25(a5) */
    wr16(m, r->a[2] + 0x5Eu, 0u);                                    /* 0x00641A clr.w $5e(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x56u));           /* 0x00641E move.w $56(a3), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[3] + 0xCu));            /* 0x006422 move.w $c(a3), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[3] + 4u));              /* 0x006426 move.w $4(a3), d2 */
    CALL(Kk_0075CC, 0x0075CCu, 0x00642Eu);                           /* 0x00642A jsr $75cc.w */
    r->pc = 0x005D4Au; return 0;                                     /* 0x00642E jmp $5d4a(pc) */
L_006432:
    if ((uint16_t)r->d[7] != 0u) goto L_00646C;                      /* 0x006432 tst.w d7 ; 0x006434 bne.b $646c */
    if (rd8(m, r->a[4] + 6u) != 1u) goto L_00646C;                   /* 0x006436 cmpi.b #$1, $6(a4) ; 0x00643C bne.b $646c */
    r->a[0] = r->a[4];                                               /* 0x00643E movea.l a4, a0 */
    push_long(m, r, r->a[1]);                                        /* 0x006440 movem.l a1, -(a7) */
    r->a[1] = rd32(m, r->a[2] + 0x6Cu);                              /* 0x006444 movea.l $6c(a2), a1 */
    CALL(Kk_03CF3E, 0x03CF3Eu, 0x00644Eu);                           /* 0x006448 jsr $3cf3e.l */
    r->a[1] = rd32(m, r->a[7]);                                      /* 0x00644E movem.l (a7)+, a1 */
    r->a[7] += 4u;
    r->d[7] = 0xFFFFFFFFu;                                           /* 0x006452 moveq #$ff, d7 */
    if (rd8(m, r->a[5] + 0x139Au) != 0u) goto L_00646C;              /* 0x006454 tst.b $139a(a5) ; 0x006458 bne.b $646c */
    if ((int16_t)rd16(m, r->a[3] + 0x60u) >= 0) goto L_00646C;       /* 0x00645A tst.w $60(a3) ; 0x00645E bpl.b $646c */
    wr16(m, r->a[2] + 0x64u, 0x1Eu);                                 /* 0x006460 move.w #$1e, $64(a2) */
    wr8(m, r->a[5] + 0x139Au, 0xFFu);                                /* 0x006466 st.b $139a(a5) */
    r->d[6] = 0u;                                                    /* 0x00646A moveq #$0, d6 */
L_00646C:
    if ((rd8(m, r->a[2] + 3u) & 1u) != 0u) goto L_0064E4;            /* 0x00646C btst.b #$0, $3(a2) ; 0x006472 bne.b $64e4 */
    if (rd8(m, r->a[4] + 6u) != 2u) goto L_0064E4;                   /* 0x006474 cmpi.b #$2, $6(a4) ; 0x00647A bne.b $64e4 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[2] + 0xCu)));  /* 0x00647C move.b $c(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));           /* 0x006480 andi.w #$1, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x006484 swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));           /* 0x006486 move.w $14(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 6u));           /* 0x00648A subq.w #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, r->a[2] + 0xB4u))); /* 0x00648C add.w $b4(a2), d0 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 0xB0u));           /* 0x006490 move.w $b0(a2), d2 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) != 0u) goto L_00649E;          /* 0x006494 btst.b #$0, $c(a2) ; 0x00649A bne.b $649e */
    r->d[2] = set_word(r->d[2], (uint16_t)-(int32_t)r->d[2]);        /* 0x00649C neg.w d2 */
L_00649E:
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + rd16(m, r->a[2] + 4u))); /* 0x00649E add.w $4(a2), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[2] + 8u));              /* 0x0064A2 move.w $8(a2), d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + rd16(m, r->a[2] + 0xB2u))); /* 0x0064A6 add.w $b2(a2), d3 */
    push_long(m, r, r->a[1]);                                        /* 0x0064AA movem.l a1, -(a7) */
    CALL(Kk_03D3EE, 0x03D3EEu, 0x0064B4u);                           /* 0x0064AE jsr $3d3ee.l */
    r->a[1] = rd32(m, r->a[7]);                                      /* 0x0064B4 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) | 0x01u);              /* 0x0064B8 bset.b #$0, $3(a2) */
    push_long(m, r, r->d[0]);                                        /* 0x0064BE movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0xBEu));           /* 0x0064C2 move.w $be(a2), d0 */
    CALL(Kk_007C16, 0x007C16u, 0x0064CCu);                           /* 0x0064C6 jsr $7c16.l */
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x0064CC movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], 8u);                                 /* 0x0064D0 move.w #$8, d0 */
    CALL(sub_007C68, 0x007C68u, 0x0064D8u);                           /* 0x0064D4 jsr $7c68.w */
    r->d[0] = set_word(r->d[0], 5u);                                 /* 0x0064D8 move.w #$5, d0 */
    CALL(Kk_007C6E, 0x007C6Eu, 0x0064E0u);                           /* 0x0064DC jsr $7c6e.w */
    CALL(Kk_007BC2, 0x007BC2u, 0x0064E4u);                           /* 0x0064E0 jsr $7bc2.w */
L_0064E4:
    wr32(m, r->a[2] + 8u, 0u);                                       /* 0x0064E4 clr.l $8(a2) */
    CALL(Kk_006506, 0x006506u, 0x0064ECu);                           /* 0x0064E8 jsr $6506(pc) */
    wr16(m, r->a[2] + 8u, rd16(m, r->a[1] + 0xCu));                  /* 0x0064EC move.w $c(a1), $8(a2) */
    CALL(Kk_007B8A, 0x007B8Au, 0x0064F6u);                           /* 0x0064F2 jsr $7b8a.w */
    push_long(m, r, r->a[3]);                                        /* 0x0064F6 movem.l d6/a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    CALL(Kk_0066DE, 0x0066DEu, 0x0064FEu);                           /* 0x0064FA jsr $66de(pc) */
L_0064FE:
    r->d[6] = rd32(m, r->a[7]);                                      /* 0x0064FE movem.l (a7)+, d6/a1/a3 */
    r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    goto L_0063B8;                                                   /* 0x006502 bra.w $63b8 */
}
