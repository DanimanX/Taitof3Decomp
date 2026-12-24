/* ROM 0x063AA0: step sprite animation slot 7 via 0x05FB8A (D0=0x8007003B, D4=0x68680000). */
#include "kk_auto.h"

int Kk_063AA0(const f3mem_t *m, f3regs_t *r)
{
    r->d[4] = 0x68680000u;                                         /* 0x063AA0 move.l #$68680000,d4 */
    r->d[0] = 0x8007003Bu;                                         /* 0x063AA6 move.l #$8007003b,d0 */

    push_long(m, r, 0x00063AB2u);                                  /* 0x063AAC jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x063AB2 rts */
    return 0;
}
