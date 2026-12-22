/* ROM 0x017864: fighter move code reached through the jump table at 0x016B4C: 0x017864. */
#include "kk_auto.h"

int Kk_017864(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->pc = 0x00609Cu; return 0;                                       /* 0x017864 jmp $609c.w */
}
