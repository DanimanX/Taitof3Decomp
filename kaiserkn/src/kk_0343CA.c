/* ROM 0x0343CA: load A0=0x0345B6, call Kk_034758, and tail-branch to 0x0337C8. */
#include "kk_auto.h"

int Kk_0343CA(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x0343D6u) goto L_0343D6;                           /* back from the call, which yielded */
    r->a[0] = 0x000345B6u;                                         /* 0x0343CA lea.l $345b6.l, a0 */
    push_long(m, r, 0x000343D6u);                                  /* 0x0343D0 jsr $34758.l */
    r->pc = 0x034758u;
    if (Kk_034758(m, r) < 0) return -1;
    if (r->pc != 0x0343D6u) return 0;                              /* waiting (0x000A86), or gone to another routine */
L_0343D6:
    r->pc = 0x000337C8u;                                           /* 0x0343D6 bra.w $337c8 */
    return 0;
}
