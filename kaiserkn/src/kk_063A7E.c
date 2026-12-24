/* ROM 0x063A7E: step sprite animation slot 5 via 0x05FB8A (D0=0x80050039). */
#include "kk_auto.h"

int Kk_063A7E(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x80050039u;                                         /* 0x063A7E move.l #$80050039,d0 */

    push_long(m, r, 0x00063A8Au);                                  /* 0x063A84 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x063A8A rts */
    return 0;
}
