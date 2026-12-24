/* ROM 0x06391A: advance and draw UI sprite animation slot 7 (D0=0x80070024) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_06391A(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x80070024u;                                         /* 0x06391A move.l #$80070024,d0 */
    push_long(m, r, 0x00063926u);                                  /* 0x063920 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x063926 rts */
    return 0;
}
