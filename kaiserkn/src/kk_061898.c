/* ROM 0x061898: step sprite animation slot 6 (D0=0x60055, D4=0, D1.b=0xFF) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_061898(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x00060055u;                                         /* 0x061898 move.l #$60055,d0 */
    r->d[4] = 0u;                                                  /* 0x06189E moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x000000FFu;               /* 0x0618A0 move.b #$ff,d1 */

    push_long(m, r, 0x000618AAu);                                  /* 0x0618A4 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x0618AA rts */
    return 0;
}
