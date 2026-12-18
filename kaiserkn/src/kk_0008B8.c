/* ROM 0x0008B8: set (a1).w and (a3).w to 0xFFFF and return D0 = 0xFFFFFFFF. */
#include "kk_auto.h"

int Kk_0008B8(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0xFFFFFFFFu;                                         /* 0x0008B8 moveq #$ff,d0 */
    wr16(m, r->a[1], 0xFFFFu);                                     /* 0x0008BA move.w d0,(a1) */
    wr16(m, r->a[3], 0xFFFFu);                                     /* 0x0008BC move.w d0,(a3) */
    r->a[7] += 4u;                                                 /* 0x0008BE rts */
    return 0;
}
