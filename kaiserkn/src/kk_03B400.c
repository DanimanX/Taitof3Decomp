/* ROM 0x03B400: AI handlers 0x03B400-0x03B499 (reached by call 0x03B400), ending in 0x03A03E, 0x03A5C4, 0x03A5D0 */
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

int Kk_03B400(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

    switch (r->pc) {
    case 0x03B434u: goto L_03B434;   /* other entry of this span */
    case 0x03B470u: goto L_03B470;   /* other entry of this span */
    case 0x03B41Eu: goto L_03B41E;
    case 0x03B452u: goto L_03B452;
    case 0x03B468u: goto L_03B468;
    case 0x03B480u: goto L_03B480;
    default: goto L_03B400;
    }

L_03B400:
    push_long(m, r, 0x03B406u);                                        /* 0x03B400 jsr $39fc8.l */
    if (Kk_039FC8(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x03B692u);           /* 0x03B406 beq.w $3b692 */
L_03B40A:
    push_long(m, r, 0x03B410u);                                        /* 0x03B40A jsr $1ffa.l */
    if (Kk_001FFA(m, r) < 0) return -1;
    borrow = (uint16_t)r->d[0] < 0x9249u;                              /* 0x03B410 subi.w #$9249, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x9249u));
    if (borrow) return leave(r, 0x03A684u);                            /* 0x03B414 bcs.w $3a684 */
    push_long(m, r, 0x03B41Eu);                                        /* 0x03B418 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03B41E:
    if ((int16_t)rd16(m, r->a[3] + 0x62u) <= 0xA) goto L_03B40A;       /* 0x03B41E cmpi.w #$a, $62(a3); 0x03B424 ble.b $3b40a */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 0x18) return leave(r, 0x03A03Eu); /* 0x03B426 cmpi.w #$18, $62(a3); 0x03B42C bgt.w $3a03e */
    return leave(r, 0x03A5D0u);                                        /* 0x03B430 bra.w $3a5d0 */
L_03B434:
    push_long(m, r, 0x03B43Au);                                        /* 0x03B434 jsr $39fc8.l */
    if (Kk_039FC8(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x03B692u);           /* 0x03B43A beq.w $3b692 */
L_03B43E:
    push_long(m, r, 0x03B444u);                                        /* 0x03B43E jsr $1ffa.l */
    if (Kk_001FFA(m, r) < 0) return -1;
    borrow = (uint16_t)r->d[0] < 0x8000u;                              /* 0x03B444 subi.w #$8000, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x8000u));
    if (borrow) return leave(r, 0x03A684u);                            /* 0x03B448 bcs.w $3a684 */
    push_long(m, r, 0x03B452u);                                        /* 0x03B44C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03B452:
    if ((int16_t)rd16(m, r->a[3] + 0x62u) <= 5) goto L_03B43E;         /* 0x03B452 cmpi.w #$5, $62(a3); 0x03B458 ble.b $3b43e */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 0xF) return leave(r, 0x03A694u); /* 0x03B45A cmpi.w #$f, $62(a3); 0x03B460 bgt.w $3a694 */
    push_long(m, r, 0x03B468u);                                        /* 0x03B464 jsr $3a5ea(pc) */
    return leave(r, 0x03A5EAu);
L_03B468:
    if ((r->sr & 4u) != 0u) return leave(r, 0x03A5C4u);                /* 0x03B468 beq.w $3a5c4 */
    return leave(r, 0x03A640u);                                        /* 0x03B46C bra.w $3a640 */
L_03B470:
    push_long(m, r, 0x03B476u);                                        /* 0x03B470 jsr $39fc8.l */
    if (Kk_039FC8(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x03B692u);           /* 0x03B476 beq.w $3b692 */
L_03B47A:
    push_long(m, r, 0x03B480u);                                        /* 0x03B47A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03B480:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x03A03Eu);             /* 0x03B480 tst.l d6; 0x03B482 bpl.w $3a03e */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 0x16) return leave(r, 0x03A03Eu); /* 0x03B486 cmpi.w #$16, $62(a3); 0x03B48C bgt.w $3a03e */
    if ((uint16_t)r->d[2] > 0x9Au) goto L_03B47A;                      /* 0x03B490 cmpi.w #$9a, d2; 0x03B494 bhi.b $3b47a */
    return leave(r, 0x03A5D0u);                                        /* 0x03B496 bra.w $3a5d0 */
}
