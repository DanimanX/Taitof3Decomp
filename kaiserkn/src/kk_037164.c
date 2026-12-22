/* ROM 0x037164: compute projectile reaction thresholds D4.w/D5.w via 0x02ADD8 (+0x18), exit to 0x0367D6 if neither projectile is active, else check facing delta via Kk_02ACB4 and exit to 0x03707A when D0.w <= D5.w. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_037164(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0371A0u: goto L_0371A0;
    case 0x0371C8u: goto L_0371C8;
    default: goto L_037164;
    }

L_037164:
    push_long(m, r, 0x03716Au);                                        /* 0x037164 jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                    /* 0x03716A move.w d0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 0x18u));          /* 0x03716C addi.w #$18, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                    /* 0x037170 move.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 4u));             /* 0x037172 subq.w #$4, d5 */
L_037174:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {          /* 0x037174 tst.b ([$2c, a3], $1); 0x03717C bmi.b $3718a */
        if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x0367D6u); /* 0x03717E tst.b ([$30, a3], $1); 0x037186 bpl.w $367d6 */
    }
    push_long(m, r, 0x037190u);                                        /* 0x03718A jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) return leave(r, 0x03707Au); /* 0x037190 cmp.w d5, d0; 0x037192 ble.w $3707a */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) goto L_0371A2;           /* 0x037196 cmp.w d4, d0; 0x037198 ble.b $371a2 */
    push_long(m, r, 0x0371A0u);                                        /* 0x03719A jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_0371A0:
    goto L_037174;                                                     /* 0x0371A0 bra.b $37174 */
L_0371A2:
    push_long(m, r, 0x0371A6u);                                        /* 0x0371A2 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = r->d[0] & 1u;                                            /* 0x0371A6 andi.l #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x22u));          /* 0x0371AC addi.w #$22, d0 */
    r->d[0] = r->d[0] | 0x50000u;                                      /* 0x0371B0 ori.l #$50000, d0 */
    r->d[1] = 0x900030u;                                               /* 0x0371B6 move.l #$900030, d1 */
    r->d[4] = 0x900050u;                                               /* 0x0371BC move.l #$900050, d4 */
    push_long(m, r, 0x0371C8u);                                        /* 0x0371C2 jsr $2aab8.l */
    return leave(r, 0x02AAB8u);
L_0371C8:
    return leave(r, 0x0367D6u);                                        /* 0x0371C8 bra.w $367d6 */
}
