/* ROM 0x13691C: build one word from the byte at A5+0x3700 (<< 8, keep the
 * high byte, or 0x80) and repeat it once into the tile/sprite store at
 * 0x628430 (descending store at 0x6285D0 when A5-0x7EC2 is set). */
#include "ea_auto.h"

int Ea_13691C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2;

    d0 = set_word(r->d[0], rd16(m, a5 + 0x3700u));       /* 0x13691C */
    d0 = set_word(d0, (uint16_t)(((uint16_t)d0 << 8)));  /* 0x136920 lsl.w #8,d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0xFF00u)); /* 0x136922 andi.w #$ff00 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x0080u)); /* 0x136926 ori.w #$80 */

    if (rd16(m, a5 - 0x7EC2u) == 0u) {             /* 0x13692A tst.w -$7ec2(a5) */
        r->a[0] = 0x00628430u;                     /* 0x136932 lea.l $628430.l,a0 */
        d1 = set_word(r->d[1], 0u);                /* 0x136938 move.w #$0,d1 */
        d2 = set_word(r->d[2], (uint16_t)d0);      /* 0x13693C move.w d0,d2 */
        for (;;) {                                 /* 0x13693E move.w d2,(a0)+ */
            wr16(m, r->a[0], (uint16_t)d2);
            r->a[0] += 2u;
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u)); /* 0x136940 dbra d1 */
            if ((uint16_t)d1 == 0xFFFFu)
                break;
        }
    } else {                                       /* 0x13692E bne.w */
        r->a[0] = 0x006285D0u;                     /* 0x136948 lea.l $6285d0.l,a0 */
        d1 = set_word(r->d[1], 0u);                /* 0x13694E move.w #$0,d1 */
        d2 = set_word(r->d[2], (uint16_t)d0);      /* 0x136952 move.w d0,d2 */
        for (;;) {                                 /* 0x136954 move.w d2,-(a0) */
            r->a[0] -= 2u;
            wr16(m, r->a[0], (uint16_t)d2);
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u)); /* 0x136956 dbra d1 */
            if ((uint16_t)d1 == 0xFFFFu)
                break;
        }
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] += 4u;                                 /* 0x13695A rts */
    return 0;
}
