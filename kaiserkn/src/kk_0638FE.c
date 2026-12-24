/* ROM 0x0638FE: advance and draw UI sprite animation slot 5 (D0=0x80050020) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_0638FE(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x80050020u;                                         /* 0x0638FE move.l #$80050020,d0 */
    push_long(m, r, 0x0006390Au);                                  /* 0x063904 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x06390A rts */
    return 0;
}
