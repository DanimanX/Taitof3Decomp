/* ROM 0x0023A0: initialize EEPROM/serial interface and send game version word from ROM 0x1FFFFE. */
#include "pb_auto.h"

int Pb_0023A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;
    uint8_t latch;
    int rc;

    wr16(m, a5 - 0x2430u, 0u);                      /* 0x0023A0..0x0023A2 moveq #0, d0 ; move.w d0, -$2430(a5) */
    wr16(m, a5 - 0x242Eu, 0u);                      /* 0x0023A6 move.w d0, -$242e(a5) */
    latch = (uint8_t)(rd8(m, a5 - 0x069Au) | 0x03u); /* 0x0023AA..0x0023B0 bset #0 ; bset #1 */
    wr8(m, a5 - 0x069Au, latch);

    push_word(m, r, 0x03FFu);                       /* 0x0023B6 move.w #$3ff, -(a7) */
    push_long(m, r, 0x000023BEu);                   /* 0x0023BA bsr.w $210e */
    if ((rc = Pb_00210E(m, r)) < 0)
        return rc;
    r->a[7] += 2u;                                  /* 0x0023BE addq.l #2, a7 */

    push_word(m, r, 0x03FEu);                       /* 0x0023C0 move.w #$3fe, -(a7) */
    push_long(m, r, 0x000023C8u);                   /* 0x0023C4 bsr.w $210e */
    if ((rc = Pb_00210E(m, r)) < 0)
        return rc;
    r->a[7] += 2u;                                  /* 0x0023C8 addq.l #2, a7 */

    r->a[7] -= 2u;                                  /* 0x0023CA move.b #$e0, -(a7) */
    wr8(m, r->a[7], 0xE0u);
    push_long(m, r, 0x000023D2u);                   /* 0x0023CE bsr.w $2488 */
    if ((rc = Pb_002488(m, r)) < 0)
        return rc;
    r->a[7] += 2u;                                  /* 0x0023D2 addq.l #2, a7 */

    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, 0x001FFFFEu); /* 0x0023D4..0x0023DA move.w $1ffffe.l, d0 ; ext.l d0 */
    r->d[0] = d0;
    push_word(m, r, 0x0001u);                       /* 0x0023DC move.w #$1, -(a7) */
    push_long(m, r, d0);                            /* 0x0023E0 move.l d0, -(a7) */
    push_long(m, r, 0x000023E6u);                   /* 0x0023E2 bsr.w $242e */
    if ((rc = Pb_00242E(m, r)) < 0)
        return rc;
    r->a[7] += 6u;                                  /* 0x0023E6 addq.l #6, a7 */

    r->a[7] -= 2u;                                  /* 0x0023E8 move.b #$ff, -(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000023F0u);                   /* 0x0023EC bsr.w $2488 */
    if ((rc = Pb_002488(m, r)) < 0)
        return rc;
    r->a[7] += 2u;                                  /* 0x0023F0 addq.l #2, a7 */

    r->a[7] += 4u;                                  /* 0x0023F2 rts */
    return 0;
}
