/* ROM 0x05517C: start palette fade task via 0x0028AA (D0=0x9100001F, D1=0x13020020, A0=0x0A3180). */
#include "kk_auto.h"

int Kk_05517C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x9100001Fu;                                         /* 0x05517C move.l #$9100001f,d0 */
    r->d[1] = 0x13020020u;                                         /* 0x055182 move.l #$13020020,d1 */
    r->a[0] = 0x000A2F80u + 0x0200u;                               /* 0x055188..0x05518E lea.l $a2f80.l,a0 ; adda.w #$200,a0 */
    push_long(m, r, 0x00055198u);                                  /* 0x055192 jsr $28aa.l */
    if (Kk_0028AA(m, r) != 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x055198 rts */
    return 0;
}
