/* ROM 0x001800: (mid-instruction entry inside 0x0017FE clr.b -$1e54(a5)) shift D4.l left by (D0 & 63) and decrement byte A5-0x1E5C. */
#include "kk_auto.h"

int Kk_001800(const f3mem_t *m, f3regs_t *r)
{
    uint32_t shift = r->d[0] & 63u;                                /* 0x001800 e1ac: lsl.l d0,d4 */
    uint32_t addr = r->a[5] - 0x1E5Cu;

    r->d[4] = (shift >= 32u) ? 0u : (r->d[4] << shift);
    wr8(m, addr, (uint8_t)(rd8(m, addr) - 1u));                    /* 0x001802 532d e1a4: subq.b #$1,-$1e5c(a5) */

    r->a[7] += 4u;                                                 /* 0x001806 4e75: rts */
    return 0;
}
