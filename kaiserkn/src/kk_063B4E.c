/* ROM 0x063B4E: set D4=0x80800000 and D0=0x8000004B, then step animation slot 0 via 0x05FB8A. */
#include "kk_auto.h"

int Kk_063B4E(const f3mem_t *m, f3regs_t *r)
{
    r->d[4] = 0x80800000u;                                         /* 0x063B4E move.l #$80800000,d4 */
    r->d[0] = 0x8000004Bu;                                         /* 0x063B54 move.l #$8000004b,d0 */
    push_long(m, r, 0x00063B60u);                                  /* 0x063B5A jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x063B60 rts */
    return 0;
}
