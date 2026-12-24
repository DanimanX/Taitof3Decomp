/* ROM 0x067C70: step sprite animation slot 2 via 0x05FB8A (D0=0x00020067, D1.w=0, D4.w=4). */
#include "kk_auto.h"

int Kk_067C70(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[0]);                                      /* 0x067C70 movem.l d0,-(a7) */

    r->d[0] = 0x00020067u;                                         /* 0x067C74 move.l #$20067,d0 */
    r->d[1] = set_word(r->d[1], 0u);                               /* 0x067C7A move.w #$0,d1 */
    r->d[4] = set_word(r->d[4], 4u);                               /* 0x067C7E move.w #$4,d4 */

    push_long(m, r, 0x00067C88u);                                  /* 0x067C82 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, r->a[7]);                                    /* 0x067C88 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x067C8C rts */
    return 0;
}
