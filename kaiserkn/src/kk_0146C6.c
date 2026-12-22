/* ROM 0x0146C6: fighter move code reached through the jump table at 0x013AA6: 0x0146C6. */
#include "kk_auto.h"

int Kk_0146C6(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->pc = 0x00609Cu; return 0;                                       /* 0x0146C6 jmp $609c.w */
}
