/* ROM 0x008780: Start the 20-tick countdown through its scheduler handoff. */
#include "gl_auto.h"

int Gl_008780(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 20u; /* 0x008780 */
    push_long(m, r, 0x8786u); /* 0x008782 */
    return Gl_008926(m, r);
}
