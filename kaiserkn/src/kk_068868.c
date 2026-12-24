/* ROM 0x068868: advance and render sprite animation slot 6 (id 0x0075, max 4 frames) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_068868(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 4u;                                             /* 0x068868 movem.l d0,-(a7) */
    wr32(m, r->a[7], r->d[0]);

    r->d[1] = set_word(r->d[1], 4u);                               /* 0x06886C move.w #$4,d1 */
    r->d[0] = 0x00060075u;                                         /* 0x068870 move.l #$60075,d0 */
    push_long(m, r, 0x0006887Cu);                                  /* 0x068876 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, r->a[7]);                                    /* 0x06887C movem.l (a7)+,d0 */
    r->a[7] = sp + 4u;                                             /* 0x068880 rts */
    return 0;
}
