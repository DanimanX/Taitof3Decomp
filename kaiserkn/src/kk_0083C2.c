/* DATA 0x008430-0x008435: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address) */
/* ROM 0x0083C2: menu item CONTINUE of the coin page: step the high nibble of A5+0x3159 with left and right; Z on entry = the item is selected */
#include "kk_auto.h"

/* ROM 0x0084BE: print the digit D1 */
static int sKk_0084BE(const f3mem_t *m, f3regs_t *r)
{

    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] + 0x30u); /* 0x0084BE addi.b #$30, d1 */
    r->d[6] = set_word(r->d[6], 0x8500u);                              /* 0x0084C2 move.w #$8500, d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)r->d[1];              /* 0x0084C6 move.b d1, d6 */
    r->a[0] -= 2u;                                                     /* 0x0084C8 move.w d6, -(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[6]);
    r->d[6] = set_word(r->d[6], 0x8300u);                              /* 0x0084CA move.w #$8300, d6 */
    r->a[7] += 4u;                                                     /* 0x0084CE rts  */
    return 0;
}

/* ROM 0x0022B2: print the string that follows the call (letters in the low byte, colors in the high byte of D6), from right to left before A0 */
static int sKk_0022B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                                    /* 0x0022B2 movea.l (a7), a1 */
    for (;;) {
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, a1);                /* 0x0022B4 move.b (a1)+, d6 */
        a1 += 1u;
        if ((uint8_t)r->d[6] == 0u) break;                             /* 0x0022B6 beq.b $22bc */
        r->a[0] -= 2u;                                                 /* 0x0022B8 move.w d6, -(a0) */
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }
    r->a[1] = r->d[6];                                                 /* 0x0022BC exg.l d6, a1 */
    a1 = (a1 + 1u) & ~1u;                                              /* 0x0022BE addq.l #$1, d6 ; 0x0022C0 bclr.b #$0, d6 */
    wr32(m, r->a[7], a1);                                              /* 0x0022C4 move.l d6, (a7) */
    r->d[6] = r->a[1]; r->a[1] = a1;                                   /* 0x0022C6 exg.l d6, a1 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0022C8 rts */
    return 0;
}

int Kk_0083C2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x000083C2u: goto L_0083C2;
    case 0x000083C4u: goto L_0083C4;
    default: return -1;
    }

L_0083C2:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->sr & 0x1Fu));            /* 0x0083C2 move.w ccr, d0 */
L_0083C4:
    r->a[2] = a5 + 0x3158u;                                            /* 0x0083C4 lea.l $3158(a5), a2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, r->a[2]);               /* 0x0083C8 move.b (a2), d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[2] >> 4); /* 0x0083CA lsr.b #$4, d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[2] & 0x0Fu); /* 0x0083CC andi.b #$f, d2 */
    r->a[1] = a5 + 0x3159u;                                            /* 0x0083D0 lea.l $3159(a5), a1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[1]);               /* 0x0083D4 move.b (a1), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] >> 4); /* 0x0083D6 lsr.b #$4, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & 0x0Fu); /* 0x0083D8 andi.b #$f, d1 */
    r->sr = (uint16_t)((r->sr & 0xFFE0u) | (r->d[0] & 0x1Fu));         /* 0x0083DC..0x0083DE move.w d0, ccr ; bne.b $8414 */
    if ((~r->sr & 4u) != 0u) goto L_008414;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2]);               /* 0x0083E0 move.b (a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x0Fu); /* 0x0083E2 andi.b #$f, d0 */
    if ((uint8_t)r->d[0] != 0x01u) goto L_008418;                      /* 0x0083E6..0x0083EA cmpi.b #$1, d0 ; bne.w $8418 */
    push_long(m, r, 0x000083F2u);                                      /* 0x0083EE jsr $93ac(pc) */
    if (Kk_0093AC(m, r) < 0) return -1;
    if ((r->d[0] & 0x4u) != 0u) goto L_0083FA;                         /* 0x0083F2..0x0083F6 btst.b #$2, d0 ; bne.b $83fa */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] + 0x01u); /* 0x0083F8 addq.b #$1, d1 */
L_0083FA:
    if ((r->d[0] & 0x8u) != 0u) goto L_008402;                         /* 0x0083FA..0x0083FE btst.b #$3, d0 ; bne.b $8402 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] - 0x01u); /* 0x008400 subq.b #$1, d1 */
L_008402:
    if ((int8_t)((uint8_t)r->d[1]) < 0) goto L_00840E;                 /* 0x008402..0x008404 tst.b d1 ; blt.b $840e */
    if ((uint8_t)r->d[1] < (uint8_t)r->d[2]) goto L_00841A;            /* 0x008406..0x008408 cmp.b d2, d1 ; bcs.b $841a */
    r->d[1] = 0u;                                                      /* 0x00840A moveq #$0, d1 */
    goto L_00841A;                                                     /* 0x00840C bra.b $841a */
L_00840E:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[2];              /* 0x00840E move.b d2, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] - 0x01u); /* 0x008410 subq.b #$1, d1 */
    goto L_00841A;                                                     /* 0x008412 bra.b $841a */
L_008414:
    if ((uint8_t)r->d[1] != (uint8_t)r->d[2]) goto L_00841A;           /* 0x008414..0x008416 cmp.b d2, d1 ; bne.b $841a */
L_008418:
    r->d[1] = 0u;                                                      /* 0x008418 moveq #$0, d1 */
L_00841A:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[1];              /* 0x00841A move.b d1, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] << 4); /* 0x00841C lsl.b #$4, d0 */
    wr8(m, r->a[1], (uint8_t)(rd8(m, r->a[1]) & 0x0Fu));               /* 0x00841E andi.b #$f, (a1) */
    wr8(m, r->a[1], (uint8_t)(rd8(m, r->a[1]) | (uint8_t)r->d[0]));    /* 0x008422 or.b d0, (a1) */
    if ((uint8_t)r->d[1] == 0u) { r->pc = 0x00008450u; return Kk_008450(m, r); } /* 0x008424..0x008426 tst.b d1 ; beq.b $8450 */
    push_long(m, r, 0x0000842Cu);                                      /* 0x008428 jsr $84be(pc) */
    if (sKk_0084BE(m, r) < 0) return -1;
    push_long(m, r, 0x00008430u);                                      /* 0x00842C jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2]);               /* 0x008436 move.b (a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x0Fu); /* 0x008438 andi.b #$f, d0 */
    if ((uint8_t)r->d[0] == 0x01u) goto L_00844E;                      /* 0x00843C..0x008440 cmpi.b #$1, d0 ; beq.b $844e */
    wr8(m, r->a[2], (uint8_t)(rd8(m, r->a[2]) & 0xF0u));               /* 0x008442 andi.b #$f0, (a2) */
    wr8(m, r->a[2], (uint8_t)(rd8(m, r->a[2]) | 0x01u));               /* 0x008446 ori.b #$1, (a2) */
    { r->pc = 0x00009412u; return 0; }                                 /* 0x00844A jmp $9412(pc) */
L_00844E:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x00844E rts  */
    return 0;
}
