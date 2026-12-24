/* ROM 0x0687B4: advance and render sprite animation slot 0 (id 0x006B, max frame 4) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_0687B4(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x0000006Bu;                                         /* 0x0687B4 moveq #$6b,d0 */
    r->d[1] = 0x00000004u;                                         /* 0x0687B6 moveq #$4,d1 */
    push_long(m, r, 0x000687BEu);                                  /* 0x0687B8 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x0687BE rts */
    return 0;
}
