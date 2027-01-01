/* ROM 0x091D30: fade out 3 palettes (0x1A8, 0x20, 0x1AA) via Pb_003020, save state to (A4), and advance (A6) to 91D8C. */
#include "pb_auto.h"

int Pb_091D30(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_word(m, r, 0x0010u);                       /* 0x091D30 move.w #$10, -(a7) */
    push_word(m, r, 0x0006u);                       /* 0x091D34 move.w #$6, -(a7) */
    push_word(m, r, 0x01A8u);                       /* 0x091D38 move.w #$1a8, -(a7) */
    push_long(m, r, 0x00085BF4u);                   /* 0x091D3C move.l #$85bf4, -(a7) */
    push_long(m, r, 0x00091D48u);                   /* 0x091D42 jsr $3020.l */
    if ((rc = Pb_003020(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x091D48 lea.l $a(a7), a7 */

    push_word(m, r, 0x0010u);                       /* 0x091D4C move.w #$10, -(a7) */
    push_word(m, r, 0x0006u);                       /* 0x091D50 move.w #$6, -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x091D54 move.w #$20, -(a7) */
    push_long(m, r, 0x000882B4u);                   /* 0x091D58 move.l #$882b4, -(a7) */
    push_long(m, r, 0x00091D64u);                   /* 0x091D5E jsr $3020.l */
    if ((rc = Pb_003020(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x091D64 lea.l $a(a7), a7 */

    push_word(m, r, 0x0010u);                       /* 0x091D68 move.w #$10, -(a7) */
    push_word(m, r, 0x0006u);                       /* 0x091D6C move.w #$6, -(a7) */
    push_word(m, r, 0x01AAu);                       /* 0x091D70 move.w #$1aa, -(a7) */
    push_long(m, r, r->a[2]);                       /* 0x091D74 move.l a2, -(a7) */
    push_long(m, r, 0x00091D7Cu);                   /* 0x091D76 jsr $3020.l */
    if ((rc = Pb_003020(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x091D7C lea.l $a(a7), a7 */

    wr32(m, r->a[4] + 0u, r->d[5]);                 /* 0x091D80 movem.l d5-d7/a1-a3, (a4) */
    wr32(m, r->a[4] + 4u, r->d[6]);
    wr32(m, r->a[4] + 8u, r->d[7]);
    wr32(m, r->a[4] + 12u, r->a[1]);
    wr32(m, r->a[4] + 16u, r->a[2]);
    wr32(m, r->a[4] + 20u, r->a[3]);
    wr32(m, r->a[6], 0x00091D8Cu);                  /* 0x091D84 move.l #$91d8c, (a6) */
    r->a[7] += 4u;                                  /* 0x091D8A rts */
    return 0;
}
