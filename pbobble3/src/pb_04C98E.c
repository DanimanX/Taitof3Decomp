/* ROM 0x04C98E: UNVERIFIED (in unver_ok.tsv, inj.py gives 0 pairs; calls Pb_04C9A2 which calls ROM data table 0x12C2B6): save A0, load palette-table base 0x0118CE into A0, call Pb_04C9A2, restore A0. */
#include "pb_auto.h"

int Pb_04C98E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    int rc;

    r->a[7] = save_sp;                              /* 0x04C98E movem.l a0, -(a7) */
    wr32(m, save_sp, r->a[0]);

    r->a[0] = 0x000118CEu;                          /* 0x04C992 lea.l $118ce.l, a0 */
    push_long(m, r, 0x0004C99Cu);                   /* 0x04C998 bsr.w $4c9a2 */
    if ((rc = Pb_04C9A2(m, r)) < 0) {
        return rc;
    }

    r->a[0] = rd32(m, save_sp);                     /* 0x04C99C movem.l (a7)+, a0 */
    r->a[7] = sp + 4u;                              /* 0x04C9A0 rts */
    return 0;
}
