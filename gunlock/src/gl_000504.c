/* ROM 0x000504: Run the boot RAM and palette tests with continuation at 0x00050E. */
#include "gl_auto.h"

int Gl_000504(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00050E; /* 0x000504 */
    return Gl_0017C4(m,r); /* 0x000508 */
}
