/* ROM 0x0059A0: clean up yield word arg, init D7=5, draw WAIT A MOMENT, and enter 0x0059C2. */
#include "gl_auto.h"

int Gl_0059A0(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                                      /* 0x0059A0 addq.l #$2, a7 */
    r->d[7] = 5u;                                       /* 0x0059A2 moveq #$5, d7 */
    r->d[1] = set_word(r->d[1], 0x4600u);              /* 0x0059A4 move.w #$4600, d1 */
    r->a[0] = 0x0061C0ACu;                              /* 0x0059A8 lea.l $61c0ac.l, a0 */
    push_long(m, r, 0x000059B4u);                       /* 0x0059AE jsr $24c2.l */
    if (Gl_0024C2(m, r) < 0)
        return -1;
    r->pc = 0x000059C2u;
    return 0;
}
