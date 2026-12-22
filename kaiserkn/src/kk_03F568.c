/* ROM 0x03F568: AI handlers 0x03F568-0x03F641 (reached by call 0x03F56C) */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03F568(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03F570u: goto L_03F570;
    case 0x03F57Cu: goto L_03F57C;
    case 0x03F584u: goto L_03F584;
    case 0x03F5B0u: goto L_03F5B0;
    case 0x03F5B8u: goto L_03F5B8;
    case 0x03F5C2u: goto L_03F5C2;
    case 0x03F5CCu: goto L_03F5CC;
    case 0x03F5D6u: goto L_03F5D6;
    case 0x03F5E0u: goto L_03F5E0;
    case 0x03F5EEu: goto L_03F5EE;
    case 0x03F5FAu: goto L_03F5FA;
    case 0x03F602u: goto L_03F602;
    case 0x03F60Cu: goto L_03F60C;
    case 0x03F616u: goto L_03F616;
    case 0x03F620u: goto L_03F620;
    case 0x03F62Au: goto L_03F62A;
    case 0x03F638u: goto L_03F638;
    case 0x03F63Eu: goto L_03F63E;
    default: goto L_03F568;
    }

L_03F568:
    push_word(m, r, 0x47u);                                            /* 0x03F568 move.w #$47, -(a7) */
    push_long(m, r, 0x03F570u);                                        /* 0x03F56C jsr $cd2.w */
    return leave(r, 0x000CD2u);
L_03F570:
    r->a[7] += 2u;                                                     /* 0x03F570 addq.l #$2, a7 */
    wr16(m, r->a[5] + 0x13A6u, 0xCu);                                  /* 0x03F572 move.w #$c, $13a6(a5) */
    push_long(m, r, 0x03F57Cu);                                        /* 0x03F578 jsr $3f906(pc) */
    return leave(r, 0x03F906u);
L_03F57C:
    push_word(m, r, 1u);                                               /* 0x03F57C move.w #$1, -(a7) */
    push_long(m, r, 0x03F584u);                                        /* 0x03F580 jsr $a86.w */
    return leave(r, 0x000A86u);
L_03F584:
    r->a[7] += 2u;                                                     /* 0x03F584 addq.l #$2, a7 */
    if ((rd8(m, r->a[5] + 0x138Bu) & 0x10u) != 0u) {                   /* 0x03F586 btst.b #$4, $138b(a5); 0x03F58C beq.b $3f5ac */
        if ((rd8(m, r->a[5] + 0x138Bu) & 0x20u) != 0u) {               /* 0x03F58E btst.b #$5, $138b(a5); 0x03F594 beq.b $3f5a8 */
            if ((rd8(m, r->a[5] + 0x138Du) & 0x10u) == 0u) goto L_03F5F6; /* 0x03F596 btst.b #$4, $138d(a5); 0x03F59C beq.b $3f5f6 */
            if ((rd8(m, r->a[5] + 0x138Du) & 0x20u) == 0u) goto L_03F5F2; /* 0x03F59E btst.b #$5, $138d(a5); 0x03F5A4 beq.b $3f5f2 */
            goto L_03F57C;                                             /* 0x03F5A6 bra.b $3f57c */
        }
        wr16(m, r->a[5] + 0x13A6u, (uint16_t)(rd16(m, r->a[5] + 0x13A6u) + 1u)); /* 0x03F5A8 addq.w #$1, $13a6(a5) */
    }
    push_long(m, r, 0x03F5B0u);                                        /* 0x03F5AC jsr $d0c.w */
    return leave(r, 0x000D0Cu);
L_03F5B0:
    push_word(m, r, 0x47u);                                            /* 0x03F5B0 move.w #$47, -(a7) */
    push_long(m, r, 0x03F5B8u);                                        /* 0x03F5B4 jsr $cd2.w */
    return leave(r, 0x000CD2u);
L_03F5B8:
    r->a[7] += 2u;                                                     /* 0x03F5B8 addq.l #$2, a7 */
    push_word(m, r, 0x11u);                                            /* 0x03F5BA move.w #$11, -(a7) */
    push_long(m, r, 0x03F5C2u);                                        /* 0x03F5BE jsr $c4c.w */
    return leave(r, 0x000C4Cu);
L_03F5C2:
    r->a[7] += 2u;                                                     /* 0x03F5C2 addq.l #$2, a7 */
    push_word(m, r, 0x12u);                                            /* 0x03F5C4 move.w #$12, -(a7) */
    push_long(m, r, 0x03F5CCu);                                        /* 0x03F5C8 jsr $c4c.w */
    return leave(r, 0x000C4Cu);
