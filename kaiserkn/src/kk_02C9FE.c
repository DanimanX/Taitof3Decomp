/* ROM 0x02C9FE: compute projectile reaction thresholds D4.w/D5.w via 0x02ADD8, exit to 0x02C068 if neither projectile is active, else check facing delta via Kk_02ACB4 and exit to 0x02C916 when D0.w <= D5.w. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02C9FE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02CA3Au: goto L_02CA3A;
    case 0x02CA62u: goto L_02CA62;
    default: break;
    }
    CALL(Kk_02ADD8, 0x02ADD8u, 0x02CA04u);                           /* 0x02C9FE jsr $2add8.l */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                  /* 0x02CA04 move.w d0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 0x10u));        /* 0x02CA06 addi.w #$10, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                  /* 0x02CA0A move.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 4u));           /* 0x02CA0C subq.w #$4, d5 */
L_02CA0E:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_02CA24; /* 0x02CA0E tst.b ([$2c, a3], $1) ; 0x02CA16 bmi.b $2ca24 */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) { r->pc = 0x02C068u; return 0; } /* 0x02CA18 tst.b ([$30, a3], $1) ; 0x02CA20 bpl.w $2c068 */
L_02CA24:
    CALL(Kk_02ACB4, 0x02ACB4u, 0x02CA2Au);                           /* 0x02CA24 jsr $2acb4.l */
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) { r->pc = 0x02C916u; return 0; } /* 0x02CA2A cmp.w d5, d0 ; 0x02CA2C ble.w $2c916 */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) goto L_02CA3C;         /* 0x02CA30 cmp.w d4, d0 ; 0x02CA32 ble.b $2ca3c */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02CA3Au);                           /* 0x02CA34 jsr $2a8a2.l */
L_02CA3A:
    goto L_02CA0E;                                                   /* 0x02CA3A bra.b $2ca0e */
L_02CA3C:
    CALL(Kk_001FFA, 0x001FFAu, 0x02CA40u);                           /* 0x02CA3C jsr $1ffa.w */
    r->d[0] &= 1u;                                                   /* 0x02CA40 andi.l #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x22u));        /* 0x02CA46 addi.w #$22, d0 */
    r->d[0] |= 0x50000u;                                             /* 0x02CA4A ori.l #$50000, d0 */
    r->d[1] = 0x900030u;                                             /* 0x02CA50 move.l #$900030, d1 */
    r->d[4] = 0x900050u;                                             /* 0x02CA56 move.l #$900050, d4 */
    CALL(Kk_02AAB8, 0x02AAB8u, 0x02CA62u);                           /* 0x02CA5C jsr $2aab8.l */
L_02CA62:
    r->pc = 0x02C068u; return 0;                                     /* 0x02CA62 bra.w $2c068 */
}
