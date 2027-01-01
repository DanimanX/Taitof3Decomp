/* ROM 0x091FF0: fade palettes 0x1A9 and 0x1AB to black via Pb_003020, store D7 at (A4), and set next state (A6) to 0x00092034. */
#include "pb_auto.h"

int Pb_091FF0(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_word(m, r, 0x0010u);                       /* 0x091FF0 move.w #$10, -(a7) */
    push_word(m, r, 0x0008u);                       /* 0x091FF4 move.w #$8, -(a7) */
    push_word(m, r, 0x01A9u);                       /* 0x091FF8 move.w #$1a9, -(a7) */
    push_long(m, r, 0x00082C34u);                   /* 0x091FFC move.l #$82c34, -(a7) */
    push_long(m, r, 0x00092008u);                   /* 0x092002 jsr $3020.l */
    if ((rc = Pb_003020(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x092008 lea.l $a(a7), a7 */

    push_word(m, r, 0x0010u);                       /* 0x09200C move.w #$10, -(a7) */
    push_word(m, r, 0x0008u);                       /* 0x092010 move.w #$8, -(a7) */
    push_word(m, r, 0x01ABu);                       /* 0x092014 move.w #$1ab, -(a7) */
    push_long(m, r, 0x000843F4u);                   /* 0x092018 move.l #$843f4, -(a7) */
    push_long(m, r, 0x00092024u);                   /* 0x09201E jsr $3020.l */
    if ((rc = Pb_003020(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x092024 lea.l $a(a7), a7 */

    wr32(m, r->a[4], r->d[7]);                      /* 0x092028 movem.l d7, (a4) */
    wr32(m, r->a[6], 0x00092034u);                  /* 0x09202C move.l #$92034, (a6) */
    r->a[7] += 4u;                                  /* 0x092032 rts */
    return 0;
}
