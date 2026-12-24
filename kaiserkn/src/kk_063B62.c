/* ROM 0x063B62: set D4=0x80800000 and D0=0x8001004C, then step animation slot 1 via 0x05FB8A. */
#include "kk_auto.h"

int Kk_063B62(const f3mem_t *m, f3regs_t *r)
{
    r->d[4] = 0x80800000u;                                         /* 0x063B62 move.l #$80800000,d4 */
    r->d[0] = 0x8001004Cu;                                         /* 0x063B68 move.l #$8001004c,d0 */
    push_long(m, r, 0x00063B74u);                                  /* 0x063B6E jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x063B74 rts */
    return 0;
}
