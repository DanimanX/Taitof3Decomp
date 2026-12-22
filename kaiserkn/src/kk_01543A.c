/* ROM 0x01543A: fighter move code reached through the jump table at 0x0153B2: 0x01543A. */
#include "kk_auto.h"

int Kk_01543A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->pc = 0x006640u; return 0;                                       /* 0x01543A jmp $6640.w */
}
