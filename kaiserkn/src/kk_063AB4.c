/* ROM 0x063AB4: step sprite animation slot 9 via 0x05FB8A (D0=0x80090036). */
#include "kk_auto.h"

int Kk_063AB4(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x80090036u;                                         /* 0x063AB4 move.l #$80090036,d0 */

    push_long(m, r, 0x00063AC0u);                                  /* 0x063ABA jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x063AC0 rts */
    return 0;
}
