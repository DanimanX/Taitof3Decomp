/* ROM 0x055264: task with the handler list 0x05528C: goes on at 0x055310 */
#include "kk_auto.h"



int Kk_055264(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->a[0] = 0x0005528Cu;                                             /* 0x055264 lea.l $5528c(pc), a0 */
    r->d[0] = set_word(r->d[0], 0u);                                   /* 0x055268 clr.w d0 */
    r->d[1] = set_word(r->d[1], 0u);                                   /* 0x05526A clr.w d1 */
    r->d[2] = set_word(r->d[2], 0x000Au);                              /* 0x05526C move.w #$a, d2 */
    { r->pc = 0x00055310u; return 0; }                                 /* 0x055270 bra.w $55310 */
}
