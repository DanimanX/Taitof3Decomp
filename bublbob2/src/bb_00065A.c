/* ROM 0x00065A: check service/test switch bits (A5-0x7DC4 bits 1..3 active-low);
 * return if none pressed, otherwise enter the Line-A ($A045/$A00C/$A010) error screen. */
#include "bb_auto.h"

int Bb_00065A(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0 = rd8(m, r->a[5] - 0x7DC4u);    /* 0x00065A move.b -$7dc4(a5),d0 */

    d0 = (uint8_t)~d0;                          /* 0x00065E not.b d0 */
    d0 &= 0x0Eu;                                /* 0x000660 andi.b #$e,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    if (d0 != 0u)                               /* 0x000664 bne.b $668 */
        return -1;                              /* 0x000668 Line-A ($A045/$A00C/$A010) service error loop */

    r->a[7] += 4u;                              /* 0x000666 rts */
    return 0;
}
