/* ROM 0x03877E: AI handlers 0x03877E-0x038889 (targets of the weight table 0x038642), ending in 0x037B98, 0x03895C, 0x038CE4 */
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

int Kk_03877E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x038812u: goto L_038812;   /* other entry of this span */
    case 0x0387DEu: goto L_0387DE;
    case 0x038800u: goto L_038800;
    case 0x03880Eu: goto L_03880E;
    case 0x038842u: goto L_038842;
    case 0x038874u: goto L_038874;
    case 0x038886u: goto L_038886;
    default: goto L_03877E;
    }

L_03877E:
    r->d[0] = 4u;                                                      /* 0x03877E moveq #$4, d0 */
    if ((uint16_t)r->d[2] > 0x90u) {                                   /* 0x038780 cmpi.w #$90, d2; 0x038784 bls.b $3878a */
        r->d[0] = 5u;                                                  /* 0x038786 moveq #$5, d0 */
        goto L_038794;                                                 /* 0x038788 bra.b $38794 */
    }
    if ((uint16_t)r->d[2] > 0x70u) goto L_0387E0;                      /* 0x03878A cmpi.w #$70, d2; 0x03878E bhi.b $387e0 */
    r->d[0] = 6u;                                                      /* 0x038790 moveq #$6, d0 */
    goto L_0387E0;                                                     /* 0x038792 bra.b $387e0 */
L_038794:
    if ((int16_t)r->d[3] > 0x48) goto L_0387E0;                        /* 0x038794 cmpi.w #$48, d3; 0x038798 bgt.b $387e0 */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) >= 0) goto L_0387E0;         /* 0x03879A tst.l $3c(a3); 0x03879E bpl.b $387e0 */
L_0387A0:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x037B98u);             /* 0x0387A0 tst.l d6; 0x0387A2 bpl.w $37b98 */
    if ((uint16_t)r->d[2] > 0x58u) {                                   /* 0x0387A6 cmpi.w #$58, d2; 0x0387AA bls.b $387ce */
        if ((uint16_t)r->d[2] < 0x7Eu) {                               /* 0x0387AC cmpi.w #$7e, d2; 0x0387B0 bcc.b $387ce */
            if ((int16_t)r->d[3] <= 0x18) goto L_038804;               /* 0x0387B2 cmpi.w #$18, d3; 0x0387B6 ble.w $38804 */
            if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x03895Cu); /* 0x0387BA cmpi.w #$6, $5c(a3); 0x0387C0 beq.w $3895c */
            if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x038CE4u); /* 0x0387C4 cmpi.w #$b, $5c(a3); 0x0387CA beq.w $38ce4 */
        }
    }
    push_long(m, r, 0x0387D4u);                                        /* 0x0387CE jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0387D4 clr.w $58(a2) */
    push_long(m, r, 0x0387DEu);                                        /* 0x0387D8 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0387DE:
    goto L_0387A0;                                                     /* 0x0387DE bra.b $387a0 */
L_0387E0:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x0387E0 swap d0 */
    r->d[0] = set_word(r->d[0], 0x22u);                                /* 0x0387E2 move.w #$22, d0 */
    r->d[1] = r->d[0];                                                 /* 0x0387E6 move.l d0, d1 */
    push_long(m, r, 0x0387ECu);                                        /* 0x0387E8 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = r->d[0] & 1u;                                            /* 0x0387EC andi.l #$1, d0 */
    r->d[0] = r->d[0] | r->d[1];                                       /* 0x0387F2 or.l d1, d0 */
    r->d[1] = 0x880054u;                                               /* 0x0387F4 move.l #$880054, d1 */
    push_long(m, r, 0x038800u);                                        /* 0x0387FA jsr $2aa50.l */
    r->pc = 0x02AA50u;
    if (Kk_02AA50(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038800:
    return leave(r, 0x037B98u);                                        /* 0x038800 bra.w $37b98 */
L_038804:
    r->d[0] = set_word(r->d[0], 0x1Du);                                /* 0x038804 move.w #$1d, d0 */
    push_long(m, r, 0x03880Eu);                                        /* 0x038808 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03880E:
    return leave(r, 0x037B98u);                                        /* 0x03880E bra.w $37b98 */
L_038812:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x037B98u);             /* 0x038812 tst.l d6; 0x038814 bpl.w $37b98 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x03895Cu);    /* 0x038818 cmpi.w #$6, $5c(a3); 0x03881E beq.w $3895c */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x038CE4u);  /* 0x038822 cmpi.w #$b, $5c(a3); 0x038828 beq.w $38ce4 */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) < 0) goto L_038844;          /* 0x03882C tst.l $3c(a3); 0x038830 bmi.b $38844 */
    push_long(m, r, 0x038838u);                                        /* 0x038832 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x038838 clr.w $58(a2) */
    push_long(m, r, 0x038842u);                                        /* 0x03883C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_038842:
    goto L_038812;                                                     /* 0x038842 bra.b $38812 */
L_038844:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x037B98u);             /* 0x038844 tst.l d6; 0x038846 bpl.w $37b98 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x03895Cu);    /* 0x03884A cmpi.w #$6, $5c(a3); 0x038850 beq.w $3895c */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x038CE4u);  /* 0x038854 cmpi.w #$b, $5c(a3); 0x03885A beq.w $38ce4 */
    if ((uint16_t)r->d[2] <= 0x48u) goto L_038876;                     /* 0x03885E cmpi.w #$48, d2; 0x038862 bls.b $38876 */
L_038864:
    push_long(m, r, 0x03886Au);                                        /* 0x038864 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03886A clr.w $58(a2) */
    push_long(m, r, 0x038874u);                                        /* 0x03886E jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_038874:
    goto L_038844;                                                     /* 0x038874 bra.b $38844 */
L_038876:
    if ((int16_t)r->d[3] > 0x58) goto L_038864;                        /* 0x038876 cmpi.w #$58, d3; 0x03887A bgt.b $38864 */
    r->d[0] = set_word(r->d[0], 0xAu);                                 /* 0x03887C move.w #$a, d0 */
    push_long(m, r, 0x038886u);                                        /* 0x038880 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038886:
    return leave(r, 0x037B98u);                                        /* 0x038886 bra.w $37b98 */
}
