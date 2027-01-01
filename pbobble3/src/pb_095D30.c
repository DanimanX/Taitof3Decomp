/* ROM 0x095D30: draw 1P Puzzle mode overlay sprites via Pb_09499C. */
#include "pb_auto.h"

int Pb_095D30(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_word(m, r, 0x01B9u);                       /* 0x095D30 move.w #$1b9, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x095D34 move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x095D38 move.w #$0, -(a7) */
    push_word(m, r, 0x0130u);                       /* 0x095D3C move.w #$130, -(a7) */
    push_word(m, r, 0x0070u);                       /* 0x095D40 move.w #$70, -(a7) */
    push_long(m, r, 0x0001E5F2u);                   /* 0x095D44 move.l #$1e5f2, -(a7) */
    push_long(m, r, 0x00095D4Eu);                   /* 0x095D4A bsr.w $9499c */
    rc = Pb_09499C(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 14u;                                 /* 0x095D4E lea.l $e(a7), a7 */

    push_word(m, r, 0x01B9u);                       /* 0x095D52 move.w #$1b9, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x095D56 move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x095D5A move.w #$0, -(a7) */
    push_word(m, r, 0x0138u);                       /* 0x095D5E move.w #$138, -(a7) */
    push_word(m, r, 0x0078u);                       /* 0x095D62 move.w #$78, -(a7) */
    push_long(m, r, 0x0001E684u);                   /* 0x095D66 move.l #$1e684, -(a7) */
    push_long(m, r, 0x00095D70u);                   /* 0x095D6C bsr.w $9499c */
    rc = Pb_09499C(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 14u;                                 /* 0x095D70 lea.l $e(a7), a7 */
    r->a[7] += 4u;                                  /* 0x095D74 rts */
    return 0;
}
