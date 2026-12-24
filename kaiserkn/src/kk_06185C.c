/* ROM 0x06185C: step sprite animation slot 1 (D0=0x1003F, D4=0, D1.b=0xFF) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_06185C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x0001003Fu;                                         /* 0x06185C move.l #$1003f,d0 */
    r->d[4] = 0u;                                                  /* 0x061862 moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x000000FFu;               /* 0x061864 move.b #$ff,d1 */

    push_long(m, r, 0x0006186Eu);                                  /* 0x061868 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x06186E rts */
    return 0;
}
