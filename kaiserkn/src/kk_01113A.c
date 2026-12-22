/* ROM 0x01113A: fighter move code reached through the jump table at 0x0103E2: 0x01113A. */
#include "kk_auto.h"

int Kk_01113A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->pc = 0x00609Cu; return 0;                                       /* 0x01113A jmp $609c.w */
}
