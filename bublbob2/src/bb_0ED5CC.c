/* ROM 0x0ED5CC: credits available in D0: in free play (A5-0x7DA6 == 0)
 * D0.b = 0xFF when no credit screen (A5-0x7DDE) is up, else 0; otherwise
 * D0.w = credits minus the cost A5-0x7DD4 when that is positive and no
 * credit screen is up, else D0 = 0. */
#include "bb_auto.h"

int Bb_0ED5CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 - 0x7DA6u);       /* 0x0ED5CC move.w */

    if (d0 == 0u) {                            /* 0x0ED5D0 beq 0x0ED5E2 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (rd16(m, a5 - 0x7DDEu) == 0u ? 0xFFu : 0u); /* 0x0ED5E2 seq */
    } else {
        uint16_t c = rd16(m, a5 - 0x7DD4u), v = (uint16_t)(d0 - c); /* 0x0ED5D2 sub.w */
        int n = (v & 0x8000u) != 0, ovf = (((d0 ^ c) & (d0 ^ v)) & 0x8000u) != 0;

        if (v == 0u || n != ovf || rd16(m, a5 - 0x7DDEu) != 0u) /* ble 0x0ED5DE ; 0x0ED5D8 tst.w ; beq 0x0ED5E0 */
            r->d[0] = 0u;                      /* 0x0ED5DE moveq #0 */
        else
            r->d[0] = (r->d[0] & 0xFFFF0000u) | v;
    }
    r->a[7] += 4u;                             /* 0x0ED5E8 rts */
    return 0;
}
