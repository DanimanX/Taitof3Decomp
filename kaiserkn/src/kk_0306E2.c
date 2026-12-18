/* ROM 0x0306E2: compute projectile range threshold via 0x02ADD8 into D4/D5 (D4=D0+0x20, D5=D4-0x10) and exit to 0x02FDDE if neither projectile A3+0x2C nor A3+0x30 is active. */
#include "kk_auto.h"

/* ROM 0x02ADD8: compute projectile range threshold from first active projectile A3+0x2C or A3+0x30 (0x7FFF if none). */
static void sKk_02ADD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a0;
    uint32_t d0;

    a0 = rd32(m, a3 + 0x2Cu);                                      /* 0x02ADD8 movea.l $2c(a3),a0 */
    if (rd8(m, a0 + 1u) == 0u) {                                   /* 0x02ADDC..0x02ADE0 tst.b $1(a0) ; bne.b $2adf2 */
        a0 = rd32(m, a3 + 0x30u);                                  /* 0x02ADE2 movea.l $30(a3),a0 */
        if (rd8(m, a0 + 1u) == 0u) {                               /* 0x02ADE6..0x02ADEA tst.b $1(a0) ; bne.b $2adf2 */
            r->a[0] = a0;
            r->d[0] = set_word(r->d[0], 0x7FFFu);                  /* 0x02ADEC move.w #$7fff,d0 */
            r->a[7] += 4u;                                         /* 0x02ADF0 rts */
            return;
        }
    }

    r->a[0] = a0;
    d0 = rd32(m, a0 + 0x34u);                                      /* 0x02ADF2 move.l $34(a0),d0 */
    if ((int32_t)d0 < 0) {                                         /* 0x02ADF6 bpl.b $2adfa */
        d0 = (uint32_t)(-(int32_t)d0);                             /* 0x02ADF8 neg.l d0 */
    }
    d0 <<= 4;                                                      /* 0x02ADFA lsl.l #$4,d0 */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x02ADFC swap d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0x0010u));         /* 0x02ADFE addi.w #$10,d0 */
    r->d[0] = d0;
    r->a[7] += 4u;                                                 /* 0x02AE02 rts */
}

int Kk_0306E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint16_t d4w, d5w;

    push_long(m, r, 0x000306E8u);                                  /* 0x0306E2 jsr $2add8.l */
    sKk_02ADD8(m, r);

    d4w = (uint16_t)((uint16_t)r->d[0] + 0x0020u);                 /* 0x0306E8..0x0306EA move.w d0,d4 ; addi.w #$20,d4 */
    d5w = (uint16_t)(d4w - 0x0010u);                               /* 0x0306EE..0x0306F0 move.w d4,d5 ; subi.w #$10,d5 */
    r->d[4] = set_word(r->d[4], d4w);
    r->d[5] = set_word(r->d[5], d5w);

    if ((int8_t)rd8(m, rd32(m, a3 + 0x2Cu) + 1u) >= 0 &&           /* 0x0306F4..0x0306FC tst.b ([$2c,a3],$1) ; bmi */
        (int8_t)rd8(m, rd32(m, a3 + 0x30u) + 1u) >= 0) {           /* 0x0306FE..0x030706 tst.b ([$30,a3],$1) ; bpl.w $2fdde */
        return 0;                                                  /* exits to 0x02FDDE (stack untouched) */
    }

    /* 0x03070A..0x03072E (no capture reaches it yet, not counted) -> 0x02ACB4 -> 0x02A8A2 / 0x02AA22 -> 0x000A86 */
    return -1;
}
