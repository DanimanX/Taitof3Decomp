/* ROM 0x06119C: step sprite animation slot 1 (D0=0x10004, D1.b=0xFF, D4=0) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_06119C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x00010004u;                                         /* 0x06119C move.l #$10004,d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x000000FFu;               /* 0x0611A2 move.b #$ff,d1 */
    r->d[4] = 0u;                                                  /* 0x0611A6 moveq #$0,d4 */

    push_long(m, r, 0x000611AEu);                                  /* 0x0611A8 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x0611AE rts */
    return 0;
}
