/* ROM 0x09F4EE: wait D7+1 frames at -$3DA(A5), then enqueue two palette transfers from 0x0032FA via Pb_002E0E, set D6=1, D7=3, and advance -$3DA(A5) to 0x0009F534. */
#include "pb_auto.h"

int Pb_09F4EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w = (uint16_t)(r->d[7] - 1u);
    int rc;

    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {                           /* 0x09F4EE dbra d7, $9f4e4 */
        wr32(m, a5 - 0x03DAu, 0x0009F4EEu);         /* 0x09F4E4 move.l #$9f4ee, -$3da(a5) */
        r->a[7] += 4u;                              /* 0x09F4EC rts */
        return 0;
    }

    r->d[6] = set_word(r->d[6], 0x0001u);           /* 0x09F4F2 move.w #$1, d6 */
    push_word(m, r, 0x0040u);                       /* 0x09F4F6 move.w #$40, -(a7) */
    push_word(m, r, 0x0010u);                       /* 0x09F4FA move.w #$10, -(a7) */
    push_long(m, r, 0x000032FAu);                   /* 0x09F4FE move.l #$32fa, -(a7) */
    push_long(m, r, 0x0009F50Au);                   /* 0x09F504 jsr $2e0e.l */
    if ((rc = Pb_002E0E(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 8u;                                  /* 0x09F50A lea.l $8(a7), a7 */

    push_word(m, r, 0x0010u);                       /* 0x09F50E move.w #$10, -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x09F512 move.w #$20, -(a7) */
    push_long(m, r, 0x000032FAu);                   /* 0x09F516 move.l #$32fa, -(a7) */
    push_long(m, r, 0x0009F522u);                   /* 0x09F51C jsr $2e0e.l */
    if ((rc = Pb_002E0E(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 8u;                                  /* 0x09F522 lea.l $8(a7), a7 */

    r->d[7] = set_word(r->d[7], 0x0003u);           /* 0x09F526 move.w #$3, d7 */
    wr32(m, a5 - 0x03DAu, 0x0009F534u);             /* 0x09F52A move.l #$9f534, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x09F532 rts */
    return 0;
}
