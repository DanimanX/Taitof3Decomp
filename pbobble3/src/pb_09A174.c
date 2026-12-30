/* ROM 0x09A174: stream next palette frame from 0x0C7812[A4+0x24] via Pb_002E0E and ping-pong index by A4+0x26. */
#include "pb_auto.h"

int Pb_09A174(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t idx = rd16(m, a4 + 0x24u);             /* 0x09A17A move.w $24(a4), d0 */
    uint32_t a0 = rd32(m, 0x000C7812u + (uint32_t)((int32_t)(int16_t)idx * 4)); /* 0x09A174..0x09A17E */
    uint32_t d0 = set_word(r->d[0], idx);
    uint16_t d1w = (uint16_t)(rd16(m, a4 + 0x22u) + 1u); /* 0x09A186..0x09A18A */
    int16_t next_idx, max_idx;
    int rc;

    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);

    push_long(m, r, d0);                            /* 0x09A182 movem.l d0, -(a7) */
    push_word(m, r, 0x0010u);                       /* 0x09A18C move.w #$10, -(a7) */
    push_word(m, r, d1w);                           /* 0x09A190 move.w d1, -(a7) */
    push_long(m, r, a0);                            /* 0x09A192 move.l a0, -(a7) */
    push_long(m, r, 0x0009A19Au);                   /* 0x09A194 jsr $2e0e.l */
    if ((rc = Pb_002E0E(m, r)) < 0)
        return rc;
    r->a[7] += 8u;                                  /* 0x09A19A lea.l $8(a7), a7 */

    d0 = rd32(m, r->a[7]);                          /* 0x09A19E movem.l (a7)+, d0 */
    r->a[7] += 4u;

    next_idx = (int16_t)((int16_t)(uint16_t)d0 + (int16_t)rd16(m, a4 + 0x26u)); /* 0x09A1A2 add.w $26(a4), d0 */
    if (next_idx < 0) {                             /* 0x09A1A6 bpl.b $9a1ae */
        wr16(m, a4 + 0x26u, (uint16_t)(-(int16_t)rd16(m, a4 + 0x26u))); /* 0x09A1A8 neg.w $26(a4) */
        d0 = 0u;                                    /* 0x09A1AC moveq #0, d0 */
        next_idx = 0;
    } else {
        d0 = set_word(d0, (uint16_t)next_idx);
    }

    max_idx = (int16_t)rd16(m, 0x000C7896u);        /* 0x09A1AE move.w $c7896.l, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)max_idx);
    if (next_idx >= max_idx) {                      /* 0x09A1B4..0x09A1B6 cmp.w d1, d0 ; blt.b $9a1c0 */
        wr16(m, a4 + 0x26u, (uint16_t)(-(int16_t)rd16(m, a4 + 0x26u))); /* 0x09A1B8 neg.w $26(a4) */
        d0 = set_word(d0, (uint16_t)(max_idx - 1)); /* 0x09A1BC..0x09A1BE move.w d1, d0 ; subq.w #1, d0 */
    }
    r->d[0] = d0;
    wr16(m, a4 + 0x24u, (uint16_t)d0);              /* 0x09A1C0 move.w d0, $24(a4) */
    r->a[7] += 4u;                                  /* 0x09A1C4 rts */
    return 0;
}
