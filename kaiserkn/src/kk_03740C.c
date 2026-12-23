/* ROM 0x03740C: AI close-range wait/punish loop; exits to 0x0367D6 (D6>=0), 0x03756A (A3+0x5C==6), or 0x03798C (A3+0x5C==11), calls Kk_02A770 + clears A2+0x58 + yields via 0x02A8A2 (A3+0x3C>=0, D2.w>0x48, or D3.w>0x58), or sets D0.w=0x0A and yields via 0x02A96A->0x02A8A2. */
#include "kk_auto.h"

static int entry_03740C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t state;

    if ((int32_t)r->d[6] >= 0) {                                   /* 0x03740C..0x03740E tst.l d6 ; bpl.w $367d6 */
        { r->pc = 0x0367D6u; return 0; }                                                  /* exits to 0x0367D6 (stack untouched) */
    }
    state = rd16(m, a3 + 0x5Cu);
    if (state == 0x0006u) {                                        /* 0x037412..0x037418 cmpi.w #$6,$5c(a3) ; beq.w $3756a */
        { r->pc = 0x03756Au; return 0; }                                                  /* exits to 0x03756A (stack untouched) */
    }
    if (state == 0x000Bu) {                                        /* 0x03741C..0x037422 cmpi.w #$b,$5c(a3) ; beq.w $3798c */
        { r->pc = 0x03798Cu; return 0; }                                                  /* exits to 0x03798C (stack untouched) */
    }
    if ((int32_t)rd32(m, a3 + 0x3Cu) >= 0) {                       /* 0x037426..0x03742A tst.l $3c(a3) ; bmi.b $3743e */
        push_long(m, r, 0x00037432u);                              /* 0x03742C jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) {
            return -1;
        }
        wr16(m, a2 + 0x58u, 0u);                                   /* 0x037432 clr.w $58(a2) */
        push_long(m, r, 0x0003743Cu);                              /* 0x037436 jsr $2a8a2.l */
        { r->pc = 0x02A8A2u; return 0; }                                                  /* exits at 0x02A8A2 (task yield) */
    }

    /* 0x03743E..0x037454 re-checks D6 >= 0 and A3+0x5C == 6/11 (unchanged since no yield occurred) */
    if ((uint16_t)r->d[2] > 0x0048u ||                             /* 0x037458..0x03745C cmpi.w #$48,d2 ; bls.b $37470 */
        (int16_t)r->d[3] > 0x0058) {                               /* 0x037470..0x037474 cmpi.w #$58,d3 ; bgt.b $3745e */
        push_long(m, r, 0x00037464u);                              /* 0x03745E jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) {
            return -1;
        }
        wr16(m, a2 + 0x58u, 0u);                                   /* 0x037464 clr.w $58(a2) */
        push_long(m, r, 0x0003746Eu);                              /* 0x037468 jsr $2a8a2.l */
        { r->pc = 0x02A8A2u; return 0; }                                                  /* exits at 0x02A8A2 (task yield) */
    }

    r->d[0] = set_word(r->d[0], 0x000Au);                          /* 0x037476 move.w #$a,d0 */
    push_long(m, r, 0x00037480u);                                  /* 0x03747A jsr $2a96a.l */
    /* ROM 0x02A96A: store D0.w to A2+0x58, set D1=7, and call 0x02A8A2 (task yield). */
    wr16(m, a2 + 0x58u, (uint16_t)r->d[0]);                        /* 0x02A96A move.w d0,$58(a2) */
    r->d[1] = 0x00000007u;                                         /* 0x02A96E..0x02A970 moveq #$8,d1 ; subq.w #$1,d1 */
    push_long(m, r, 0x0002A97Au);                                  /* 0x02A976 jsr $2a8a2(pc) */
    { r->pc = 0x02A8A2u; return 0; }                                                      /* exits at 0x02A8A2 (task yield) */
}

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03740C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03743Cu: goto L_03743C;
    case 0x03746Eu: goto L_03746E;
    case 0x037480u: goto L_037480;
    case 0x037484u: goto L_037484;   /* other entry of this span */
    case 0x0374B4u: goto L_0374B4;
    case 0x000374B6u: goto L_0374B6;
    case 0x0374E6u: goto L_0374E6;
    case 0x0374F8u: goto L_0374F8;
    default: return entry_03740C(m, r);
    }

