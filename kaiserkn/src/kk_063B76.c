/* ROM 0x063B76: set D4=0x80800000 and D0=0x8002004D, then step animation slot 2 via 0x05FB8A. */
#include "kk_auto.h"

int Kk_063B76(const f3mem_t *m, f3regs_t *r)
{
    r->d[4] = 0x80800000u;                                         /* 0x063B76 move.l #$80800000,d4 */
    r->d[0] = 0x8002004Du;                                         /* 0x063B7C move.l #$8002004d,d0 */
    push_long(m, r, 0x00063B88u);                                  /* 0x063B82 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x063B88 rts */
    return 0;
}
