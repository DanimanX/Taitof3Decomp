/* ROM 0x04B9BA: compute fixed-point step count in D0 for Y coordinate D0.w and step D1.l, flipping around 0xE7 when A5-0x628 is nonzero. */
#include "pb_auto.h"

int Pb_04B9BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint16_t flip = rd16(m, a5 - 0x0628u);

    push_long(m, r, d2);                            /* 0x04B9BA movem.l d2, -(a7) */

    if (flip == 0u) {                               /* 0x04B9BE..0x04B9C2 tst.w -$628(a5) ; bne.b $4b9c8 */
        d2 = set_word(d2, (uint16_t)d0);            /* 0x04B9C4 move.w d0, d2 */
    } else {
        uint16_t w = (uint16_t)(0x00E7u - (uint16_t)d0); /* 0x04B9C8..0x04B9CC move.w #$e7, d2 ; sub.w d0, d2 */
        d2 = set_word(d2, w);
        d0 = set_word(d0, w);                       /* 0x04B9CE move.w d2, d0 */
    }

    d0 = (uint32_t)(int32_t)(int16_t)d0;            /* 0x04B9D0 ext.l d0 */
    d2 = (d2 << 16) | (d2 >> 16);                   /* 0x04B9D2 swap d2 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u)); /* 0x04B9D4 addq.w #$1, d0 */
    d0 = d0 * d1;                                   /* 0x04B9D6 mulu.l d1, d0 */
    d0 = d0 - d2;                                   /* 0x04B9DA sub.l d2, d0 */
    if (d1 != 0u) {                                 /* 0x04B9DC divu.l d1, d0 */
        d0 = d0 / d1;
    }

    if (rd16(m, a5 - 0x0628u) != 0u) {              /* 0x04B9E0..0x04B9E4 tst.w -$628(a5) ; beq.b $4b9e8 */
        d0 = set_word(d0, (uint16_t)(-(int16_t)(uint16_t)d0)); /* 0x04B9E6 neg.w d0 */
    }

    r->d[0] = d0;
    r->d[2] = rd32(m, r->a[7]);                     /* 0x04B9E8 movem.l (a7)+, d2 */
    r->a[7] = sp + 4u;                              /* 0x04B9EC rts */
    return 0;
}
