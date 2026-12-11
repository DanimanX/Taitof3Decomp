/* ROM 0x03C1F8: install particle tick handler 0x03C200 at A4+4 and fall through to 0x03C200. */
#include "gl_auto.h"

int Gl_03C1F8(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 4u, 0x0003C200u);         /* 0x03C1F8 move.l #$3c200,$4(a4) */
    return Gl_03C200(m, r);                     /* fall through to 0x03C200 */
}
