/* ROM 0x063B40: step sprite animation slot 0x0F via 0x05FB8A (D0=0x800F004A). */
#include "kk_auto.h"

int Kk_063B40(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x800F004Au;                                         /* 0x063B40 move.l #$800f004a,d0 */

    push_long(m, r, 0x00063B4Cu);                                  /* 0x063B46 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x063B4C rts */
    return 0;
}
