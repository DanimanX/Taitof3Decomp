/* ROM 0x061884: step sprite animation slot 5 (D0=0x50054, D4=0, D1.b=0xFF) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_061884(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x00050054u;                                         /* 0x061884 move.l #$50054,d0 */
    r->d[4] = 0u;                                                  /* 0x06188A moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x000000FFu;               /* 0x06188C move.b #$ff,d1 */

    push_long(m, r, 0x00061896u);                                  /* 0x061890 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x061896 rts */
    return 0;
}
