/* ROM 0x0005E4: consume credits when P1 or P2 presses Start while inactive
 * (A5 = 0x410000). The checks themselves are Kk_00060C. */
#include "kk_auto.h"

int Kk_0005E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], pc = r->pc;
    int rc;

    if (rd8(m, a5 + 0x13CBu) != 0u) {                  /* 0x0005E4..0x0005E8 */
        r->a[7] += 4u;                                 /* 0x000744 rts */
        return 0;
    }
    if (rd8(m, a5 + 0x13C9u) != 0u ||                  /* 0x0005EC..0x0005F0 */
        rd8(m, a5 + 0x139Bu) != 0u ||                  /* 0x0005F4..0x0005F8 */
        rd8(m, a5 + 0x139Fu) != 0u) {                  /* 0x0005FC..0x000600 */
        r->pc = 0x000698u;
    } else {
        r->sr = (uint16_t)((r->sr & 0xFFF0u) | (rd16(m, 0x001FFFFEu) == 2u ? 4u : 0u)); /* 0x000604 cmpi.w #$2,$1ffffe.l */
        r->pc = 0x00060Cu;
    }
    rc = Kk_00060C(m, r);
    r->pc = pc;
    return rc;
}
