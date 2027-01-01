/* ROM 0x0007C0: load font tiles to 0x61E000..0x61FFFF via Pb_005980, continuing to 0x0007CA. */
#include "pb_auto.h"

int Pb_0007C0(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = 0x000007CAu;                          /* 0x0007C0 lea.l $7ca(pc), a6 */
    /* Capture stops at 0x0007CA (F3_EXIT=0007CA F3_INJECT_ABORT=1); SP stays at entry SP. */
    return Pb_005980(m, r);                         /* 0x0007C4 jmp $5980.l */
}
