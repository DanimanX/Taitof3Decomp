/* ROM 0x03C07A: install particle tick handler 0x03C082 at A4+4 and fall through to 0x03C082. */
#include "gl_auto.h"

int Gl_03C07A(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 4u, 0x0003C082u);         /* 0x03C07A move.l #$3c082,$4(a4) */
    return Gl_03C082(m, r);                     /* fall through to 0x03C082 */
}
