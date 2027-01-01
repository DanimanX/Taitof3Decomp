/* ROM 0x000674: test 0x1000 bytes of gfx/tilemap RAM at 0x612000 via Pb_00072E, continuing to 0x00068E. */
#include "pb_auto.h"

int Pb_000674(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00612000u;                          /* 0x000674 lea.l $612000.l, a0 */
    r->a[1] = 0x00000974u;                          /* 0x00067A lea.l $974(pc), a1 */
    r->d[0] = 0x00001000u;                          /* 0x00067E move.l #$1000, d0 */
    r->a[6] = 0x0000068Eu;                          /* 0x000684 lea.l $68e(pc), a6 */
    /* Capture stops at 0x00068E (F3_EXIT=00068E F3_INJECT_ABORT=1); SP stays at entry SP. */
    return Pb_00072E(m, r);                         /* 0x000688 jmp $72e.l */
}
