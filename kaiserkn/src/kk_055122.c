/* ROM 0x055122: start palette fade task via 0x0028AA (D0=0x83C0001F, D1=0x13030020, A0=0x0A2780). */
#include "kk_auto.h"

int Kk_055122(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x83C0001Fu;                                         /* 0x055122 move.l #$83c0001f,d0 */
    r->d[1] = 0x13030020u;                                         /* 0x055128 move.l #$13030020,d1 */
    r->a[0] = 0x000A2000u + 0x0780u;                               /* 0x05512E..0x055134 lea.l $a2000.l,a0 ; adda.w #$780,a0 */
    push_long(m, r, 0x0005513Eu);                                  /* 0x055138 jsr $28aa.l */
    if (Kk_0028AA(m, r) != 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x05513E rts */
    return 0;
}
