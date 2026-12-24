/* ROM 0x068810: advance and render sprite animation slot 3 (id 0x0070) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_068810(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 4u;                                             /* 0x068810 movem.l d0,-(a7) */
    wr32(m, r->a[7], r->d[0]);

    r->d[0] = 0x00030070u;                                         /* 0x068814 move.l #$30070,d0 */
    push_long(m, r, 0x00068820u);                                  /* 0x06881A jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, r->a[7]);                                    /* 0x068820 movem.l (a7)+,d0 */
    r->a[7] = sp + 4u;                                             /* 0x068824 rts */
    return 0;
}
