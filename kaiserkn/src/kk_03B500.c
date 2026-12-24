/* ROM 0x03B500: AI handlers 0x03B500-0x03B6A1 (reached by bcs 0x03B4DA), ending in 0x02AA3C, 0x02AB66, 0x03A03E */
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

int Kk_03B500(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

    switch (r->pc) {
    case 0x03B692u: goto L_03B692;
    case 0x03B52Au: goto L_03B52A;   /* other entry of this span */
    case 0x03B55Eu: goto L_03B55E;   /* other entry of this span */
    case 0x03B572u: goto L_03B572;   /* other entry of this span */
    case 0x03B5BAu: goto L_03B5BA;   /* other entry of this span */
    case 0x03B620u: goto L_03B620;   /* other entry of this span */
    case 0x03B50Eu: goto L_03B50E;
    case 0x03B568u: goto L_03B568;
    case 0x03B5B8u: goto L_03B5B8;
    case 0x03B600u: goto L_03B600;
    case 0x03B61Eu: goto L_03B61E;
    case 0x03B678u: goto L_03B678;
    case 0x03B67Eu: goto L_03B67E;
    case 0x03B682u: goto L_03B682;
    default: goto L_03B500;
    }

L_03B500:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 6u));             /* 0x03B500 andi.w #$6, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x03B4F8u + (uint32_t)(int16_t)r->d[0])); /* 0x03B504 move.w $3b4f8(pc, d0.w), d0 */
    push_long(m, r, 0x03B50Eu);                                        /* 0x03B508 jsr $2a998.l */
    r->pc = 0x02A998u;
    if (Kk_02A998(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03B50E:
    if ((r->sr & 4u) != 0u) return leave(r, 0x03A03Eu);                /* 0x03B50E beq.w $3a03e */
    if ((r->d[6] & 0x4000000u) != 0u) return leave(r, 0x03A03Eu);      /* 0x03B512 btst.b #$1a, d6; 0x03B516 bne.w $3a03e */
    push_long(m, r, 0x03B51Eu);                                        /* 0x03B51A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    borrow = (uint16_t)r->d[0] < 0x8000u;                              /* 0x03B51E subi.w #$8000, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x8000u));
    if (borrow) return leave(r, 0x03A65Au);                            /* 0x03B522 bcs.w $3a65a */
    return leave(r, 0x03A5CCu);                                        /* 0x03B526 bra.w $3a5cc */
L_03B52A:
    push_long(m, r, 0x03B52Eu);                                        /* 0x03B52A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    borrow = (uint16_t)r->d[0] < 0x2AAAu;                              /* 0x03B52E subi.w #$2aaa, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x2AAAu));
    if (!borrow) {                                                     /* 0x03B532 bcs.w $3b548 */
        borrow = (uint16_t)r->d[0] < 0xAAAAu;                          /* 0x03B536 subi.w #$aaaa, d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0xAAAAu));
        if (borrow) goto L_03B552;                                     /* 0x03B53A bcs.w $3b552 */
        borrow = (uint16_t)r->d[0] < 0x2492u;                          /* 0x03B53E subi.w #$2492, d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x2492u));
        if (borrow) return leave(r, 0x03B4EAu);                        /* 0x03B542 bcs.b $3b4ea */
        return leave(r, 0x03A694u);                                    /* 0x03B544 bra.w $3a694 */
    }
    r->d[0] = set_word(r->d[0], 6u);                                   /* 0x03B548 move.w #$6, d0 */
    return leave(r, 0x02AA3Cu);                                        /* 0x03B54C jmp $2aa3c.l */
L_03B552:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xCu));           /* 0x03B552 andi.w #$c, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 4u));             /* 0x03B556 addq.w #$4, d0 */
    return leave(r, 0x02AB66u);                                        /* 0x03B558 jmp $2ab66.l */
L_03B55E:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03B55E clr.w $58(a2) */
    push_long(m, r, 0x03B568u);                                        /* 0x03B562 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03B568:
    if ((r->d[6] & 0x80000000u) == 0u) return leave(r, 0x03A03Eu);     /* 0x03B568 btst.b #$1f, d6; 0x03B56C beq.w $3a03e */
    goto L_03B55E;                                                     /* 0x03B570 bra.b $3b55e */
