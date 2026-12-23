/* ROM 0x055230: parameters of a 9-line text (table 0x055240, D0 = D1 = 0) for the common routine 0x055310. */
#include "kk_auto.h"

int Kk_055230(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->a[0] = 0x055240u;                                               /* 0x055230 lea.l $55240(pc), a0 */
    r->d[0] = set_word(r->d[0], 0u);                                   /* 0x055234 clr.w d0 */
    r->d[1] = set_word(r->d[1], 0u);                                   /* 0x055236 clr.w d1 */
    r->d[2] = set_word(r->d[2], 0x0008u);                              /* 0x055238 move.w #$8, d2 */
    r->pc = 0x055310u; return 0;                                       /* 0x05523C bra.w $55310 */
}
