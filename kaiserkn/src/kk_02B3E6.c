/* ROM 0x02B3E6: CPU fighter reaction selector: pick action code D1 (D0=0) from opponent A3 state and distance D2.w, else continue at 0x02B568. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* tail jump into another routine, whose rts goes back to our caller */
static int tail(const f3mem_t *m, f3regs_t *r, int (*fn)(const f3mem_t *, f3regs_t *), uint32_t target)
{
    uint32_t ret = rd32(m, r->a[7]);
    r->pc = target;
    if (fn(m, r) < 0) return -1;
    r->pc = ret;
    return 0;
}

int Kk_02B3E6(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[2] + 0x11Eu) != 0u) { return tail(m, r, Kk_02B568, 0x02B568u); } /* 0x02B3E6 tst.w $11e(a2) ; 0x02B3EA bne.w $2b568 */
    if ((r->d[7] & 0x20000000u) != 0u) goto L_02B41A;                /* 0x02B3EE btst.b #$1d, d7 ; 0x02B3F2 bne.b $2b41a */
    if ((uint16_t)r->d[2] > 0xA8u) goto L_02B41A;                    /* 0x02B3F4 cmpi.w #$a8, d2 ; 0x02B3F8 bhi.b $2b41a */
    if ((uint16_t)r->d[2] < 0x40u) goto L_02B41A;                    /* 0x02B3FA cmpi.w #$40, d2 ; 0x02B3FE bcs.b $2b41a */
    if (rd16(m, r->a[3] + 0x5Cu) != 1u) goto L_02B41A;               /* 0x02B400 cmpi.w #$1, $5c(a3) ; 0x02B406 bne.w $2b41a */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_02B41A; /* 0x02B40A tst.b ([$2c, a3], $1) ; 0x02B412 bmi.b $2b41a */
    r->d[1] = 0u;                                                    /* 0x02B414 moveq #$0, d1 */
    r->d[0] = 0u;                                                    /* 0x02B416 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02B418 rts */
    r->a[7] += 4u;
    return 0;
L_02B41A:
    if (rd16(m, r->a[3] + 0x5Cu) != 6u) goto L_02B428;               /* 0x02B41A cmpi.w #$6, $5c(a3) ; 0x02B420 bne.b $2b428 */
    r->d[1] = 0xFFFFFFF7u;                                           /* 0x02B422 moveq #$f7, d1 */
    r->d[0] = 0u;                                                    /* 0x02B424 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02B426 rts */
    r->a[7] += 4u;
    return 0;
L_02B428:
    if (rd16(m, r->a[3] + 0x5Cu) != 7u) goto L_02B436;               /* 0x02B428 cmpi.w #$7, $5c(a3) ; 0x02B42E bne.b $2b436 */
    r->d[1] = 0xFFFFFFF7u;                                           /* 0x02B430 moveq #$f7, d1 */
    r->d[0] = 0u;                                                    /* 0x02B432 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02B434 rts */
    r->a[7] += 4u;
    return 0;
L_02B436:
    if (rd16(m, r->a[3] + 0x5Cu) != 8u) goto L_02B444;               /* 0x02B436 cmpi.w #$8, $5c(a3) ; 0x02B43C bne.b $2b444 */
    r->d[1] = 0xFFFFFFF7u;                                           /* 0x02B43E moveq #$f7, d1 */
    r->d[0] = 0u;                                                    /* 0x02B440 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02B442 rts */
    r->a[7] += 4u;
    return 0;
L_02B444:
    if ((uint16_t)r->d[2] > 0xA0u) goto L_02B458;                    /* 0x02B444 cmpi.w #$a0, d2 ; 0x02B448 bhi.b $2b458 */
    if (rd16(m, r->a[3] + 0x5Cu) != 3u) goto L_02B458;               /* 0x02B44A cmpi.w #$3, $5c(a3) ; 0x02B450 bne.b $2b458 */
    r->d[1] = 0xFFFFFFFCu;                                           /* 0x02B452 moveq #$fc, d1 */
    r->d[0] = 0u;                                                    /* 0x02B454 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02B456 rts */
    r->a[7] += 4u;
    return 0;
