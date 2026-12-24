/* ROM 0x063B2C: step sprite animation slot 0x0E via 0x05FB8A (D0=0x800E0049). */
#include "kk_auto.h"

int Kk_063B2C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x800E0049u;                                         /* 0x063B2C move.l #$800e0049,d0 */

    push_long(m, r, 0x00063B38u);                                  /* 0x063B32 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x063B38 rts */
    return 0;
}
