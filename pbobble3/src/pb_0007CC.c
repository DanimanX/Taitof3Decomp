/* ROM 0x0007CC: print RAM-test access-type string at A3 into word-wide text VRAM at 0x61C71E via Pb_00086C, continuing to 0x0007DC. */
#include "pb_auto.h"

int Pb_0007CC(const f3mem_t *m, f3regs_t *r)
{
    r->a[4] = 0x0061C71Eu;                          /* 0x0007CC lea.l $61c71e.l, a4 */
    r->a[6] = 0x000007DCu;                          /* 0x0007D2 lea.l $7dc(pc), a6 */
    /* Capture stops at 0x0007DC (F3_EXIT=0007DC F3_INJECT_ABORT=1); SP stays at entry SP. */
    return Pb_00086C(m, r);                         /* 0x0007D6 jmp $86c.l */
}