L_02B458:
    if ((uint16_t)r->d[2] > 0xA0u) goto L_02B47A;                    /* 0x02B458 cmpi.w #$a0, d2 ; 0x02B45C bhi.b $2b47a */
    if ((r->d[6] & 0x20000000u) == 0u) goto L_02B47A;                /* 0x02B45E btst.b #$1d, d6 ; 0x02B462 beq.b $2b47a */
    if ((int16_t)rd16(m, r->a[3] + 0x58u) < 0x1C) goto L_02B47A;     /* 0x02B464 cmpi.w #$1c, $58(a3) ; 0x02B46A blt.b $2b47a */
    if ((int16_t)rd16(m, r->a[3] + 0x58u) > 0x1F) goto L_02B47A;     /* 0x02B46C cmpi.w #$1f, $58(a3) ; 0x02B472 bgt.b $2b47a */
    r->d[1] = 0xFFFFFFFBu;                                           /* 0x02B474 moveq #$fb, d1 */
    r->d[0] = 0u;                                                    /* 0x02B476 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02B478 rts */
    r->a[7] += 4u;
    return 0;
L_02B47A:
    if (rd16(m, r->a[3] + 0x5Cu) != 4u) goto L_02B488;               /* 0x02B47A cmpi.w #$4, $5c(a3) ; 0x02B480 bne.b $2b488 */
    r->d[1] = 0xFFFFFFFAu;                                           /* 0x02B482 moveq #$fa, d1 */
    r->d[0] = 0u;                                                    /* 0x02B484 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02B486 rts */
    r->a[7] += 4u;
    return 0;
L_02B488:
    if (rd16(m, r->a[3] + 0x5Cu) != 9u) goto L_02B4A2;               /* 0x02B488 cmpi.w #$9, $5c(a3) ; 0x02B48E bne.b $2b4a2 */
    if ((uint16_t)r->d[2] > 0xC8u) goto L_02B4A2;                    /* 0x02B490 cmpi.w #$c8, d2 ; 0x02B494 bhi.b $2b4a2 */
    if ((uint16_t)r->d[2] < 0x50u) goto L_02B4A2;                    /* 0x02B496 cmpi.w #$50, d2 ; 0x02B49A bcs.b $2b4a2 */
    r->d[1] = 0xFFFFFFF6u;                                           /* 0x02B49C moveq #$f6, d1 */
    r->d[0] = 0u;                                                    /* 0x02B49E moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02B4A0 rts */
    r->a[7] += 4u;
    return 0;
L_02B4A2:
    if (rd16(m, r->a[3] + 0x5Cu) != 0xAu) goto L_02B4BC;             /* 0x02B4A2 cmpi.w #$a, $5c(a3) ; 0x02B4A8 bne.b $2b4bc */
    if ((uint16_t)r->d[2] > 0x9Cu) goto L_02B4BC;                    /* 0x02B4AA cmpi.w #$9c, d2 ; 0x02B4AE bhi.b $2b4bc */
    if ((uint16_t)r->d[2] < 0x46u) goto L_02B4BC;                    /* 0x02B4B0 cmpi.w #$46, d2 ; 0x02B4B4 bcs.b $2b4bc */
    r->d[1] = 0xFFFFFFF5u;                                           /* 0x02B4B6 moveq #$f5, d1 */
    r->d[0] = 0u;                                                    /* 0x02B4B8 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02B4BA rts */
    r->a[7] += 4u;
    return 0;
L_02B4BC:
    if (rd16(m, r->a[3] + 0x5Cu) != 0xCu) goto L_02B4D6;             /* 0x02B4BC cmpi.w #$c, $5c(a3) ; 0x02B4C2 bne.b $2b4d6 */
    if ((uint16_t)r->d[2] > 0xC8u) goto L_02B4D6;                    /* 0x02B4C4 cmpi.w #$c8, d2 ; 0x02B4C8 bhi.b $2b4d6 */
    if ((uint16_t)r->d[2] < 0x50u) goto L_02B4D6;                    /* 0x02B4CA cmpi.w #$50, d2 ; 0x02B4CE bcs.b $2b4d6 */
    r->d[1] = 0xFFFFFFF6u;                                           /* 0x02B4D0 moveq #$f6, d1 */
    r->d[0] = 0u;                                                    /* 0x02B4D2 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02B4D4 rts */
    r->a[7] += 4u;
    return 0;
L_02B4D6:
    if ((uint16_t)r->d[2] > 0x80u) goto L_02B4EC;                    /* 0x02B4D6 cmpi.w #$80, d2 ; 0x02B4DA bhi.b $2b4ec */
    if (rd16(m, r->a[3] + 0x5Cu) != 0xDu) goto L_02B4EC;             /* 0x02B4DC cmpi.w #$d, $5c(a3) ; 0x02B4E2 bne.b $2b4ec */
    r->d[1] = set_word(r->d[1], 0xFFF2u);                            /* 0x02B4E4 move.w #$fff2, d1 */
    r->d[0] = 0u;                                                    /* 0x02B4E8 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02B4EA rts */
    r->a[7] += 4u;
    return 0;
