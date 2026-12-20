/* ROM 0x0627FC: return D4 = 1 */
#include "kk_auto.h"

int Kk_0627FC(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->d[4] = 1u;                                  /* 0x0627FC moveq #1,d4 */
    r->a[7] += 4u;                                 /* 0x0627FE rts */
    return 0;
}
