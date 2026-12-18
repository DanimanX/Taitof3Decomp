/* ROM 0x000C4C: deactivate existing task slots matching arg0 via Kk_000B56, then fall through to Kk_000C56 to allocate from the front. */
#include "kk_auto.h"

int Kk_000C4C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t id = rd16(m, r->a[7] + 4u);

    push_word(m, r, id);                                           /* 0x000C4C move.w $4(a7),-(a7) */
    push_long(m, r, 0x00000C54u);                                  /* 0x000C50 jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x000C54 addq.l #$2,a7 */
    return Kk_000C56(m, r);                                        /* 0x000C56 fallthrough */
}
