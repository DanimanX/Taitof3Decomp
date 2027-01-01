/* ROM 0x00060C: test 0xE000 bytes of gfx/line RAM at 0x622000 via Pb_00072E, continuing to 0x000626. */
#include "pb_auto.h"

int Pb_00060C(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00622000u;                          /* 0x00060C lea.l $622000.l, a0 */
    r->a[1] = 0x000009B4u;                          /* 0x000612 lea.l $9b4(pc), a1 */
    r->d[0] = 0x0000E000u;                          /* 0x000616 move.l #$e000, d0 */
    r->a[6] = 0x00000626u;                          /* 0x00061C lea.l $626(pc), a6 */
    /* Capture stops at 0x000626 (F3_EXIT=000626 F3_INJECT_ABORT=1); SP stays at entry SP. */
    return Pb_00072E(m, r);                         /* 0x000620 jmp $72e.l */
}
