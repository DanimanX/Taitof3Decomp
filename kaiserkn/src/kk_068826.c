/* ROM 0x068826: advance and render sprite animation slot 4 (id 0x0071) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_068826(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 4u;                                             /* 0x068826 movem.l d0,-(a7) */
    wr32(m, r->a[7], r->d[0]);

    r->d[0] = 0x00040071u;                                         /* 0x06882A move.l #$40071,d0 */
    push_long(m, r, 0x00068836u);                                  /* 0x068830 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, r->a[7]);                                    /* 0x068836 movem.l (a7)+,d0 */
    r->a[7] = sp + 4u;                                             /* 0x06883A rts */
    return 0;
}
