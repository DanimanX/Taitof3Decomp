/* ROM 0x0181BA: Initialize the sprite sequence and yield until the next tick. */
#include "gl_auto.h"

int Gl_0181BA(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 0x2A04u); /* 0x0181BA */
    r->d[1] = 0; /* 0x0181BE */
    r->a[0] = 0x1370Cu; /* 0x0181C0 */
    r->a[2] = 0x181F4u; /* 0x0181C6 */
    r->d[7] = 14u; /* 0x0181CA */
    push_word(m, r, 1u); /* 0x0181CC */
    push_long(m, r, 0x181D6u); /* 0x0181D0 */
    return Gl_0014F2(m, r);
}
