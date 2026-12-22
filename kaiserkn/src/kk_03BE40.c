/* ROM 0x03BE40: compute projectile reaction thresholds D4.w/D5.w via 0x02ADD8, exit to 0x03B6E0 if neither projectile is active, else check facing delta via Kk_02ACB4 and exit to 0x03BE0E when D0.w <= D5.w. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03BE40(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03BE7Au: goto L_03BE7A;
    case 0x03BEB0u: goto L_03BEB0;
    case 0x03BEC2u: goto L_03BEC2;
    case 0x03BECEu: goto L_03BECE;
    case 0x03BED4u: goto L_03BED4;
    case 0x03BEF2u: goto L_03BEF2;
    default: goto L_03BE40;
    }

L_03BE40:
    push_long(m, r, 0x03BE46u);                                        /* 0x03BE40 jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                    /* 0x03BE46 move.w d0, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                    /* 0x03BE48 move.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 4u));             /* 0x03BE4A subq.w #$4, d5 */
L_03BE4C:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {          /* 0x03BE4C tst.b ([$2c, a3], $1); 0x03BE54 bmi.b $3be62 */
        if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x03B6E0u); /* 0x03BE56 tst.b ([$30, a3], $1); 0x03BE5E bpl.w $3b6e0 */
    }
    push_long(m, r, 0x03BE68u);                                        /* 0x03BE62 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) return leave(r, 0x03BE0Eu); /* 0x03BE68 cmp.w d5, d0; 0x03BE6A ble.b $3be0e */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) goto L_03BE7C;           /* 0x03BE6C cmp.w d4, d0; 0x03BE6E ble.b $3be7c */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03BE70 clr.w $58(a2) */
    push_long(m, r, 0x03BE7Au);                                        /* 0x03BE74 jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_03BE7A:
    goto L_03BE4C;                                                     /* 0x03BE7A bra.b $3be4c */
L_03BE7C:
    if (rd16(m, r->a[3] + 0x56u) == 0xAu) goto L_03BEC6;               /* 0x03BE7C cmpi.w #$a, $56(a3); 0x03BE82 beq.b $3bec6 */
    wr8(m, r->a[2] + 0x67u, 0xFDu);                                    /* 0x03BE84 move.b #$fd, $67(a2) */
    push_long(m, r, 0x03BE8Eu);                                        /* 0x03BE8A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = r->d[0] & 3u;                                            /* 0x03BE8E andi.l #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x21u));          /* 0x03BE94 addi.w #$21, d0 */
    r->d[0] = r->d[0] | 0x40000u;                                      /* 0x03BE98 ori.l #$40000, d0 */
    r->d[1] = 0x900030u;                                               /* 0x03BE9E move.l #$900030, d1 */
    r->d[4] = 0x800050u;                                               /* 0x03BEA4 move.l #$800050, d4 */
    push_long(m, r, 0x03BEB0u);                                        /* 0x03BEAA jsr $2aab8.l */
    return leave(r, 0x02AAB8u);
L_03BEB0:
    if ((uint16_t)r->d[2] > 0x40u) return leave(r, 0x03B6E0u);         /* 0x03BEB0 cmpi.w #$40, d2; 0x03BEB4 bhi.w $3b6e0 */
    r->d[0] = set_word(r->d[0], 0x1Au);                                /* 0x03BEB8 move.w #$1a, d0 */
    push_long(m, r, 0x03BEC2u);                                        /* 0x03BEBC jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_03BEC2:
    return leave(r, 0x03B6E0u);                                        /* 0x03BEC2 bra.w $3b6e0 */
L_03BEC6:
    r->d[0] = 4u;                                                      /* 0x03BEC6 moveq #$4, d0 */
    push_long(m, r, 0x03BECEu);                                        /* 0x03BEC8 jsr $2aa22.l */
    return leave(r, 0x02AA22u);
L_03BECE:
    push_long(m, r, 0x03BED4u);                                        /* 0x03BECE jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_03BED4:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x03B6E0u);             /* 0x03BED4 tst.l d7; 0x03BED6 bpl.w $3b6e0 */
    if (rd16(m, r->a[3] + 0x5Cu) != 9u) {                              /* 0x03BEDA cmpi.w #$9, $5c(a3); 0x03BEE0 beq.b $3bee8 */
        if ((uint16_t)r->d[2] > 0x70u) goto L_03BECE;                  /* 0x03BEE2 cmpi.w #$70, d2; 0x03BEE6 bhi.b $3bece */
    }
    r->d[0] = set_word(r->d[0], 0x22u);                                /* 0x03BEE8 move.w #$22, d0 */
    push_long(m, r, 0x03BEF2u);                                        /* 0x03BEEC jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_03BEF2:
    return leave(r, 0x03B6E0u);                                        /* 0x03BEF2 bra.w $3b6e0 */
}