L_03740C:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0367D6u);             /* 0x03740C tst.l d6; 0x03740E bpl.w $367d6 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x03756Au);    /* 0x037412 cmpi.w #$6, $5c(a3); 0x037418 beq.w $3756a */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x03798Cu);  /* 0x03741C cmpi.w #$b, $5c(a3); 0x037422 beq.w $3798c */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) < 0) goto L_03743E;          /* 0x037426 tst.l $3c(a3); 0x03742A bmi.b $3743e */
    push_long(m, r, 0x037432u);                                        /* 0x03742C jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x037432 clr.w $58(a2) */
    push_long(m, r, 0x03743Cu);                                        /* 0x037436 jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_03743C:
    goto L_03740C;                                                     /* 0x03743C bra.b $3740c */
L_03743E:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0367D6u);             /* 0x03743E tst.l d6; 0x037440 bpl.w $367d6 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x03756Au);    /* 0x037444 cmpi.w #$6, $5c(a3); 0x03744A beq.w $3756a */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x03798Cu);  /* 0x03744E cmpi.w #$b, $5c(a3); 0x037454 beq.w $3798c */
    if ((uint16_t)r->d[2] <= 0x48u) goto L_037470;                     /* 0x037458 cmpi.w #$48, d2; 0x03745C bls.b $37470 */
L_03745E:
    push_long(m, r, 0x037464u);                                        /* 0x03745E jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x037464 clr.w $58(a2) */
    push_long(m, r, 0x03746Eu);                                        /* 0x037468 jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_03746E:
    goto L_03743E;                                                     /* 0x03746E bra.b $3743e */
L_037470:
    if ((int16_t)r->d[3] > 0x58) goto L_03745E;                        /* 0x037470 cmpi.w #$58, d3; 0x037474 bgt.b $3745e */
    r->d[0] = set_word(r->d[0], 0xAu);                                 /* 0x037476 move.w #$a, d0 */
    push_long(m, r, 0x037480u);                                        /* 0x03747A jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_037480:
    return leave(r, 0x0367D6u);                                        /* 0x037480 bra.w $367d6 */
L_037484:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0367D6u);             /* 0x037484 tst.l d6; 0x037486 bpl.w $367d6 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x03756Au);    /* 0x03748A cmpi.w #$6, $5c(a3); 0x037490 beq.w $3756a */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x03798Cu);  /* 0x037494 cmpi.w #$b, $5c(a3); 0x03749A beq.w $3798c */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) < 0) return leave(r, 0x0374B6u); /* 0x03749E tst.l $3c(a3); 0x0374A2 bmi.b $374b6 */
    push_long(m, r, 0x0374AAu);                                        /* 0x0374A4 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0374AA clr.w $58(a2) */
    push_long(m, r, 0x0374B4u);                                        /* 0x0374AE jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_0374B4:
    goto L_037484;                                                     /* 0x0374B4 bra.b $37484 */
L_0374B6:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0367D6u);             /* 0x0374B6 tst.l d6; 0x0374B8 bpl.w $367d6 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x03756Au);    /* 0x0374BC cmpi.w #$6, $5c(a3); 0x0374C2 beq.w $3756a */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x03798Cu);  /* 0x0374C6 cmpi.w #$b, $5c(a3); 0x0374CC beq.w $3798c */
    if ((uint16_t)r->d[2] <= 0x50u) goto L_0374E8;                     /* 0x0374D0 cmpi.w #$50, d2; 0x0374D4 bls.b $374e8 */
L_0374D6:
    push_long(m, r, 0x0374DCu);                                        /* 0x0374D6 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0374DC clr.w $58(a2) */
    push_long(m, r, 0x0374E6u);                                        /* 0x0374E0 jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_0374E6:
    goto L_0374B6;                                                     /* 0x0374E6 bra.b $374b6 */
L_0374E8:
    if ((int16_t)r->d[3] > 0x58) goto L_0374D6;                        /* 0x0374E8 cmpi.w #$58, d3; 0x0374EC bgt.b $374d6 */
    r->d[0] = set_word(r->d[0], 0x18u);                                /* 0x0374EE move.w #$18, d0 */
    push_long(m, r, 0x0374F8u);                                        /* 0x0374F2 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_0374F8:
    return leave(r, 0x0367D6u);                                        /* 0x0374F8 bra.w $367d6 */
}
