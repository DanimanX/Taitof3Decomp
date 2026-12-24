/* ROM 0x006150: ground throw of A3 by A2: hold it along the offsets of A1 until the script ends or 0x50 frames pass, hit it on script flag 2, release it and go back to the control routine A2+0x78. */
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

int Kk_006150(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x0062F4u) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {
    case 0x0061A8u: goto L_0061A8;                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x0062F4u: goto L_0062F4;
    default: break;
    }
    CALL(Kk_0066D0, 0x0066D0u, 0x006154u);                           /* 0x006150 jsr $66d0(pc) */
    push_long(m, r, r->d[0]);                                        /* 0x006154 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));           /* 0x006158 move.w $14(a3), d0 */
    CALL(Kk_007C2E, 0x007C2Eu, 0x006162u);                           /* 0x00615C jsr $7c2e.l */
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x006162 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    wr8(m, r->a[3], rd8(m, r->a[3]) | 0x04u);                        /* 0x006166 bset.b #$2, $0(a3) */
    wr8(m, r->a[3] + 1u, rd8(m, r->a[3] + 1u) & 0xEFu);              /* 0x00616C bclr.b #$4, $1(a3) */
    wr8(m, r->a[2] + 2u, rd8(m, r->a[2] + 2u) | 0x04u);              /* 0x006172 bset.b #$2, $2(a2) */
    wr8(m, r->a[3] + 2u, rd8(m, r->a[3] + 2u) & 0xEFu);              /* 0x006178 bclr.b #$4, $2(a3) */
    wr32(m, r->a[3] + 4u, rd32(m, r->a[2] + 4u));                    /* 0x00617E move.l $4(a2), $4(a3) */
    wr32(m, r->a[2] + 0x34u, 0u);                                    /* 0x006184 clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                    /* 0x006188 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                    /* 0x00618C clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                    /* 0x006190 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                    /* 0x006194 clr.w $62(a2) */
    wr16(m, r->a[2] + 0x1Eu, 0u);                                    /* 0x006198 clr.w $1e(a2) */
    r->d[6] = 0u;                                                    /* 0x00619C moveq #$0, d6 */
    r->d[7] = 0u;                                                    /* 0x00619E moveq #$0, d7 */
    r->d[0] = set_word(r->d[0], 0x1Eu);                              /* 0x0061A0 move.w #$1e, d0 */
    CALL(sub_007C68, 0x007C68u, 0x0061A8u);                           /* 0x0061A4 jsr $7c68.w */
L_0061A8:
    CALL(sub_00656A, 0x00656Au, 0x0061ACu);                           /* 0x0061A8 jsr $656a(pc) */
    if (rd16(m, r->a[2] + 0x5Eu) != 0u) goto L_0061BA;               /* 0x0061AC tst.w $5e(a2) ; 0x0061B0 bne.b $61ba */
    if ((int16_t)r->d[6] < 0x50) goto L_006236;                      /* 0x0061B2 cmpi.w #$50, d6 ; 0x0061B6 blt.w $6236 */
L_0061BA:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 4u));              /* 0x0061BA move.w $4(a1), d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) != 0u) goto L_0061C8;          /* 0x0061BE btst.b #$0, $c(a2) ; 0x0061C4 bne.b $61c8 */
    r->d[0] = set_word(r->d[0], (uint16_t)-(int32_t)r->d[0]);        /* 0x0061C6 neg.w d0 */
