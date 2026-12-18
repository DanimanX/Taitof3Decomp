/* ROM 0x044198: clear D4.w and fall through to 0x04419A. */
#include "kk_auto.h"

int Kk_044198(const f3mem_t *m, f3regs_t *r)
{
    r->d[4] &= 0xFFFF0000u;                                        /* 0x044198 clr.w d4 */
    return Kk_04419A(m, r);                                        /* fall through to 0x04419A */
}
