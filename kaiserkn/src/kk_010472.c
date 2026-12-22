/* ROM 0x010472: fighter move code reached through the jump table at 0x0103E2: 0x010472. */
#include "kk_auto.h"

int Kk_010472(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->pc = 0x006640u; return 0;                                       /* 0x010472 jmp $6640.w */
}
