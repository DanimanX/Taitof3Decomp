/* ROM 0x02C4EE: Wait for opponent state 15, then choose a ranged approach or a facing-dependent close action. */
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

int Kk_02C4EE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02C500u: goto L_02C500;
    case 0x02C51Eu: goto L_02C51E;
    case 0x02C52Eu: goto L_02C52E;
    case 0x02C54Eu: goto L_02C54E;
    case 0x02C558u: goto L_02C558;
    case 0x02C566u: goto L_02C566;
    case 0x02C576u: goto L_02C576;
    case 0x02C586u: goto L_02C586;
    case 0x02C5A4u: goto L_02C5A4;
    default: goto L_02C4EE;
    }

L_02C4EE:
    if (rd16(m, r->a[3] + 0x5Au) == 0xFu) goto L_02C502;               /* 0x02C4EE cmpi.w #$f, $5a(a3); 0x02C4F4 beq.b $2c502 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02C4F6 clr.w $58(a2) */
    push_long(m, r, 0x02C500u);                                        /* 0x02C4FA jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_02C500:
    goto L_02C4EE;                                                     /* 0x02C500 bra.b $2c4ee */
L_02C502:
    push_long(m, r, 0x02C508u);                                        /* 0x02C502 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_02C56A;                        /* 0x02C508 beq.b $2c56a */
    if ((uint16_t)r->d[2] == 0x88u) goto L_02C52E;                     /* 0x02C50A cmpi.w #$88, d2; 0x02C50E beq.b $2c52e */
    if ((int16_t)r->d[2] < 0x88) goto L_02C522;                        /* 0x02C510 blt.b $2c522 */
    r->d[0] = 0x1000080u;                                              /* 0x02C512 move.l #$1000080, d0 */
    push_long(m, r, 0x02C51Eu);                                        /* 0x02C518 jsr $2ac2e.l */
    r->pc = 0x02AC2Eu;
    if (Kk_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_02C51E:
    goto L_02C52E;                                                     /* 0x02C51E bra.w $2c52e */
L_02C522:
    r->d[0] = 0x1000080u;                                              /* 0x02C522 move.l #$1000080, d0 */
    push_long(m, r, 0x02C52Eu);                                        /* 0x02C528 jsr $2ac20.l */
    r->pc = 0x02AC20u;
    if (Kk_02AC20(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_02C52E:
    if (rd16(m, r->a[3] + 0x5Au) != 0xFu) return leave(r, 0x02C068u);  /* 0x02C52E cmpi.w #$f, $5a(a3); 0x02C534 bne.w $2c068 */
    r->d[0] = set_word(r->d[0], 5u);                                   /* 0x02C538 move.w #$5, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02C53C swap d0 */
    r->d[0] = set_word(r->d[0], 0x15u);                                /* 0x02C53E move.w #$15, d0 */
    r->d[1] = 0x600038u;                                               /* 0x02C542 move.l #$600038, d1 */
    push_long(m, r, 0x02C54Eu);                                        /* 0x02C548 jsr $2aa50.l */
    r->pc = 0x02AA50u;
    if (Kk_02AA50(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_02C54E:
    r->d[0] = set_word(r->d[0], 8u);                                   /* 0x02C54E move.w #$8, d0 */
    push_long(m, r, 0x02C558u);                                        /* 0x02C552 jsr $2a998.l */
    r->pc = 0x02A998u;
    if (Kk_02A998(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_02C558:
    if ((r->sr & 4u) != 0u) return leave(r, 0x02C068u);                /* 0x02C558 beq.w $2c068 */
    r->d[0] = set_word(r->d[0], 0x3Cu);                                /* 0x02C55C move.w #$3c, d0 */
    push_long(m, r, 0x02C566u);                                        /* 0x02C560 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_02C566:
    return leave(r, 0x02C068u);                                        /* 0x02C566 bra.w $2c068 */
L_02C56A:
    r->d[0] = 0x1000040u;                                              /* 0x02C56A move.l #$1000040, d0 */
    push_long(m, r, 0x02C576u);                                        /* 0x02C570 jsr $2ac2e.l */
    r->pc = 0x02AC2Eu;
    if (Kk_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_02C576:
    if ((r->d[6] & 0x4000000u) == 0u) goto L_02C588;                   /* 0x02C576 btst.b #$1a, d6; 0x02C57A beq.b $2c588 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02C57C clr.w $58(a2) */
    push_long(m, r, 0x02C586u);                                        /* 0x02C580 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_02C586:
    goto L_02C576;                                                     /* 0x02C586 bra.b $2c576 */
L_02C588:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x02C588 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x02C58C btst.b #$0, $c(a2); 0x02C592 beq.b $2c598 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x02C594 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02C598 swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x02C59A move.w #$9, d0 */
    push_long(m, r, 0x02C5A4u);                                        /* 0x02C59E jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_02C5A4:
    return leave(r, 0x02C068u);                                        /* 0x02C5A4 bra.w $2c068 */
}
