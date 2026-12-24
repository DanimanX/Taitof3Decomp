/* ROM 0x063A6A: step sprite animation slot 4 via 0x05FB8A (D0=0x80040038). */
#include "kk_auto.h"

int Kk_063A6A(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x80040038u;                                         /* 0x063A6A move.l #$80040038,d0 */

    push_long(m, r, 0x00063A76u);                                  /* 0x063A70 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x063A76 rts */
    return 0;
}