L_0061C8:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, r->a[2] + 4u))); /* 0x0061C8 add.w $4(a2), d0 */
    wr16(m, r->a[3] + 4u, (uint16_t)r->d[0]);                        /* 0x0061CC move.w d0, $4(a3) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 8u));              /* 0x0061D0 move.w $8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, r->a[1] + 6u))); /* 0x0061D4 add.w $6(a1), d0 */
    wr16(m, r->a[3] + 8u, (uint16_t)r->d[0]);                        /* 0x0061D8 move.w d0, $8(a3) */
    push_long(m, r, r->a[3]);                                        /* 0x0061DC move.l a3, -(a7) */
    push_word(m, r, rd16(m, r->a[3] + 0x14u));                       /* 0x0061DE move.w $14(a3), -(a7) */
    CALL(sub_000C34, 0x000C34u, 0x0061E6u);                           /* 0x0061E2 jsr $c34.w */
    r->a[7] += 6u;                                                   /* 0x0061E6 addq.l #$6, a7 */
    r->d[2] = rd32(m, r->a[4] - 4u);                                 /* 0x0061E8 move.l -$4(a4), d2 */
    if (r->d[2] == 0u) goto L_0061F4;                                /* 0x0061EC beq.b $61f4 */
    r->a[4] = r->a[4] - 0x1Au;                                       /* 0x0061EE lea.l -$1a(a4), a4 */
    goto L_0061F8;                                                   /* 0x0061F2 bra.b $61f8 */
L_0061F4:
    r->a[4] = r->a[4] - 0x10u;                                       /* 0x0061F4 lea.l -$10(a4), a4 */
L_0061F8:
    CALL(Kk_00631A, 0x00631Au, 0x0061FCu);                           /* 0x0061F8 jsr $631a(pc) */
    wr8(m, r->a[2] + 2u, rd8(m, r->a[2] + 2u) & 0xFBu);              /* 0x0061FC bclr.b #$2, $2(a2) */
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0xFEu);              /* 0x006202 bclr.b #$0, $3(a2) */
    wr16(m, r->a[2] + 0x1Cu, rd16(m, r->a[2] + 0xBCu));              /* 0x006208 move.w $bc(a2), $1c(a2) */
    wr16(m, r->a[2] + 0x1Eu, rd16(m, r->a[2] + 0x20u));              /* 0x00620E move.w $20(a2), $1e(a2) */
    wr8(m, r->a[5] + 0x3C25u, 0xFFu);                                /* 0x006214 st.b $3c25(a5) */
    wr16(m, r->a[2] + 0x5Eu, 0u);                                    /* 0x006218 clr.w $5e(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x56u));           /* 0x00621C move.w $56(a3), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[3] + 0xCu));            /* 0x006220 move.w $c(a3), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[3] + 4u));              /* 0x006224 move.w $4(a3), d2 */
    CALL(Kk_0075CC, 0x0075CCu, 0x00622Cu);                           /* 0x006228 jsr $75cc.w */
    CALL(Kk_0076F0, 0x0076F0u, 0x006230u);                           /* 0x00622C jsr $76f0.w */
    r->a[0] = rd32(m, r->a[2] + 0x78u);                              /* 0x006230 movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                 /* 0x006234 jmp (a0) */
    return 0;
L_006236:
    if ((uint16_t)r->d[7] != 0u) goto L_006270;                      /* 0x006236 tst.w d7 ; 0x006238 bne.b $6270 */
    if (rd8(m, r->a[4] + 6u) != 1u) goto L_006270;                   /* 0x00623A cmpi.b #$1, $6(a4) ; 0x006240 bne.b $6270 */
    r->a[0] = r->a[4];                                               /* 0x006242 movea.l a4, a0 */
    push_long(m, r, r->a[1]);                                        /* 0x006244 movem.l a1, -(a7) */
    r->a[1] = rd32(m, r->a[2] + 0x6Cu);                              /* 0x006248 movea.l $6c(a2), a1 */
    CALL(Kk_03CF3E, 0x03CF3Eu, 0x006252u);                           /* 0x00624C jsr $3cf3e.l */
    r->a[1] = rd32(m, r->a[7]);                                      /* 0x006252 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    r->d[7] = 0xFFFFFFFFu;                                           /* 0x006256 moveq #$ff, d7 */
    if (rd8(m, r->a[5] + 0x139Au) != 0u) goto L_006270;              /* 0x006258 tst.b $139a(a5) ; 0x00625C bne.b $6270 */
    if ((int16_t)rd16(m, r->a[3] + 0x60u) >= 0) goto L_006270;       /* 0x00625E tst.w $60(a3) ; 0x006262 bpl.b $6270 */
    wr16(m, r->a[2] + 0x64u, 0x1Eu);                                 /* 0x006264 move.w #$1e, $64(a2) */
    wr8(m, r->a[5] + 0x139Au, 0xFFu);                                /* 0x00626A st.b $139a(a5) */
    r->d[6] = 0u;                                                    /* 0x00626E moveq #$0, d6 */
