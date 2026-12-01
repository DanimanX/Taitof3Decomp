/* ROM 0x0C2A0C: predicate — set D0.w to 0xFFFF when the 16-bit field at
 * A4+0x38 is zero, else 0x0000 (tst.w / seq.b / ext.w), leaving D0's high
 * word and every other register untouched:
 *
 *   0C2A0C  tst.w    $38(a4)
 *   0C2A10  seq.b    d0          ; byte := 0xFF if Z, else 0x00
 *   0C2A12  ext.w    d0          ; sign-extend: 0xFFFF / 0x0000
 *   0C2A14  rts
 */
#include "ea_auto.h"

int Ea_0C2A0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t v;
    uint32_t w;

    v = rd16(m, a4 + 0x38u);                       /* 0x0C2A0C tst.w $38(a4) */

    w = (v == 0u) ? 0xFFFFu : 0x0000u;             /* 0x0C2A10 seq.b d0 */
                                                    /* 0x0C2A12 ext.w d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | (w ? 0x0008u : 0x0004u));

    r->a[7] = r->a[7] + 4u;                         /* 0x0C2A14 rts */
    return 0;
}
