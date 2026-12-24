/* ROM 0x063AC2: step sprite animation slot 8 via 0x05FB8A (D0=0x80080044, D4=0x50500000). */
#include "kk_auto.h"

int Kk_063AC2(const f3mem_t *m, f3regs_t *r)
{
    r->d[4] = 0x50500000u;                                         /* 0x063AC2 move.l #$50500000,d4 */
    r->d[0] = 0x80080044u;                                         /* 0x063AC8 move.l #$80080044,d0 */

    push_long(m, r, 0x00063AD4u);                                  /* 0x063ACE jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x063AD4 rts */
    return 0;
}
