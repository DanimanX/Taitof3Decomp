/* ROM 0x063B3A: step sprite animation slot 0x0F via 0x05FB8A (D4=0x80800000, D0=0x800F004A). */
#include "kk_auto.h"

int Kk_063B3A(const f3mem_t *m, f3regs_t *r)
{
    r->d[4] = 0x80800000u;                                         /* 0x063B3A move.l #$80800000,d4 */
    r->d[0] = 0x800F004Au;                                         /* 0x063B40 move.l #$800f004a,d0 */

    push_long(m, r, 0x00063B4Cu);                                  /* 0x063B46 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x063B4C rts */
    return 0;
}
