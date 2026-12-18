/* ROM 0x02AC72: project opponent projectile (A3+0x2C or A3+0x30) position by D0.l frames and return delta (D0.w, D1.w) relative to fighter A2 (0x7FFF if inactive). */
#include "kk_auto.h"

int Kk_02AC72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t d0 = r->d[0];
    uint32_t d1;
    uint32_t a0 = rd32(m, a3 + 0x2Cu);                            /* 0x02AC72 movea.l $2c(a3), a0 */
    uint16_t d0w;
    uint16_t d1w;

    if ((int8_t)rd8(m, a0 + 1u) >= 0) {                            /* 0x02AC76..0x02AC7A tst.b $1(a0) ; bmi.b $2ac86 */
        a0 = rd32(m, a3 + 0x30u);                                  /* 0x02AC7C movea.l $30(a3), a0 */
        if ((int8_t)rd8(m, a0 + 1u) >= 0) {                        /* 0x02AC80..0x02AC84 tst.b $1(a0) ; bpl.b $2ac68 */
            r->a[0] = a0;
            r->d[0] = set_word(d0, 0x7FFFu);                       /* 0x02AC68 move.w #$7fff, d0 */
            r->d[1] = set_word(r->d[1], 0x7FFFu);                  /* 0x02AC6C move.w #$7fff, d1 */
            r->a[7] += 4u;                                         /* 0x02AC70 rts */
            return 0;
        }
    }

    d1 = d0;                                                       /* 0x02AC86 move.l d0, d1 */
    d0 = (uint32_t)((int64_t)(int32_t)d0 * (int64_t)(int32_t)rd32(m, a0 + 0x34u)); /* 0x02AC88 muls.l $34(a0), d0 */
    d1 = (uint32_t)((int64_t)(int32_t)d1 * (int64_t)(int32_t)rd32(m, a0 + 0x3Cu)); /* 0x02AC8E muls.l $3c(a0), d1 */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x02AC94 swap d0 */
    d1 = (d1 << 16) | (d1 >> 16);                                  /* 0x02AC96 swap d1 */

    d0w = (uint16_t)(d0 + rd16(m, a0 + 4u) - rd16(m, a2 + 4u));    /* 0x02AC98..0x02AC9C add.w $4(a0),d0 ; sub.w $4(a2),d0 */
    if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                         /* 0x02ACA0..0x02ACA6 btst #0,$c(a2) ; beq.b $2acaa */
        d0w = (uint16_t)(-(int16_t)d0w);                           /* 0x02ACA8 neg.w d0 */
    }
    d1w = (uint16_t)(d1 + rd16(m, a0 + 8u) - rd16(m, a2 + 8u));    /* 0x02ACAA..0x02ACAE add.w $8(a0),d1 ; sub.w $8(a2),d1 */

    r->a[0] = a0;
    r->d[0] = set_word(d0, d0w);
    r->d[1] = set_word(d1, d1w);
    r->a[7] += 4u;                                                 /* 0x02ACB2 rts */
    return 0;
}
