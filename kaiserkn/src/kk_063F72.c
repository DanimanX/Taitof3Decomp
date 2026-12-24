/* ROM 0x063F72: step sprite animation slot 1 via 0x05FB8A (D0=0x1004F, D1.b=2, D4=1). */
#include "kk_auto.h"

int Kk_063F72(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x0001004Fu;                                         /* 0x063F72 move.l #$1004f,d0 */
    r->d[4] = 1u;                                                  /* 0x063F78 moveq #$1,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x02u;                     /* 0x063F7A move.b #$2,d1 */

    push_long(m, r, 0x00063F84u);                                  /* 0x063F7E jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x063F84 rts */
    return 0;
}
