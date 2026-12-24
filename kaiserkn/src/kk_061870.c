/* ROM 0x061870: step sprite animation slot 2 (D0=0x20040, D4=0, D1.b=0xFF) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_061870(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x00020040u;                                         /* 0x061870 move.l #$20040,d0 */
    r->d[4] = 0u;                                                  /* 0x061876 moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x000000FFu;               /* 0x061878 move.b #$ff,d1 */

    push_long(m, r, 0x00061882u);                                  /* 0x06187C jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x061882 rts */
    return 0;
}
