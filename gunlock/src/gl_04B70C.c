/* ROM 0x04B70C: step the byte in D0.b toward the target D2.b by at most D1.b
 * (D3.b = remaining distance; D1.b keeps its sign-flipped value when the
 * target is behind). Returns D0.b = target when the step reaches or passes it.
 *
 *   04B70C  D3.b = D2.b - D0.b
 *   04B710  bpl -> 0x04B71A ; else D1.b = -D1.b
 *   04B71A  tst.b D1.b ; bmi 0x04B726
 *   04B71E  D3.b <= D1.b (unsigned) -> D0.b = D2.b ; else D0.b += D1.b ; rts
 *   04B726  D1.b = -D1.b ; D3.b = -D3.b ; D3.b <= D1.b -> D0.b = D2.b
 *           else D0.b -= D1.b ; rts
 *   (0x04B716..0x04B719 is dead code after the bra at 0x04B714)
 */
#include "gl_auto.h"

int Gl_04B70C(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0 = (uint8_t)r->d[0];
    uint8_t d1 = (uint8_t)r->d[1];
    uint8_t d2 = (uint8_t)r->d[2];
    uint8_t d3;

    (void)m;
    d3 = (uint8_t)(d2 - d0);                       /* 0x04B70C/0x04B70E */
    if (d3 & 0x80u)                                /* 0x04B710 bpl.b $4b71a */
        d1 = (uint8_t)(0u - d1);                   /* 0x04B712 neg.b d1 */

    if (d1 & 0x80u) {                              /* 0x04B71A tst.b d1 ; bmi */
        d1 = (uint8_t)(0u - d1);                   /* 0x04B726 neg.b d1 */
        d3 = (uint8_t)(0u - d3);                   /* 0x04B728 neg.b d3 */
        if (d3 <= d1)                              /* 0x04B72A/0x04B72C bls.b $4b732 */
            d0 = d2;                               /* 0x04B732 move.b d2,d0 */
        else
            d0 = (uint8_t)(d0 - d1);               /* 0x04B72E sub.b d1,d0 */
    } else {
        if (d3 <= d1)                              /* 0x04B71E/0x04B720 bls.b $4b732 */
            d0 = d2;                               /* 0x04B732 move.b d2,d0 */
        else
            d0 = (uint8_t)(d0 + d1);               /* 0x04B722 add.b d1,d0 */
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1;
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3;
    r->a[7] += 4u;                                 /* 0x04B724/0x04B730/0x04B734 rts */
    return 0;
}
