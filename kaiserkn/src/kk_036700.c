/* ROM 0x036700: clear word A2+0x138 and exit to 0x0337C8 */
#include "kk_auto.h"

int Kk_036700(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc != 0x036700u) return -1;

    wr16(m, r->a[2] + 0x138u, 0u);                 /* 0x036700 clr.w $138(a2) */
    r->pc = 0x0337C8u;                             /* 0x036704 bra.w $337c8 */
    return 0;
}
