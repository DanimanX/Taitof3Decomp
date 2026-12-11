/* ROM 0x000C44: call 0x000ED4, clear A5-0x7FFC (0x400004), and tail-jump to 0x00142C. */
#include "gl_auto.h"

int Gl_000C44(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000C48u);                     /* 0x000C44 jsr $000ED4 */
    if (Gl_000ED4(m, r) < 0)
        return -1;

    wr32(m, r->a[5] - 0x7FFCu, 0u);                 /* 0x000C48 clr.l -$7ffc(a5) */

    return Gl_00142C(m, r);                         /* 0x000C4C bra.w $00142C */
}
