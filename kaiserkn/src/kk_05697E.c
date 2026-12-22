/* ROM 0x05697E: queue the text 0x0522F6 */
#include "kk_auto.h"



int Kk_05697E(const f3mem_t *m, f3regs_t *r)
{

    r->a[0] = 0x000522F6u;                                             /* 0x05697E lea.l $522f6(pc), a0 */
    r->d[0] = 0x1C00001Fu;                                             /* 0x056982 move.l #$1c00001f, d0 */
    push_long(m, r, 0x0005698Eu);                                      /* 0x056988 jsr $27fa.l */
    if (Kk_0027FA(m, r) < 0) return -1;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x05698E rts  */
    return 0;
}
