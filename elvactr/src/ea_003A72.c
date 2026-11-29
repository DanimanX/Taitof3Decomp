/* ROM 0x003A72: re-arm the object at A4 to its follow-up handler: A6 = 0x3A7A
 * (PC-relative, base = extension word 0x3A74) and the object's current-handler
 * slot (A4) = A6, so the scheduler/trampoline dispatches 0x3A7A next. */
#include "ea_auto.h"

int Ea_003A72(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = 0x003A7Au;              /* 0x003A72 lea.l $3a7a(pc),a6 */
    wr32(m, r->a[4], 0x003A7Au);      /* 0x003A76 move.l a6,(a4) */
    r->a[7] += 4u;                    /* 0x003A78 rts */
    return 0;
}
