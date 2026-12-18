/* ROM 0x055212: allocate a palette fade task (D0=0x9C00001F, D1=0x13030020, A0=0x0A4780) via 0x0028AA. */
#include "kk_auto.h"

int Kk_055212(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x9C00001Fu;                                         /* 0x055212 move.l #$9c00001f,d0 */
    r->d[1] = 0x13030020u;                                         /* 0x055218 move.l #$13030020,d1 */
    r->a[0] = 0x000A2F80u + 0x1800u;                               /* 0x05521E..0x055224 lea.l $a2f80.l,a0 ; adda.w #$1800,a0 */

    push_long(m, r, 0x0005522Eu);                                  /* 0x055228 jsr $28aa.l */
    if (Kk_0028AA(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x05522E rts */
    return 0;
}
