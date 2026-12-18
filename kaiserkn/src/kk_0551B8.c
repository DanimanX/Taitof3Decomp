/* ROM 0x0551B8: allocate a palette fade task (D0=0x9C00001F, D1=0x13020020, A0=0x0A6780) via 0x0028AA. */
#include "kk_auto.h"

int Kk_0551B8(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x9C00001Fu;                                         /* 0x0551B8 move.l #$9c00001f,d0 */
    r->d[1] = 0x13020020u;                                         /* 0x0551BE move.l #$13020020,d1 */
    r->a[0] = 0x000A2F80u + 0x3800u;                               /* 0x0551C4..0x0551CA lea.l $a2f80.l,a0 ; adda.w #$3800,a0 */

    push_long(m, r, 0x000551D4u);                                  /* 0x0551CE jsr $28aa.l */
    if (Kk_0028AA(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x0551D4 rts */
    return 0;
}
