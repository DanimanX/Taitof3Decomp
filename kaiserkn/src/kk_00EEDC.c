/* ROM 0x00EEDC: jump to the shared move 0x006640. */
#include "kk_auto.h"

int Kk_00EEDC(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->pc = 0x006640u; return 0;                                       /* 0x00EEDC jmp $6640.w */
}
