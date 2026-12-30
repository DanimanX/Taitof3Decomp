/* ROM 0x095CEA: draw 1P Puzzle mode overlay sprites (JP region) via Pb_09499C. */
#include "pb_auto.h"

int Pb_095CEA(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_word(m, r, 0x01B9u);                   /* 0x095CEA move.w #$1b9, -(a7) */
    push_word(m, r, 0x0000u);                   /* 0x095CEE move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                   /* 0x095CF2 move.w #$0, -(a7) */
    push_word(m, r, 0x0130u);                   /* 0x095CF6 move.w #$130, -(a7) */
    push_word(m, r, 0x0070u);                   /* 0x095CFA move.w #$70, -(a7) */
    push_long(m, r, 0x0001E5F2u);               /* 0x095CFE move.l #$1e5f2, -(a7) */
    push_long(m, r, 0x00095D08u);               /* 0x095D04 bsr.w $9499c */
    rc = Pb_09499C(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 14u;                             /* 0x095D08 lea.l $e(a7), a7 */

    push_word(m, r, 0x01B9u);                   /* 0x095D0C move.w #$1b9, -(a7) */
    push_word(m, r, 0x0000u);                   /* 0x095D10 move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                   /* 0x095D14 move.w #$0, -(a7) */
    push_word(m, r, 0x0138u);                   /* 0x095D18 move.w #$138, -(a7) */
    push_word(m, r, 0x0078u);                   /* 0x095D1C move.w #$78, -(a7) */
    push_long(m, r, 0x0001E6D6u);               /* 0x095D20 move.l #$1e6d6, -(a7) */
    push_long(m, r, 0x00095D2Au);               /* 0x095D26 bsr.w $9499c */
    rc = Pb_09499C(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 14u;                             /* 0x095D2A lea.l $e(a7), a7 */
    r->a[7] += 4u;                              /* 0x095D2E rts */
    return 0;
}
