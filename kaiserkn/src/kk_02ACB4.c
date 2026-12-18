/* ROM 0x02ACB4: compute facing-signed X delta (D0.w) and Y delta (D1.w) to first active projectile A3+0x2C or A3+0x30; return 0x7FFF/0x7FFF if none active. */
#include "kk_auto.h"

int Kk_02ACB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a0;
    uint16_t d0w, d1w;

    a0 = rd32(m, a3 + 0x2Cu);                                      /* 0x02ACB4 movea.l $2c(a3),a0 */
    if ((rd8(m, a0 + 1u) & 0x80u) == 0u) {                         /* 0x02ACB8..0x02ACBC tst.b $1(a0) ; bmi.b $2acc8 */
        a0 = rd32(m, a3 + 0x30u);                                  /* 0x02ACBE movea.l $30(a3),a0 */
        if ((rd8(m, a0 + 1u) & 0x80u) == 0u) {                     /* 0x02ACC2..0x02ACC6 tst.b $1(a0) ; bpl.b $2ac68 */
            r->a[0] = a0;
            r->d[0] = set_word(r->d[0], 0x7FFFu);                  /* 0x02AC68 move.w #$7fff,d0 */
            r->d[1] = set_word(r->d[1], 0x7FFFu);                  /* 0x02AC6C move.w #$7fff,d1 */
            r->a[7] += 4u;                                         /* 0x02AC70 rts */
            return 0;
        }
    }

    r->a[0] = a0;
    d0w = (uint16_t)(rd16(m, a0 + 4u) - rd16(m, a2 + 4u));         /* 0x02ACC8..0x02ACCC move.w $4(a0),d0 ; sub.w $4(a2),d0 */
    if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                         /* 0x02ACD0..0x02ACD6 btst.b #0,$c(a2) ; beq.b $2acda */
        d0w = (uint16_t)(-(int16_t)d0w);                           /* 0x02ACD8 neg.w d0 */
    }
    r->d[0] = set_word(r->d[0], d0w);
    d1w = (uint16_t)(rd16(m, a0 + 8u) - rd16(m, a2 + 8u));         /* 0x02ACDA..0x02ACDE move.w $8(a0),d1 ; sub.w $8(a2),d1 */
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                                 /* 0x02ACE2 rts */
    return 0;
}
