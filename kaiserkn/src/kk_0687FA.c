/* ROM 0x0687FA: advance and render sprite animation slot 2 (id 0x006F) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_0687FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 4u;                                             /* 0x0687FA movem.l d0,-(a7) */
    wr32(m, r->a[7], r->d[0]);

    r->d[0] = 0x0002006Fu;                                         /* 0x0687FE move.l #$2006f,d0 */
    push_long(m, r, 0x0006880Au);                                  /* 0x068804 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, r->a[7]);                                    /* 0x06880A movem.l (a7)+,d0 */
    r->a[7] = sp + 4u;                                             /* 0x06880E rts */
    return 0;
}
