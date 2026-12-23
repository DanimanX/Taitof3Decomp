/* ROM 0x0343DA: load A0=0x0345BC, call Kk_034758, and tail-branch to 0x0337C8. */
#include "kk_auto.h"

int Kk_0343DA(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x0343E6u) goto L_0343E6;                           /* back from the call, which yielded */
    r->a[0] = 0x000345BCu;                                         /* 0x0343DA lea.l $345bc.l, a0 */
    push_long(m, r, 0x000343E6u);                                  /* 0x0343E0 jsr $34758.l */
    r->pc = 0x034758u;
    if (Kk_034758(m, r) < 0) return -1;
    if (r->pc != 0x0343E6u) return 0;                              /* waiting (0x000A86), or gone to another routine */
L_0343E6:
    r->pc = 0x000337C8u;                                           /* 0x0343E6 bra.w $337c8 */
    return 0;
}
