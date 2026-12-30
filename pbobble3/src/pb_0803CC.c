/* ROM 0x0803CC: per-frame hook; check fatal/test flags via Pb_080486 and draw status text via Pb_0803D6. */
#include "pb_auto.h"

int Pb_0803CC(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x000803D0u);                   /* 0x0803CC bsr.w $80486 */
    if ((rc = Pb_080486(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x0804FA rts (Pb_080486 stops before rts) */

    push_long(m, r, 0x000803D4u);                   /* 0x0803D0 bsr.w $803d6 */
    if ((rc = Pb_0803D6(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x0803D4 rts */
    return 0;
}
