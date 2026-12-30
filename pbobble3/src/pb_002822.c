/* ROM 0x002822: test credit-pending flag A5-0x2420 and set low byte of D0 to 0xFF if zero else 0x00. */
#include "pb_auto.h"

int Pb_002822(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t flag = (rd16(m, a5 - 0x2420u) == 0u) ? 0xFFu : 0x00u; /* 0x002822..0x002826 tst.w -$2420(a5) ; seq.b d0 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)flag;
    r->a[7] += 4u;                                  /* 0x002828 rts */
    return 0;
}
