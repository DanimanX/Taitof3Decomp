/* ROM 0x063A56: step sprite animation slot 3 via 0x05FB8A (D0=0x80030037). */
#include "kk_auto.h"

int Kk_063A56(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x80030037u;                                         /* 0x063A56 move.l #$80030037,d0 */

    push_long(m, r, 0x00063A62u);                                  /* 0x063A5C jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x063A62 rts */
    return 0;
}
