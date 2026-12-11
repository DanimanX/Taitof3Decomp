/* ROM 0x03C9BA: point A4 to A5+0x6220 and A0 to 0x03C9C8, then tail-call 0x02947A. */
#include "gl_auto.h"

int Gl_03C9BA(const f3mem_t *m, f3regs_t *r)
{
    r->a[4] = r->a[5] + 0x6220u;                /* 0x03C9BA lea.l $6220(a5),a4 */
    r->a[0] = 0x0003C9C8u;                      /* 0x03C9BE lea.l $3c9c8(pc),a0 */
    return Gl_02947A(m, r);                     /* 0x03C9C2 jmp $2947a.l */
}
