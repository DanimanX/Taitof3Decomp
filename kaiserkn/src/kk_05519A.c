/* ROM 0x05519A: allocate a palette fade task (D0=0x9120001F, D1=0x13020020, A0=0x0A31C0) via 0x0028AA. */
#include "kk_auto.h"

int Kk_05519A(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x9120001Fu;                                         /* 0x05519A move.l #$9120001f,d0 */
    r->d[1] = 0x13020020u;                                         /* 0x0551A0 move.l #$13020020,d1 */
    r->a[0] = 0x000A2F80u + 0x0240u;                               /* 0x0551A6..0x0551AC lea.l $a2f80.l,a0 ; adda.w #$240,a0 */

    push_long(m, r, 0x000551B6u);                                  /* 0x0551B0 jsr $28aa.l */
    if (Kk_0028AA(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x0551B6 rts */
    return 0;
}
