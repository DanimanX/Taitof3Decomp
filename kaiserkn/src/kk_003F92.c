/* ROM 0x003F92: a lone rts after the jmp at 0x003F8E; nothing reaches it. */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_003F92(const f3mem_t *m, f3regs_t *r)
{
    return rts(m, r);                                                /* 0x003F92 rts */
}
