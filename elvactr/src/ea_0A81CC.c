/* ROM 0x0A81CC: set the object's horizontal step at A4+0x52 from its facing
 * flag A4+0xAC: -8 walking left, +8 walking right.
 *
 *   0A81CC  move.w #$fff8,d0
 *   0A81D0  tst.w $ac(a4) ; beq.b $a81d8
 *   0A81D6  neg.w d0
 *   0A81D8  move.w d0,$52(a4)
 *   0A81DC  rts
 *
 * Only the low word of D0 changes. */
#include "ea_auto.h"

int Ea_0A81CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | 0xFFF8u; /* 0x0A81CC */

    if (rd16(m, a4 + 0x00ACu) != 0u)                 /* 0x0A81D0 tst.w ; beq */
        d0 = (d0 & 0xFFFF0000u) | 0x0008u;           /* 0x0A81D6 neg.w */
    r->d[0] = d0;

    wr16(m, a4 + 0x0052u, (uint16_t)d0);             /* 0x0A81D8 */
    r->a[7] += 4u;                                   /* 0x0A81DC rts */
    return 0;
}
