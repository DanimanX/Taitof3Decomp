/* ROM 0x06883C: advance and render sprite animation slot 5 (id 0x0072) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_06883C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 4u;                                             /* 0x06883C movem.l d0,-(a7) */
    wr32(m, r->a[7], r->d[0]);

    r->d[0] = 0x00050072u;                                         /* 0x068840 move.l #$50072,d0 */
    push_long(m, r, 0x0006884Cu);                                  /* 0x068846 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, r->a[7]);                                    /* 0x06884C movem.l (a7)+,d0 */
    r->a[7] = sp + 4u;                                             /* 0x068850 rts */
    return 0;
}
