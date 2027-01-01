/* ROM 0x000694: test 0x1000 bytes of RAM at A0 (0x613000) via Pb_00072E, continuing to 0x0006A8. */
#include "pb_auto.h"

int Pb_000694(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = 0x00000983u;                          /* 0x000694 lea.l $983(pc), a1 */
    r->d[0] = 0x00001000u;                          /* 0x000698 move.l #$1000, d0 */
    r->a[6] = 0x000006A8u;                          /* 0x00069E lea.l $6a8(pc), a6 */
    /* Capture stops at 0x0006A8 (F3_EXIT=0006A8 F3_INJECT_ABORT=1); SP stays at entry SP. */
    return Pb_00072E(m, r);                         /* 0x0006A2 jmp $72e.l */
}
