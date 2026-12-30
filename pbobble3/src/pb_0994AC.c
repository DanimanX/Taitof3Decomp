/* ROM 0x0994AC: fade out palette 0x020 from ROM 0x0852F4 over 2^5 steps (16 colors) via Pb_003020. */
#include "pb_auto.h"

int Pb_0994AC(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_word(m, r, 0x0010u);                   /* 0x0994AC move.w #$10, -(a7) */
    push_word(m, r, 0x0005u);                   /* 0x0994B0 move.w #$5, -(a7) */
    push_word(m, r, 0x0020u);                   /* 0x0994B4 move.w #$20, -(a7) */
    push_long(m, r, 0x000852F4u);               /* 0x0994B8 move.l #$852f4, -(a7) */
    push_long(m, r, 0x000994C4u);               /* 0x0994BE jsr $3020.l */
    if ((rc = Pb_003020(m, r)) < 0) {
        return rc;
    }

    r->a[7] += 10u;                             /* 0x0994C4 lea.l $a(a7), a7 */
    r->a[7] += 4u;                              /* 0x0994C8 rts */
    return 0;
}
