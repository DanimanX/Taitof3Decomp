/* ROM 0x06397C: advance and draw UI sprite animation slot 14 (D0=0x800E002D) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_06397C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x800E002Du;                                         /* 0x06397C move.l #$800e002d,d0 */
    push_long(m, r, 0x00063988u);                                  /* 0x063982 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x063988 rts */
    return 0;
}
