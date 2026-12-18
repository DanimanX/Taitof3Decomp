/* ROM 0x0550AA: start palette fade task via 0x0028AA (D0=0x06A0001F, D1=0x20880010, A0=0x0A2D40). */
#include "kk_auto.h"

int Kk_0550AA(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x06A0001Fu;                                         /* 0x0550AA move.l #$6a0001f,d0 */
    r->d[1] = 0x20880010u;                                         /* 0x0550B0 move.l #$20880010,d1 */
    r->a[0] = 0x000A2000u + 0x0D40u;                               /* 0x0550B6..0x0550BC lea.l $a2000.l,a0 ; adda.w #$d40,a0 */
    push_long(m, r, 0x000550C6u);                                  /* 0x0550C0 jsr $28aa.l */
    if (Kk_0028AA(m, r) != 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x0550C6 rts */
    return 0;
}
