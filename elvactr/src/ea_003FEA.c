/* ROM 0x003FEA: run the object body at 0x3FF4, then re-arm the object's script
 * loop through the shared tail at 0x3FB6.
 *
 *   003FEA  bsr.w  $3ff4
 *   003FEE  bra.b  $3fb6
 *   003FB6  lea.l  $3fbe(pc),a6
 *   003FBA  move.l a6,(a4)
 *   003FBC  rts */
#include "ea_auto.h"

int Ea_003FEA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];

    push_long(m, r, 0x00003FEEu);                  /* 0x003FEA bsr.w $3ff4 */
    if (Ea_003FF4(m, r) < 0)
        return -1;

    r->a[6] = 0x00003FBEu;                         /* 0x003FB6 lea.l $3fbe(pc),a6 */
    wr32(m, r->a[4], r->a[6]);                     /* 0x003FBA move.l a6,(a4) */
    r->a[7] = sp + 4u;                             /* 0x003FBC rts */
    return 0;
}
