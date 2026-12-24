/* ROM 0x0687E4: advance and render sprite animation slot 1 (id 0x006E) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_0687E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 4u;                                             /* 0x0687E4 movem.l d0,-(a7) */
    wr32(m, r->a[7], r->d[0]);

    r->d[0] = 0x0001006Eu;                                         /* 0x0687E8 move.l #$1006e,d0 */
    push_long(m, r, 0x000687F4u);                                  /* 0x0687EE jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0687F4 movem.l (a7)+,d0 */
    r->a[7] = sp + 4u;                                             /* 0x0687F8 rts */
    return 0;
}
