/* ROM 0x000640: test 0x1000 bytes of gfx RAM at 0x610000 via Pb_00072E, continuing to 0x00065A. */
#include "pb_auto.h"

int Pb_000640(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                          /* 0x000640 lea.l $610000.l, a0 */
    r->a[1] = 0x00000956u;                          /* 0x000646 lea.l $956(pc), a1 */
    r->d[0] = 0x00001000u;                          /* 0x00064A move.l #$1000, d0 */
    r->a[6] = 0x0000065Au;                          /* 0x000650 lea.l $65a(pc), a6 */
    /* Capture stops at 0x00065A (F3_EXIT=00065A F3_INJECT_ABORT=1); SP stays at entry SP. */
    return Pb_00072E(m, r);                         /* 0x000654 jmp $72e.l */
}
