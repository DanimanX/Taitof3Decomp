/* ROM 0x0006C2: test 0x1000 bytes of gfx/tilemap RAM at 0x621000 via Pb_00072E, continuing to 0x0006DC. */
#include "pb_auto.h"

int Pb_0006C2(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00621000u;                          /* 0x0006C2 lea.l $621000.l, a0 */
    r->a[1] = 0x000009C8u;                          /* 0x0006C8 lea.l $9c8(pc), a1 */
    r->d[0] = 0x00001000u;                          /* 0x0006CC move.l #$1000, d0 */
    r->a[6] = 0x000006DCu;                          /* 0x0006D2 lea.l $6dc(pc), a6 */
    /* Capture stops at 0x0006DC (F3_EXIT=0006DC F3_INJECT_ABORT=1); SP stays at entry SP. */
    return Pb_00072E(m, r);                         /* 0x0006D6 jmp $72e.l */
}
