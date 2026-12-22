/* ROM 0x016BD6: fighter move code reached through the jump table at 0x016B4C: 0x016BD6. */
#include "kk_auto.h"

int Kk_016BD6(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->pc = 0x006640u; return 0;                                       /* 0x016BD6 jmp $6640.w */
}
