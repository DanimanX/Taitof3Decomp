/* ROM 0x08EA20: draw sprite object 0x1BAF0 at (0x60, 0xA0) with palette/attr 0x1A7 via Pb_002A70. */
#include "pb_auto.h"

int Pb_08EA20(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x0000u);                       /* 0x08EA20 move.w #$0, -(a7) */
    push_word(m, r, 0x01A7u);                       /* 0x08EA24 move.w #$1a7, -(a7) */
    push_word(m, r, 0x00A0u);                       /* 0x08EA28 move.w #$a0, -(a7) */
    push_word(m, r, 0x0060u);                       /* 0x08EA2C move.w #$60, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08EA30 move.w #$0, -(a7) */
    push_long(m, r, 0x0001BAF0u);                   /* 0x08EA34 move.l #$1baf0, -(a7) */
    push_long(m, r, 0x0008EA40u);                   /* 0x08EA3A jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) {
        return -1;
    }
    r->a[7] += 14u;                                 /* 0x08EA40 lea.l $e(a7), a7 */
    r->a[7] += 4u;                                  /* 0x08EA44 rts */
    return 0;
}
