/* ROM 0x08EF26: draw two mirrored sprites via Pb_002A70 around (A4+0x08, A4+0x0C). */
#include "pb_auto.h"

int Pb_08EF26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a4 + 0x08u);                /* 0x08EF26 move.w $8(a4), d0 */
    uint16_t d1w = rd16(m, a4 + 0x0Cu);                /* 0x08EF2A move.w $c(a4), d1 */
    uint16_t d2w = (uint16_t)(d0w - 0x0010u);           /* 0x08EF2E..0x08EF32 move.w d0, d2 ; subi.w #$10, d2 */
    uint16_t d3w = (uint16_t)(d1w - 0x0010u);           /* 0x08EF30..0x08EF36 move.w d1, d3 ; subi.w #$10, d3 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);

    push_word(m, r, 0x0000u);                           /* 0x08EF3A move.w #$0, -(a7) */
    push_word(m, r, rd16(m, a5 + 0x2FD2u));             /* 0x08EF3E move.w $2fd2(a5), -(a7) */
    push_word(m, r, d3w);                               /* 0x08EF42 move.w d3, -(a7) */
    push_word(m, r, d2w);                               /* 0x08EF44 move.w d2, -(a7) */
    push_word(m, r, 0x0000u);                           /* 0x08EF46 move.w #$0, -(a7) */
    push_long(m, r, 0x0002319Cu);                       /* 0x08EF4A move.l #$2319c, -(a7) */
    push_long(m, r, 0x0008EF56u);                       /* 0x08EF50 jsr $2a70.l */
    if (Pb_002A70(m, r) != 0) {
        return -1;
    }
    r->a[7] += 14u;                                     /* 0x08EF56 lea.l $e(a7), a7 */

    d0w = (uint16_t)(-((int16_t)r->d[0]) + 0x0140 - 0x0010); /* 0x08EF5A..0x08EF66 neg/add/sub d0 */
    d1w = (uint16_t)(-((int16_t)r->d[1]) + 0x00E8 - 0x0010); /* 0x08EF5C..0x08EF6A neg/add/sub d1 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

    push_word(m, r, 0x0000u);                           /* 0x08EF6E move.w #$0, -(a7) */
    push_word(m, r, rd16(m, a5 + 0x2FD2u));             /* 0x08EF72 move.w $2fd2(a5), -(a7) */
    push_word(m, r, d1w);                               /* 0x08EF76 move.w d1, -(a7) */
    push_word(m, r, d0w);                               /* 0x08EF78 move.w d0, -(a7) */
    push_word(m, r, 0x0000u);                           /* 0x08EF7A move.w #$0, -(a7) */
    push_long(m, r, 0x0002319Cu);                       /* 0x08EF7E move.l #$2319c, -(a7) */
    push_long(m, r, 0x0008EF8Au);                       /* 0x08EF84 jsr $2a70.l */
    if (Pb_002A70(m, r) != 0) {
        return -1;
    }
    r->a[7] += 14u;                                     /* 0x08EF8A lea.l $e(a7), a7 */
    r->a[7] += 4u;                                      /* 0x08EF8E rts */
    return 0;
}
