/* ROM 0x08EA62: draw sprite object 0x1BAF0 at (0xA0, 0xA0) with palette/attr 0x1A8 and flip 1 via Pb_002A70. */
#include "pb_auto.h"

int Pb_08EA62(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x0001u);                       /* 0x08EA62 move.w #$1, -(a7) */
    push_word(m, r, 0x01A8u);                       /* 0x08EA66 move.w #$1a8, -(a7) */
    push_word(m, r, 0x00A0u);                       /* 0x08EA6A move.w #$a0, -(a7) */
    push_word(m, r, 0x00A0u);                       /* 0x08EA6E move.w #$a0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08EA72 move.w #$0, -(a7) */
    push_long(m, r, 0x0001BAF0u);                   /* 0x08EA76 move.l #$1baf0, -(a7) */
    push_long(m, r, 0x0008EA82u);                   /* 0x08EA7C jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) {
        return -1;
    }
    r->a[7] += 14u;                                 /* 0x08EA82 lea.l $e(a7), a7 */
    r->a[7] += 4u;                                  /* 0x08EA86 rts */
    return 0;
}
