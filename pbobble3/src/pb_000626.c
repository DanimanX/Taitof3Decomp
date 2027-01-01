/* ROM 0x000626: test 0x10000 bytes of object RAM at 0x600000 via Pb_00072E, continuing to 0x000640. */
#include "pb_auto.h"

int Pb_000626(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00600000u;                          /* 0x000626 lea.l $600000.l, a0 */
    r->a[1] = 0x00000945u;                          /* 0x00062C lea.l $945(pc), a1 */
    r->d[0] = 0x00010000u;                          /* 0x000630 move.l #$10000, d0 */
    r->a[6] = 0x00000640u;                          /* 0x000636 lea.l $640(pc), a6 */
    /* Capture stops at 0x000640 (F3_EXIT=000640 F3_INJECT_ABORT=1); SP stays at entry SP. */
    return Pb_00072E(m, r);                         /* 0x00063A jmp $72e.l */
}
