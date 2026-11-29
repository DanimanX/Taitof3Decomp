/* ROM 0x0B01AA: stop the A4 entity — the horizontal direction/speed word at
 * 0x52(A4) is set to 0 and the routine returns.
 *
 *   0B01AA  move.w #0,D0
 *   0B01AE  bra.b  0B016C        ; shared tail, skips the tst.w 0xAC(A4) flip
 *   0B016C  move.w D0,0x52(A4)
 *   0B0170  rts
 *
 * Only the low word of D0 and the word at 0x52(A4) change; A4 and every other
 * register are untouched. */
#include "ea_auto.h"

int Ea_0B01AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0u;   /* 0x0B01AA move.w #0,D0 */

    wr16(m, a4 + 0x0052u, (uint16_t)r->d[0]); /* 0x0B016C move.w D0,0x52(A4) */

    r->a[7] += 4u;                            /* 0x0B0170 rts */
    return 0;
}
