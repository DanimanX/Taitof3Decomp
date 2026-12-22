/* ROM 0x013B40: fighter move code reached through the jump table at 0x013AA6: 0x013B40. */
#include "kk_auto.h"

int Kk_013B40(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->pc = 0x005768u; return 0;                                       /* 0x013B40 jmp $5768.w */
}
