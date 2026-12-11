/* ROM 0x06EFF0: tail-jump to boss phase 5 handler 0x0705A4. */
#include "gl_auto.h"

int Gl_06EFF0(const f3mem_t *m, f3regs_t *r)
{
    return Gl_0705A4(m, r);                             /* 0x06EFF0 bra.w $705a4 */
}
