/* ROM 0x055444: call Kk_04817C with D0 = 0xA3E3 */
#include "kk_auto.h"

int Kk_055444(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xA3E3u;  /* 0x055444 move.w #$a3e3,d0 */

    push_long(m, r, 0x05544E);                     /* 0x055448 jsr $4817c */
    Kk_04817C(m, r);

    r->a[7] += 4;                                  /* 0x05544E rts */
    return 0;
}
