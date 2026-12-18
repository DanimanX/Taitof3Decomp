/* ROM 0x055104: start palette fade task via 0x0028AA (D0=0x83A0001F, D1=0x13030020, A0=0x0A2740). */
#include "kk_auto.h"

int Kk_055104(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x83A0001Fu;                                         /* 0x055104 move.l #$83a0001f,d0 */
    r->d[1] = 0x13030020u;                                         /* 0x05510A move.l #$13030020,d1 */
    r->a[0] = 0x000A2000u + 0x0740u;                               /* 0x055110..0x055116 lea.l $a2000.l,a0 ; adda.w #$740,a0 */
    push_long(m, r, 0x00055120u);                                  /* 0x05511A jsr $28aa.l */
    if (Kk_0028AA(m, r) != 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x055120 rts */
    return 0;
}