L_03F5CC:
    r->a[7] += 2u;                                                     /* 0x03F5CC addq.l #$2, a7 */
    push_word(m, r, 0x11u);                                            /* 0x03F5CE move.w #$11, -(a7) */
    push_long(m, r, 0x03F5D6u);                                        /* 0x03F5D2 jsr $b98.w */
    return leave(r, 0x000B98u);
L_03F5D6:
    r->a[7] += 2u;                                                     /* 0x03F5D6 addq.l #$2, a7 */
    push_word(m, r, 0x12u);                                            /* 0x03F5D8 move.w #$12, -(a7) */
    push_long(m, r, 0x03F5E0u);                                        /* 0x03F5DC jsr $b98.w */
    return leave(r, 0x000B98u);
L_03F5E0:
    r->a[7] += 2u;                                                     /* 0x03F5E0 addq.l #$2, a7 */
    wr8(m, r->a[5] + 0x139Bu, 0u);                                     /* 0x03F5E2 clr.b $139b(a5) */
    push_word(m, r, 0x11u);                                            /* 0x03F5E6 move.w #$11, -(a7) */
    push_long(m, r, 0x03F5EEu);                                        /* 0x03F5EA jsr $bea.w */
    return leave(r, 0x000BEAu);
L_03F5EE:
    r->a[7] += 2u;                                                     /* 0x03F5EE addq.l #$2, a7 */
    goto L_03F63A;                                                     /* 0x03F5F0 bra.b $3f63a */
L_03F5F2:
    wr16(m, r->a[5] + 0x13A6u, (uint16_t)(rd16(m, r->a[5] + 0x13A6u) + 1u)); /* 0x03F5F2 addq.w #$1, $13a6(a5) */
L_03F5F6:
    push_long(m, r, 0x03F5FAu);                                        /* 0x03F5F6 jsr $d0c.w */
    return leave(r, 0x000D0Cu);
L_03F5FA:
    push_word(m, r, 0x47u);                                            /* 0x03F5FA move.w #$47, -(a7) */
    push_long(m, r, 0x03F602u);                                        /* 0x03F5FE jsr $cd2.w */
    return leave(r, 0x000CD2u);
L_03F602:
    r->a[7] += 2u;                                                     /* 0x03F602 addq.l #$2, a7 */
    push_word(m, r, 0x11u);                                            /* 0x03F604 move.w #$11, -(a7) */
    push_long(m, r, 0x03F60Cu);                                        /* 0x03F608 jsr $c4c.w */
    return leave(r, 0x000C4Cu);
L_03F60C:
    r->a[7] += 2u;                                                     /* 0x03F60C addq.l #$2, a7 */
    push_word(m, r, 0x12u);                                            /* 0x03F60E move.w #$12, -(a7) */
    push_long(m, r, 0x03F616u);                                        /* 0x03F612 jsr $c4c.w */
    return leave(r, 0x000C4Cu);
L_03F616:
    r->a[7] += 2u;                                                     /* 0x03F616 addq.l #$2, a7 */
    push_word(m, r, 0x11u);                                            /* 0x03F618 move.w #$11, -(a7) */
    push_long(m, r, 0x03F620u);                                        /* 0x03F61C jsr $b98.w */
    return leave(r, 0x000B98u);
L_03F620:
    r->a[7] += 2u;                                                     /* 0x03F620 addq.l #$2, a7 */
    push_word(m, r, 0x12u);                                            /* 0x03F622 move.w #$12, -(a7) */
    push_long(m, r, 0x03F62Au);                                        /* 0x03F626 jsr $b98.w */
    return leave(r, 0x000B98u);
L_03F62A:
    r->a[7] += 2u;                                                     /* 0x03F62A addq.l #$2, a7 */
    wr8(m, r->a[5] + 0x139Cu, 0u);                                     /* 0x03F62C clr.b $139c(a5) */
    push_word(m, r, 0x12u);                                            /* 0x03F630 move.w #$12, -(a7) */
    push_long(m, r, 0x03F638u);                                        /* 0x03F634 jsr $bea.w */
    return leave(r, 0x000BEAu);
L_03F638:
    r->a[7] += 2u;                                                     /* 0x03F638 addq.l #$2, a7 */
L_03F63A:
    push_long(m, r, 0x03F63Eu);                                        /* 0x03F63A jsr $3f9e2(pc) */
    return leave(r, 0x03F9E2u);
L_03F63E:
    goto L_03F57C;                                                     /* 0x03F63E bra.w $3f57c */
}
