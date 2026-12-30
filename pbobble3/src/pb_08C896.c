/* ROM 0x08C896: clear tilemap layers 0 and 1 (range 0..0xE7) via 0x08BD66 when dirty. */
#include "pb_auto.h"

int Pb_08C896(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_word(m, r, 0x00E7u);                      /* 0x08C896 move.w #$e7, -(a7) */
    push_word(m, r, 0x0000u);                      /* 0x08C89A move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                      /* 0x08C89E move.w #$0, -(a7) */
    push_long(m, r, 0x0008C8A8u);                  /* 0x08C8A2 jsr $8bd66.l */
    if ((rc = Pb_08BD66(m, r)) < 0) return rc;
    r->a[7] += 6u;                                 /* 0x08C8A8 lea.l $6(a7), a7 */

    push_word(m, r, 0x00E7u);                      /* 0x08C8AC move.w #$e7, -(a7) */
    push_word(m, r, 0x0000u);                      /* 0x08C8B0 move.w #$0, -(a7) */
    push_word(m, r, 0x0001u);                      /* 0x08C8B4 move.w #$1, -(a7) */
    push_long(m, r, 0x0008C8BEu);                  /* 0x08C8B8 jsr $8bd66.l */
    if ((rc = Pb_08BD66(m, r)) < 0) return rc;
    r->a[7] += 6u;                                 /* 0x08C8BE lea.l $6(a7), a7 */

    r->a[7] += 4u;                                 /* 0x08C8C2 rts */
    return 0;
}
