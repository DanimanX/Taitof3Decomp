/* ROM 0x012F46: fighter move code reached through the jump table at 0x012392: 0x012F46. */
#include "kk_auto.h"

int Kk_012F46(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->pc = 0x00609Cu; return 0;                                       /* 0x012F46 jmp $609c.w */
}
