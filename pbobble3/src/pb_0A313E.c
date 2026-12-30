/* ROM 0x0A313E: look up handler pointer A1 from table 0x0A3158 by unsigned word D0 (< 10), else fallback 0x0A3180. */
#include "pb_auto.h"

int Pb_0A313E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0_w = (uint16_t)r->d[0];

    if (d0_w < 0x000Au) {                           /* 0x0A313E..0x0A3142 cmpi.w #$a, d0 ; bcc.b $a3150 */
        r->a[1] = rd32(m, 0x000A3158u + (uint32_t)d0_w * 4u); /* 0x0A3144..0x0A314A */
        r->a[7] += 4u;                              /* 0x0A314E rts */
        return 0;
    }
    /* 0x0A3150 (no capture reaches it yet, not counted) */
    r->a[1] = 0x000A3180u;                          /* 0x0A3150 lea.l $a3180.l, a1 */
    r->a[7] += 4u;                                  /* 0x0A3156 rts */
    return 0;
}
