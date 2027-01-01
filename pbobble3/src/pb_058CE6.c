/* ROM 0x058CE6: draw 2 RLE tilemap strips (routine starts at 0x058CD8..0x058D24; 0x058CE6 falls inside 0x058CE2 pea.l $612000.l) into 0x612000 and 0x613000 via Pb_005430, set D7=0x1F and A5-0x44E=0x13A6B6. */
#include "pb_auto.h"

int Pb_058CE6(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_word(m, r, 0u);                            /* 0x058CD8 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x058CDA clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x058CDC clr.w -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x058CDE move.w #$20, -(a7) */
    push_long(m, r, 0x00612000u);                   /* 0x058CE2 pea.l $612000.l (0x058CE6 is mid-instruction) */
    push_long(m, r, 0x0016C1A0u);                   /* 0x058CE8 move.l #$16c1a0, -(a7) */
    push_long(m, r, 0x00058CF4u);                   /* 0x058CEE jsr $5430.l */
    if ((rc = Pb_005430(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 0x10u;                               /* 0x058CF4 lea.l $10(a7), a7 */

    push_word(m, r, 0u);                            /* 0x058CF8 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x058CFA clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x058CFC clr.w -(a7) */
    push_word(m, r, 0x0024u);                       /* 0x058CFE move.w #$24, -(a7) */
    push_long(m, r, 0x00613000u);                   /* 0x058D02 pea.l $613000.l */
    push_long(m, r, 0x0016C2C2u);                   /* 0x058D08 move.l #$16c2c2, -(a7) */
    push_long(m, r, 0x00058D14u);                   /* 0x058D0E jsr $5430.l */
    if ((rc = Pb_005430(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 0x10u;                               /* 0x058D14 lea.l $10(a7), a7 */

    r->d[7] = set_word(r->d[7], 0x001Fu);           /* 0x058D18 move.w #$1f, d7 */
    wr32(m, r->a[5] - 0x044Eu, 0x0013A6B6u);        /* 0x058D1C move.l #$13a6b6, -$44e(a5) */
    r->a[7] += 4u;                                  /* 0x058D24 rts */
    return 0;
}
