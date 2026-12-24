/* ROM 0x063936: advance and draw UI sprite animation slot 9 (D0=0x80090026) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_063936(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x80090026u;                                         /* 0x063936 move.l #$80090026,d0 */
    push_long(m, r, 0x00063942u);                                  /* 0x06393C jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x063942 rts */
    return 0;
}
