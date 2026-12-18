/* ROM 0x05515E: start palette fade task via 0x0028AA (D0=0x8660001F, D1=0x13030020, A0=0x0A2CC0). */
#include "kk_auto.h"

int Kk_05515E(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x8660001Fu;                                         /* 0x05515E move.l #$8660001f,d0 */
    r->d[1] = 0x13030020u;                                         /* 0x055164 move.l #$13030020,d1 */
    r->a[0] = 0x000A2000u + 0x0CC0u;                               /* 0x05516A..0x055170 lea.l $a2000.l,a0 ; adda.w #$cc0,a0 */
    push_long(m, r, 0x0005517Au);                                  /* 0x055174 jsr $28aa.l */
    if (Kk_0028AA(m, r) != 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x05517A rts */
    return 0;
}