L_03B572:
    push_long(m, r, 0x03B578u);                                        /* 0x03B572 jsr $39fc8.l */
    if (Kk_039FC8(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_03B692;                        /* 0x03B578 beq.w $3b692 */
    push_long(m, r, 0x03B580u);                                        /* 0x03B57C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] < 0x4924u) return leave(r, 0x03A694u);       /* 0x03B580 cmpi.w #$4924, d0; 0x03B584 bcs.w $3a694 */
    if ((uint16_t)r->d[0] < 0x4924u) return leave(r, 0x03A684u);       /* 0x03B588 cmpi.w #$4924, d0; 0x03B58C bcs.w $3a684 */
    push_long(m, r, 0x03B594u);                                        /* 0x03B590 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] < 0x5555u) return leave(r, 0x03A62Au);       /* 0x03B594 cmpi.w #$5555, d0; 0x03B598 bcs.w $3a62a */
L_03B59C:
    if (rd16(m, r->a[3] + 0x5Cu) != 0xEu) return leave(r, 0x03A03Eu);  /* 0x03B59C cmpi.w #$e, $5c(a3); 0x03B5A2 bne.w $3a03e */
    if ((uint16_t)r->d[2] <= 0x88u) return leave(r, 0x03A5CCu);        /* 0x03B5A6 cmpi.w #$88, d2; 0x03B5AA bls.w $3a5cc */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03B5AE clr.w $58(a2) */
    push_long(m, r, 0x03B5B8u);                                        /* 0x03B5B2 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03B5B8:
    goto L_03B59C;                                                     /* 0x03B5B8 bra.b $3b59c */
L_03B5BA:
    push_long(m, r, 0x03B5C0u);                                        /* 0x03B5BA jsr $39fc8.l */
    if (Kk_039FC8(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_03B692;                        /* 0x03B5C0 beq.w $3b692 */
    push_long(m, r, 0x03B5C8u);                                        /* 0x03B5C4 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] < 0x4924u) return leave(r, 0x03A694u);       /* 0x03B5C8 cmpi.w #$4924, d0; 0x03B5CC bcs.w $3a694 */
    if ((uint16_t)r->d[0] < 0x4924u) return leave(r, 0x03A684u);       /* 0x03B5D0 cmpi.w #$4924, d0; 0x03B5D4 bcs.w $3a684 */
    push_long(m, r, 0x03B5DCu);                                        /* 0x03B5D8 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] < 0x9249u) goto L_03B602;                    /* 0x03B5DC cmpi.w #$9249, d0; 0x03B5E0 bcs.w $3b602 */
L_03B5E4:
    if (rd16(m, r->a[3] + 0x5Cu) != 0xEu) return leave(r, 0x03A03Eu);  /* 0x03B5E4 cmpi.w #$e, $5c(a3); 0x03B5EA bne.w $3a03e */
    if ((uint16_t)r->d[2] <= 0x88u) return leave(r, 0x03A5CCu);        /* 0x03B5EE cmpi.w #$88, d2; 0x03B5F2 bls.w $3a5cc */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03B5F6 clr.w $58(a2) */
    push_long(m, r, 0x03B600u);                                        /* 0x03B5FA jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03B600:
    goto L_03B5E4;                                                     /* 0x03B600 bra.b $3b5e4 */
L_03B602:
    if (rd16(m, r->a[3] + 0x5Cu) != 0xEu) return leave(r, 0x03A03Eu);  /* 0x03B602 cmpi.w #$e, $5c(a3); 0x03B608 bne.w $3a03e */
    if ((uint16_t)r->d[2] <= 0xB0u) return leave(r, 0x03A636u);        /* 0x03B60C cmpi.w #$b0, d2; 0x03B610 bls.w $3a636 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03B614 clr.w $58(a2) */
    push_long(m, r, 0x03B61Eu);                                        /* 0x03B618 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03B61E:
    goto L_03B602;                                                     /* 0x03B61E bra.b $3b602 */
L_03B620:
    push_long(m, r, 0x03B626u);                                        /* 0x03B620 jsr $39fc8.l */
    if (Kk_039FC8(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_03B692;                        /* 0x03B626 beq.w $3b692 */
L_03B62A:
    push_long(m, r, 0x03B62Eu);                                        /* 0x03B62A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] < 0x4924u) return leave(r, 0x03A694u);       /* 0x03B62E cmpi.w #$4924, d0; 0x03B632 bcs.w $3a694 */
    if ((uint16_t)r->d[0] < 0x4924u) return leave(r, 0x03A684u);       /* 0x03B636 cmpi.w #$4924, d0; 0x03B63A bcs.w $3a684 */
    if (rd16(m, r->a[3] + 0x5Cu) != 0xFu) return leave(r, 0x03A03Eu);  /* 0x03B63E cmpi.w #$f, $5c(a3); 0x03B644 bne.w $3a03e */
    if ((uint16_t)r->d[1] <= 0xA2u) {                                  /* 0x03B648 cmpi.w #$a2, d1; 0x03B64C bhi.b $3b65a */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x54u));         /* 0x03B64E move.w $54(a3), d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));         /* 0x03B652 andi.w #$3, d0 */
        if ((uint16_t)r->d[0] != 0u) goto L_03B67A;                    /* 0x03B656 bne.w $3b67a */
    }
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x16u));             /* 0x03B65A move.w $16(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0xECu));          /* 0x03B65E addi.w #$ec, d0 */
    if ((uint16_t)r->d[0] == rd16(m, r->a[3] + 0x18u)) goto L_03B67A;  /* 0x03B662 cmp.w $18(a3), d0; 0x03B666 beq.b $3b67a */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03B668 clr.w $58(a2) */
    push_long(m, r, 0x03B672u);                                        /* 0x03B66C jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x03B678u);                                        /* 0x03B672 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03B678:
    goto L_03B62A;                                                     /* 0x03B678 bra.b $3b62a */
L_03B67A:
    push_long(m, r, 0x03B67Eu);                                        /* 0x03B67A jsr $3a684(pc) */
    return leave(r, 0x03A684u);
L_03B67E:
    push_long(m, r, 0x03B682u);                                        /* 0x03B67E jsr $3a684(pc) */
    return leave(r, 0x03A684u);
L_03B682:
    push_long(m, r, 0x03B686u);                                        /* 0x03B682 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] < 0x6DB6u) return leave(r, 0x03A65Au);       /* 0x03B686 cmpi.w #$6db6, d0; 0x03B68A bcs.w $3a65a */
    return leave(r, 0x03A5CCu);                                        /* 0x03B68E bra.w $3a5cc */
L_03B692:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));           /* 0x03B692 move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x03B696 add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x03B6A2u + (uint32_t)(int16_t)r->d[0])); /* 0x03B698 move.w $3b6a2(pc, d0.w), $11e(a2) */
    return leave(r, 0x03A03Eu);                                        /* 0x03B69E bra.w $3a03e */
}
