/* ROM 0x037164: compute projectile reaction thresholds D4.w/D5.w via 0x02ADD8 (+0x18), exit to 0x0367D6 if neither projectile is active, else check facing delta via Kk_02ACB4 and exit to 0x03707A when D0.w <= D5.w. */
#include "kk_auto.h"

/* ROM 0x02ADD8: compute projectile lead distance (|*(A0+0x34)| >> 12) + 0x10 in D0.w, or 0x7FFF if neither projectile is active. */
static int sKk_02ADD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a0 = rd32(m, a3 + 0x2Cu);                             /* 0x02ADD8 movea.l $2c(a3), a0 */
    int32_t d0s;

    if (rd8(m, a0 + 1u) == 0u) {                                   /* 0x02ADDC..0x02ADE0 tst.b $1(a0) ; bne.b $2adf2 */
        a0 = rd32(m, a3 + 0x30u);                                  /* 0x02ADE2 movea.l $30(a3), a0 */
        if (rd8(m, a0 + 1u) == 0u) {                               /* 0x02ADE6..0x02ADEA tst.b $1(a0) ; bne.b $2adf2 */
            r->a[0] = a0;
            r->d[0] = set_word(r->d[0], 0x7FFFu);                  /* 0x02ADEC move.w #$7fff, d0 */
            r->a[7] += 4u;                                         /* 0x02ADF0 rts */
            return 0;
        }
    }

    r->a[0] = a0;
    d0s = (int32_t)rd32(m, a0 + 0x34u);                            /* 0x02ADF2 move.l $34(a0), d0 */
    if (d0s < 0) {                                                 /* 0x02ADF6 bpl.b $2adfa */
        d0s = -d0s;                                                /* 0x02ADF8 neg.l d0 */
    }
    d0s = (int32_t)((uint32_t)d0s << 4);                           /* 0x02ADFA lsl.l #$4, d0 */
    r->d[0] = ((uint32_t)d0s >> 16) | ((uint32_t)d0s << 16);       /* 0x02ADFC swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0010u)); /* 0x02ADFE addi.w #$10, d0 */
    r->a[7] += 4u;                                                 /* 0x02AE02 rts */
    return 0;
}

int Kk_037164(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];

    push_long(m, r, 0x0003716Au);                                  /* 0x037164 jsr $2add8.l */
    sKk_02ADD8(m, r);

    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                /* 0x03716A move.w d0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + 0x0018u)); /* 0x03716C addi.w #$18, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                /* 0x037170 move.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] - 4u)); /* 0x037172 subq.w #$4, d5 */

    if ((int8_t)rd8(m, rd32(m, a3 + 0x2Cu) + 1u) >= 0 &&           /* 0x037174..0x03717C tst.b ([$2c,a3],$1) ; bmi.b $3718a */
        (int8_t)rd8(m, rd32(m, a3 + 0x30u) + 1u) >= 0) {           /* 0x03717E..0x037186 tst.b ([$30,a3],$1) ; bpl.w $367d6 */
        return 0;                                                  /* exits to 0x0367D6 (stack untouched) */
    }

    push_long(m, r, 0x00037190u);                                  /* 0x03718A jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] <= (int16_t)(uint16_t)r->d[5]) { /* 0x037190..0x037192 cmp.w d5, d0 ; ble.w $3707a */
        return 0;                                                  /* exits to 0x03707A (stack untouched) */
    }

    /* 0x037196..0x0371C8 (no capture reaches it yet, not counted) -> 0x02A8A2 / 0x02AAB8 -> 0x000A86 (task yield) */
    return -1;
}
