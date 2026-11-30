/* ROM 0x0EF230: sprite control word A5-0x7388 = 0x100, | 0x2000 when the
 * frame counter word A5-0x8000 is non-zero. */
#include "bb_auto.h"

int Bb_0EF230(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = 0u;                           /* 0x0EF230 clr.w d0 */

    if (rd16(m, r->a[5] - 0x8000u) != 0u)       /* 0x0EF232 tst.w ; beq */
        d0 |= 0x2000u;                          /* 0x0EF238 */
    d0 |= 0x0100u;                              /* 0x0EF23C */
    wr16(m, r->a[5] - 0x7388u, d0);             /* 0x0EF240 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] += 4u;                              /* 0x0EF244 rts */
    return 0;
}
