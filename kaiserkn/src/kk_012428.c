/* ROM 0x012428: fighter move code reached through the jump table at 0x012392: 0x012428. */
#include "kk_auto.h"

int Kk_012428(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->pc = 0x006640u; return 0;                                       /* 0x012428 jmp $6640.w */
}
