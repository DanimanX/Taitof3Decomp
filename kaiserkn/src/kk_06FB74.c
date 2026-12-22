/* ROM 0x06FB74: clamp D2.l to 99 and emit two tile-map longs descending from A0 (blank tens if 0, else ASCII digits via Kk_04811C). */
#include "kk_auto.h"

int Kk_06FB74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d2 = r->d[2];
    uint16_t tens, units;

    push_long(m, r, d2);                                           /* 0x06FB74 move.l d2,-(a7) */
    if (d2 > 0x00000063u) {                                        /* 0x06FB76..0x06FB7C cmpi.l #$63,d2 ; bls.b $6fb80 */
        d2 = 0x00000063u;                                          /* 0x06FB7E moveq #$63,d2 */
    }
    tens = (uint16_t)(d2 / 10u);                                   /* 0x06FB80 divu.w #$a,d2 */
    units = (uint16_t)(d2 % 10u);
    if (tens == 0u) {                                              /* 0x06FB84..0x06FB86 tst.w d2 ; bne.b $6fb8c */
        r->a[0] -= 4u;                                             /* 0x06FB88 clr.l -(a0) */
        wr32(m, r->a[0], 0u);                                      /* 0x06FB8A bra.b $6fb98 */
    } else {
        r->d[0] = set_word(r->d[0], (uint16_t)(tens + 0x0030u));   /* 0x06FB8C..0x06FB8E move.w d2,d0 ; addi.w #$30,d0 */
        push_long(m, r, 0x0006FB98u);                              /* 0x06FB92 jsr $4811c.l */
        if (Kk_04811C(m, r) < 0) {
            return -1;
        }
    }

    r->d[2] = rd32(m, r->a[7]);                                    /* 0x06FB9C move.l (a7)+,d2 */
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)(units + 0x0030u));      /* 0x06FB98..0x06FB9E swap d2 ; move.w d2,d0 ; addi.w #$30,d0 */
    return Kk_04811C(m, r);                                        /* 0x06FBA2 jmp $4811c.l */
}
