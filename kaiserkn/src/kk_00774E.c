/* ROM 0x00774E: compute forward X distance in d0.w to active projectile of target (a2+0x6C), or 0x7FFF. */
#include "kk_auto.h"

int Kk_00774E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t target = rd32(m, a2 + 0x6Cu);
    uint32_t a0 = rd32(m, target + 0x2Cu);                          /* 0x00774E movea.l ([$6c,a2],$2c),a0 */
    uint16_t d0_w;

    if ((rd8(m, a0 + 1u) & 0x80u) == 0u) {                         /* 0x007756 tst.b $1(a0) ; 0x00775A bmi.b $776a */
        a0 = rd32(m, target + 0x30u);                              /* 0x00775C movea.l ([$6c,a2],$30),a0 */
        if ((rd8(m, a0 + 1u) & 0x80u) == 0u) {                     /* 0x007764 tst.b $1(a0) ; 0x007768 bpl.b $778c */
            d0_w = 0x7FFFu;                                        /* 0x00778C move.w #$7fff,d0 */
            r->a[0] = a0;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;
            r->a[7] += 4u;                                         /* 0x007790 rts */
            return 0;
        }
    }

    {
        uint16_t self_x = rd16(m, a2 + 4u);                        /* 0x00776A move.w $4(a2),d0 */
        uint16_t proj_x = rd16(m, a0 + 4u);
        d0_w = (uint16_t)(self_x - proj_x);                        /* 0x00776E sub.w $4(a0),d0 */
        if (d0_w != 0u) {                                          /* 0x007772 beq.b $7790 */
            if ((int16_t)self_x > (int16_t)proj_x) {               /* 0x007774 bgt.b $7782 */
                if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u)            /* 0x007782 btst.b #$0,$c(a2) ; 0x007788 beq.b $778c */
                    d0_w = 0x7FFFu;                                /* 0x00778C move.w #$7fff,d0 */
            } else {
                if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u)            /* 0x007776 btst.b #$0,$c(a2) ; 0x00777C bne.b $778c */
                    d0_w = 0x7FFFu;                                /* 0x00778C move.w #$7fff,d0 */
                else
                    d0_w = (uint16_t)(-(int16_t)d0_w);             /* 0x00777E neg.w d0 */
            }
        }
    }

    r->a[0] = a0;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;
    r->a[7] += 4u;                                                 /* 0x007780 / 0x00778A / 0x007790 rts */
    return 0;
}
