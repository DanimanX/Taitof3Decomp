/* ROM 0x04B6EA: word-space step clamp: D0 = (D2<<8) +/- D1, or D0 = D2<<8 when the
 * step would overshoot the target (|D2<<8 - D0| <= |D1|). */
#include "gl_auto.h"

int Gl_04B6EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint16_t step, cmpv;
    int negative = 0;

    (void)m;                                        /* no memory access in this routine */

    /* 0x04B6EA  lsl.w #$8,D2 : only the low word shifts, high word untouched */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 << 8);
    r->d[2] = d2;

    /* 0x04B6EC  move.w D2,D3 : low word only, high word of D3 is preserved */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)(d2 & 0xFFFFu);

    /* 0x04B6EE  sub.w D0,D3 : D3 = (D2<<8) - D0 (word) */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((d3 & 0xFFFFu) - (d0 & 0xFFFFu));
    r->d[3] = d3;

    /* 0x04B6F0  tst.w D1 ; 0x04B6F2  bmi.b $4B6FC */
    if ((int16_t)(uint16_t)(d1 & 0xFFFFu) < 0) {
        /* 0x04B6FC  neg.w D1 ; 0x04B6FE  neg.w D3 */
        step = (uint16_t)(0u - (uint16_t)(d1 & 0xFFFFu));
        cmpv = (uint16_t)(0u - (uint16_t)(d3 & 0xFFFFu));
        r->d[1] = (r->d[1] & 0xFFFF0000u) | step;
        d3 = (d3 & 0xFFFF0000u) | cmpv;
        r->d[3] = d3;
        negative = 1;
    } else {
        step = (uint16_t)(d1 & 0xFFFFu);
        cmpv = (uint16_t)(d3 & 0xFFFFu);
    }

    /* 0x04B6F4 cmp.w D1,D3 ; 0x04B6F6 bls.b $4B708   (unsigned: |D3| <= |D1|)
     * 0x04B700 cmp.w D1,D3 ; 0x04B702 bls.b $4B708   (same test on the negated pair) */
    if (cmpv <= step) {
        /* 0x04B708  move.w D2,D0 : clamp to the shifted target */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(d2 & 0xFFFFu);
    } else if (negative) {
        /* 0x04B704  sub.w D1,D0 : D1 already holds -D1, so this subtracts |D1| */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0xFFFFu) - step);
    } else {
        /* 0x04B6F8  add.w D1,D0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0xFFFFu) + step);
    }

    r->a[7] = sp + 4u;                              /* the rts pops the caller's PC */
    return 0;
}
