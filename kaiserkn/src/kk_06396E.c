/* ROM 0x06396E: advance and draw UI sprite animation slot 13 (D0=0x800D002C) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_06396E(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x800D002Cu;                                         /* 0x06396E move.l #$800d002c,d0 */
    push_long(m, r, 0x0006397Au);                                  /* 0x063974 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x06397A rts */
    return 0;
}
