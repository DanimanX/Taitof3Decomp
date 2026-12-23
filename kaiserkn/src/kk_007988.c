/* ROM 0x007988: return -1 (unused copy of the failure exit of the routine before it). */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_007988(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0xFFFFFFFFu;                                           /* 0x007988 moveq #$ff, d0 */
    return rts(m, r);                                                /* 0x00798A rts */
}
