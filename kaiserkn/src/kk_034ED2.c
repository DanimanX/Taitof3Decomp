/* ROM 0x034ED2: compute projectile approach threshold via 0x02ADD8 into A2+0x132, check Kk_02ACB4 X delta signed < threshold (0) else -1. */
#include "kk_auto.h"

/* ROM 0x02ADD8: compute projectile range threshold from first active projectile A3+0x2C or A3+0x30 (0x7FFF if none). */
static void sKk_02ADD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a0;
    uint32_t d0;

    a0 = rd32(m, a3 + 0x2Cu);                                      /* 0x02ADD8 movea.l $2c(a3), a0 */
    if (rd8(m, a0 + 1u) == 0u) {                                   /* 0x02ADDC..0x02ADE0 tst.b $1(a0) ; bne.b $2adf2 */
        a0 = rd32(m, a3 + 0x30u);                                  /* 0x02ADE2 movea.l $30(a3), a0 */
        if (rd8(m, a0 + 1u) == 0u) {                               /* 0x02ADE6..0x02ADEA tst.b $1(a0) ; bne.b $2adf2 */
            r->a[0] = a0;
            r->d[0] = set_word(r->d[0], 0x7FFFu);                  /* 0x02ADEC move.w #$7fff, d0 */
            r->a[7] += 4u;                                         /* 0x02ADF0 rts */
            return;
        }
    }

    r->a[0] = a0;
    d0 = rd32(m, a0 + 0x34u);                                      /* 0x02ADF2 move.l $34(a0), d0 */
    if ((int32_t)d0 < 0) {                                         /* 0x02ADF6 bpl.b $2adfa */
        d0 = (uint32_t)(-(int32_t)d0);                             /* 0x02ADF8 neg.l d0 */
    }
    d0 <<= 4;                                                      /* 0x02ADFA lsl.l #$4, d0 */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x02ADFC swap d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0x0010u));         /* 0x02ADFE addi.w #$10, d0 */
    r->d[0] = d0;
    r->a[7] += 4u;                                                 /* 0x02AE02 rts */
}

int Kk_034ED2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x00034ED8u);                                  /* 0x034ED2 jsr $2add8.l */
    sKk_02ADD8(m, r);

    wr16(m, a2 + 0x132u, (uint16_t)r->d[0]);                       /* 0x034ED8 move.w d0, $132(a2) */
    r->d[0] = set_word(r->d[0], 0x0008u);                          /* 0x034EDC move.w #$8, d0 */

    push_long(m, r, 0x00034EE6u);                                  /* 0x034EE0 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) {
        return -1;
    }

    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a2 + 0x132u)) { /* 0x034EE6..0x034EEA cmp.w $132(a2), d0 ; blt.w $34ef4 */
        r->d[0] = set_word(r->d[0], 0u);                           /* 0x034EF4 clr.w d0 */
        r->sr = (uint16_t)((r->sr & 0xFFF0u) | 4u);                  /* its flags: a beq / bmi after the rts reads them */
    } else {
        r->d[0] = set_word(r->d[0], 0xFFFFu);                      /* 0x034EEE move.w #$ffff, d0 */
        r->sr = (uint16_t)((r->sr & 0xFFF0u) | 8u);                  /* its flags: a beq / bmi after the rts reads them */
    }
    r->a[7] += 4u;                                                 /* 0x034EF2/0x034EF6 rts */
    return 0;
}
