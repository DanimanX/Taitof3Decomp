/* ROM 0x06390C: advance and draw UI sprite animation slot 6 (D0=0x80060021) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_06390C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x80060021u;                                         /* 0x06390C move.l #$80060021,d0 */
    push_long(m, r, 0x00063918u);                                  /* 0x063912 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x063918 rts */
    return 0;
}
