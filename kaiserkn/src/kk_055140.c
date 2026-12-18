/* ROM 0x055140: start palette fade task via 0x0028AA (D0=0x9800001F, D1=0x13030020, A0=0x0A3F80). */
#include "kk_auto.h"

int Kk_055140(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x9800001Fu;                                         /* 0x055140 move.l #$9800001f,d0 */
    r->d[1] = 0x13030020u;                                         /* 0x055146 move.l #$13030020,d1 */
    r->a[0] = 0x000A2F80u + 0x1000u;                               /* 0x05514C..0x055152 lea.l $a2f80.l,a0 ; adda.w #$1000,a0 */
    push_long(m, r, 0x0005515Cu);                                  /* 0x055156 jsr $28aa.l */
    if (Kk_0028AA(m, r) != 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x05515C rts */
    return 0;
}
