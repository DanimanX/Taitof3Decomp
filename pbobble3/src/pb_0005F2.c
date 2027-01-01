/* ROM 0x0005F2: test 0x1000 bytes of palette RAM at 0x620000 via Pb_00072E, continuing to 0x00060C. */
#include "pb_auto.h"

int Pb_0005F2(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00620000u;                          /* 0x0005F2 lea.l $620000.l, a0 */
    r->a[1] = 0x000009A1u;                          /* 0x0005F8 lea.l $9a1(pc), a1 */
    r->d[0] = 0x00001000u;                          /* 0x0005FC move.l #$1000, d0 */
    r->a[6] = 0x0000060Cu;                          /* 0x000602 lea.l $60c(pc), a6 */
    /* Capture stops at 0x00060C (F3_EXIT=00060C F3_INJECT_ABORT=1); SP stays at entry SP. */
    return Pb_00072E(m, r);                         /* 0x000606 jmp $72e.l */
}
