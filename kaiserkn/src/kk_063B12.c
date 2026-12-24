/* ROM 0x063B12: step sprite animation slot 0x0D via 0x05FB8A (D4=0x50500000, D0=0x800D0048). */
#include "kk_auto.h"

int Kk_063B12(const f3mem_t *m, f3regs_t *r)
{
    r->d[4] = 0x50500000u;                                         /* 0x063B12 move.l #$50500000,d4 */
    r->d[0] = 0x800D0048u;                                         /* 0x063B18 move.l #$800d0048,d0 */

    push_long(m, r, 0x00063B24u);                                  /* 0x063B1E jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x063B24 rts */
    return 0;
}
