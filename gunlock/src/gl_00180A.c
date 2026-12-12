/* ROM 0x00180A: synthetic entry at the displacement of BNE at 0x001808. */
#include "gl_auto.h"

int Gl_00180A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t dst = r->a[0] + 0x5555u;
    wr8(m, dst, rd8(m, dst) | 0x3Cu); /* 0x00180A */
    r->a[6] = 0x001816u;              /* 0x001810 */
    r->pc = 0x001870u;                /* 0x001814 */
    return 0;
}