L_006270:
    if ((rd8(m, r->a[2] + 3u) & 1u) != 0u) goto L_0062E4;            /* 0x006270 btst.b #$0, $3(a2) ; 0x006276 bne.b $62e4 */
    if (rd8(m, r->a[4] + 6u) != 2u) goto L_0062E4;                   /* 0x006278 cmpi.b #$2, $6(a4) ; 0x00627E bne.b $62e4 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[2] + 0xCu)));  /* 0x006280 move.b $c(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));           /* 0x006284 andi.w #$1, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x006288 swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));           /* 0x00628A move.w $14(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 6u));           /* 0x00628E subq.w #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, r->a[2] + 0xB4u))); /* 0x006290 add.w $b4(a2), d0 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 0xB0u));           /* 0x006294 move.w $b0(a2), d2 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) != 0u) goto L_0062A2;          /* 0x006298 btst.b #$0, $c(a2) ; 0x00629E bne.b $62a2 */
    r->d[2] = set_word(r->d[2], (uint16_t)-(int32_t)r->d[2]);        /* 0x0062A0 neg.w d2 */
L_0062A2:
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + rd16(m, r->a[2] + 4u))); /* 0x0062A2 add.w $4(a2), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[2] + 0xB2u));           /* 0x0062A6 move.w $b2(a2), d3 */
    push_long(m, r, r->a[1]);                                        /* 0x0062AA movem.l a1, -(a7) */
    CALL(Kk_03D3EE, 0x03D3EEu, 0x0062B4u);                           /* 0x0062AE jsr $3d3ee.l */
    r->a[1] = rd32(m, r->a[7]);                                      /* 0x0062B4 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                                        /* 0x0062B8 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0xBEu));           /* 0x0062BC move.w $be(a2), d0 */
    CALL(Kk_007C16, 0x007C16u, 0x0062C6u);                           /* 0x0062C0 jsr $7c16.l */
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x0062C6 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) | 0x01u);              /* 0x0062CA bset.b #$0, $3(a2) */
    r->d[0] = set_word(r->d[0], 8u);                                 /* 0x0062D0 move.w #$8, d0 */
    CALL(sub_007C68, 0x007C68u, 0x0062D8u);                           /* 0x0062D4 jsr $7c68.w */
    r->d[0] = set_word(r->d[0], 5u);                                 /* 0x0062D8 move.w #$5, d0 */
    CALL(Kk_007C6E, 0x007C6Eu, 0x0062E0u);                           /* 0x0062DC jsr $7c6e.w */
    CALL(Kk_007BC2, 0x007BC2u, 0x0062E4u);                           /* 0x0062E0 jsr $7bc2.w */
L_0062E4:
    CALL(Kk_0062FC, 0x0062FCu, 0x0062E8u);                           /* 0x0062E4 jsr $62fc(pc) */
    CALL(Kk_007B8A, 0x007B8Au, 0x0062ECu);                           /* 0x0062E8 jsr $7b8a.w */
    push_long(m, r, r->a[3]);                                        /* 0x0062EC movem.l d6/a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    CALL(Kk_0066DE, 0x0066DEu, 0x0062F4u);                           /* 0x0062F0 jsr $66de(pc) */
L_0062F4:
    r->d[6] = rd32(m, r->a[7]);                                      /* 0x0062F4 movem.l (a7)+, d6/a1/a3 */
    r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    goto L_0061A8;                                                   /* 0x0062F8 bra.w $61a8 */
}
