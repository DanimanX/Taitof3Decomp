/* ROM 0x0551D6: allocate a palette fade task (D0=0x83A0001F, D1=0x13020020, A0=0x0A2740) via 0x0028AA. */
#include "kk_auto.h"

int Kk_0551D6(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x83A0001Fu;                                         /* 0x0551D6 move.l #$83a0001f,d0 */
    r->d[1] = 0x13020020u;                                         /* 0x0551DC move.l #$13020020,d1 */
    r->a[0] = 0x000A2000u + 0x0740u;                               /* 0x0551E2..0x0551E8 lea.l $a2000.l,a0 ; adda.w #$740,a0 */

    push_long(m, r, 0x000551F2u);                                  /* 0x0551EC jsr $28aa.l */
    if (Kk_0028AA(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x0551F2 rts */
    return 0;
}
