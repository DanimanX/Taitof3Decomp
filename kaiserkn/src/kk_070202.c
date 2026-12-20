/* ROM 0x070202: D0.b = -(D0.b + 0x80), D1 = byte at (A0) << 4 */
#include "kk_auto.h"

int Kk_070202(const f3mem_t *m, f3regs_t *r)
{
    uint8_t b = (uint8_t)(0u - (uint8_t)(r->d[0] + 0x80u)); /* 0x070202..0x070206 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    r->d[1] = (uint32_t)rd8(m, r->a[0]) << 4;               /* 0x070208..0x07020C */
    r->a[7] += 4u;                                          /* 0x07020E rts */
    return 0;
}
