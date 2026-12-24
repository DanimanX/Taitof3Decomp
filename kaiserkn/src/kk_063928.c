/* ROM 0x063928: advance and draw UI sprite animation slot 8 (D0=0x80080025) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_063928(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x80080025u;                                         /* 0x063928 move.l #$80080025,d0 */
    push_long(m, r, 0x00063934u);                                  /* 0x06392E jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x063934 rts */
    return 0;
}
