/* ROM 0x008080: thunk (jmp $9264) into the service-menu task; segment up to its first frame wait. */
#include "kk_auto.h"

int Kk_008080(const f3mem_t *m, f3regs_t *r)
{
    return (r->pc = 0x009264u, Kk_009264(m, r));                                    /* 0x008080 jmp $9264(pc) */
}
