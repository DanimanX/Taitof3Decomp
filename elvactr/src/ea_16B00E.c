/* ROM 0x16B00E: zero the two in-flight reference counters at A5+0x4DFC
 * (0x40CDFC) and A5+0x4E02 (0x40CE02).  The teardown task at 0x3DD4 wipes
 * and rebuilds the object list and then calls this, so both counters start
 * at 0 again; the entry at 0x16B416 reads 0x4E02 to decide whether any
 * object still holds a reference.
 *
 *   16B00E  clr.w   0x4DFC(A5)
 *   16B012  clr.w   0x4E02(A5)
 *   16B016  rts
 *
 * Nothing else is touched: every register is left as it was and only those
 * two words change. */
#include "ea_auto.h"

int Ea_16B00E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x4DFCu, 0u);                     /* 0x16B00E clr.w $4dfc(a5) */
    wr16(m, a5 + 0x4E02u, 0u);                     /* 0x16B012 clr.w $4e02(a5) */

    r->a[7] += 4u;                                 /* 0x16B016 rts pops the caller's PC */
    return 0;
}
