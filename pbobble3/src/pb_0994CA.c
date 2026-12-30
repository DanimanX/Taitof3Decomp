/* ROM 0x0994CA: enqueue palette transfer (0x000852F4, slot 0x20, count 0x10) via Pb_002E0E. */
#include "pb_auto.h"

int Pb_0994CA(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_word(m, r, 0x0010u);                       /* 0x0994CA move.w #$10, -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x0994CE move.w #$20, -(a7) */
    push_long(m, r, 0x000852F4u);                   /* 0x0994D2 move.l #$852f4, -(a7) */
    push_long(m, r, 0x000994DEu);                   /* 0x0994D8 jsr $2e0e.l */
    if ((rc = Pb_002E0E(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x0994DE lea.l $8(a7), a7 */
    r->a[7] += 4u;                                  /* 0x0994E2 rts */
    return 0;
}