L_02B4EC:
    if ((int16_t)r->d[2] < 0) goto L_02B4FE;                         /* 0x02B4EC tst.w d2 ; 0x02B4EE bmi.b $2b4fe */
    if ((uint16_t)r->d[2] > 0x44u) goto L_02B4FE;                    /* 0x02B4F0 cmpi.w #$44, d2 ; 0x02B4F4 bhi.b $2b4fe */
    r->d[1] = set_word(r->d[1], 0xFFF4u);                            /* 0x02B4F6 move.w #$fff4, d1 */
    r->d[0] = 0u;                                                    /* 0x02B4FA moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02B4FC rts */
    r->a[7] += 4u;
    return 0;
L_02B4FE:
    if ((int32_t)r->d[6] < 0) goto L_02B51C;                         /* 0x02B4FE tst.l d6 ; 0x02B500 bmi.b $2b51c */
    if ((uint16_t)r->d[2] < 0x50u) goto L_02B51C;                    /* 0x02B502 cmpi.w #$50, d2 ; 0x02B506 bcs.b $2b51c */
    if ((uint16_t)r->d[2] > 0xB0u) goto L_02B51C;                    /* 0x02B508 cmpi.w #$b0, d2 ; 0x02B50C bhi.b $2b51c */
    if ((r->d[6] & 0x20000000u) == 0u) goto L_02B51C;                /* 0x02B50E btst.b #$1d, d6 ; 0x02B512 beq.b $2b51c */
    r->d[1] = set_word(r->d[1], 0xFFF3u);                            /* 0x02B514 move.w #$fff3, d1 */
    r->d[0] = 0u;                                                    /* 0x02B518 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02B51A rts */
    r->a[7] += 4u;
    return 0;
L_02B51C:
    if (rd16(m, r->a[3] + 0x5Cu) != 0xFu) goto L_02B532;             /* 0x02B51C cmpi.w #$f, $5c(a3) ; 0x02B522 bne.b $2b532 */
    if ((uint16_t)r->d[2] > 0xA0u) goto L_02B532;                    /* 0x02B524 cmpi.w #$a0, d2 ; 0x02B528 bhi.b $2b532 */
    r->d[1] = set_word(r->d[1], 0xFFF1u);                            /* 0x02B52A move.w #$fff1, d1 */
    r->d[0] = 0u;                                                    /* 0x02B52E moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02B530 rts */
    r->a[7] += 4u;
    return 0;
L_02B532:
    if (rd16(m, r->a[3] + 0x5Au) != 1u) goto L_02B546;               /* 0x02B532 cmpi.w #$1, $5a(a3) ; 0x02B538 bne.b $2b546 */
    if ((uint16_t)r->d[2] > 0x72u) goto L_02B546;                    /* 0x02B53A cmpi.w #$72, d2 ; 0x02B53E bhi.b $2b546 */
    r->d[1] = 0xFFFFFFF8u;                                           /* 0x02B540 moveq #$f8, d1 */
    r->d[0] = 0u;                                                    /* 0x02B542 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02B544 rts */
    r->a[7] += 4u;
    return 0;
L_02B546:
    if (rd16(m, r->a[3] + 0x5Cu) != 2u) goto L_02B55A;               /* 0x02B546 cmpi.w #$2, $5c(a3) ; 0x02B54C bne.b $2b55a */
    if ((uint16_t)r->d[2] > 0xA0u) goto L_02B55A;                    /* 0x02B54E cmpi.w #$a0, d2 ; 0x02B552 bhi.b $2b55a */
    r->d[1] = 0xFFFFFFFEu;                                           /* 0x02B554 moveq #$fe, d1 */
    r->d[0] = 0u;                                                    /* 0x02B556 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02B558 rts */
    r->a[7] += 4u;
    return 0;
L_02B55A:
    if (rd16(m, r->a[3] + 0x5Cu) != 5u) { return tail(m, r, Kk_02B568, 0x02B568u); } /* 0x02B55A cmpi.w #$5, $5c(a3) ; 0x02B560 bne.b $2b568 */
    r->d[1] = 0xFFFFFFF9u;                                           /* 0x02B562 moveq #$f9, d1 */
    r->d[0] = 0u;                                                    /* 0x02B564 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02B566 rts */
    r->a[7] += 4u;
    return 0;
}
