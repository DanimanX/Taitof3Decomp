/* ROM 0x013B30: fighter move code reached through the jump table at 0x013AA6: 0x013B30. */
#include "kk_auto.h"

int Kk_013B30(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->pc = 0x006640u; return 0;                                       /* 0x013B30 jmp $6640.w */
}
