/* ROM 0x03A9A0: return -1 (0xFFFFFFFF) in D0. */
#include "kk_auto.h"

int Kk_03A9A0(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    /* 0x03A9A0  moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    /* 0x03A9A2  rts */
    r->a[7] += 4u;
    return 0;
}
