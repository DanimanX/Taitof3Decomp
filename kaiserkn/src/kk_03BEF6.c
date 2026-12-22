/* ROM 0x03BEF6: compute projectile reaction thresholds D4.w/D5.w via 0x02ADD8, exit to 0x03B6E0 if neither projectile is active, else check facing delta via Kk_02ACB4 and exit to 0x03BE0E when D0.w <= D5.w. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03BEF6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03BF32u: goto L_03BF32;
    case 0x03BF5Au: goto L_03BF5A;
    default: goto L_03BEF6;
    }

L_03BEF6:
    push_long(m, r, 0x03BEFCu);                                        /* 0x03BEF6 jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                    /* 0x03BEFC move.w d0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 0x10u));          /* 0x03BEFE addi.w #$10, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                    /* 0x03BF02 move.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 4u));             /* 0x03BF04 subq.w #$4, d5 */
L_03BF06:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {          /* 0x03BF06 tst.b ([$2c, a3], $1); 0x03BF0E bmi.b $3bf1c */
        if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x03B6E0u); /* 0x03BF10 tst.b ([$30, a3], $1); 0x03BF18 bpl.w $3b6e0 */
    }
    push_long(m, r, 0x03BF22u);                                        /* 0x03BF1C jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) return leave(r, 0x03BE0Eu); /* 0x03BF22 cmp.w d5, d0; 0x03BF24 ble.w $3be0e */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) goto L_03BF34;           /* 0x03BF28 cmp.w d4, d0; 0x03BF2A ble.b $3bf34 */
    push_long(m, r, 0x03BF32u);                                        /* 0x03BF2C jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_03BF32:
    goto L_03BF06;                                                     /* 0x03BF32 bra.b $3bf06 */
L_03BF34:
    push_long(m, r, 0x03BF38u);                                        /* 0x03BF34 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = r->d[0] & 1u;                                            /* 0x03BF38 andi.l #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x22u));          /* 0x03BF3E addi.w #$22, d0 */
    r->d[0] = r->d[0] | 0x50000u;                                      /* 0x03BF42 ori.l #$50000, d0 */
    r->d[1] = 0x900030u;                                               /* 0x03BF48 move.l #$900030, d1 */
    r->d[4] = 0x900050u;                                               /* 0x03BF4E move.l #$900050, d4 */
    push_long(m, r, 0x03BF5Au);                                        /* 0x03BF54 jsr $2aab8.l */
    return leave(r, 0x02AAB8u);
L_03BF5A:
    return leave(r, 0x03B6E0u);                                        /* 0x03BF5A bra.w $3b6e0 */
}
