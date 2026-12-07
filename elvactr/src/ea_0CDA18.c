/* ROM 0x0CDA18: run one step of the elevator-car object at A4 via 0x0CDE96,
 * then re-arm the object at 0x0CDA24.
 *
 *   0CDA18  bsr.w    $cde96
 *   0CDA1C  move.l   #$cda24, (a4)
 *   0CDA22  rts
 */
#include "ea_auto.h"

int Ea_0CDA18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];

    /* 0x0CDA18 bsr.w $cde96 */
    push_long(m, r, 0x0CDA1Cu);
    Ea_0CDE96(m, r);

    /* 0x0CDA1C move.l #$cda24,(a4) ; 0x0CDA22 rts */
    wr32(m, a4, 0x000CDA24u);
    r->a[7] = sp + 4u;
    return 0;
}
