/* ROM 0x08EB1C: queue three sprite layers (0x1805E, 0x182C8, 0x18138) at x offsets from A4+8. */
#include "pb_auto.h"

int Pb_08EB1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w = rd16(m, a4 + 8u);                /* 0x08EB1C move.w $8(a4), d0 */
    uint16_t d1w;

    r->d[0] = set_word(r->d[0], d0w);
    d1w = (uint16_t)(d0w + 0xFFE8u);                /* 0x08EB20..0x08EB22 move.w d0, d1; addi.w #$ffe8, d1 */
    r->d[1] = set_word(r->d[1], d1w);

    push_word(m, r, 0x0000u);                       /* 0x08EB26 move.w #$0, -(a7) */
    push_word(m, r, 0x01ADu);                       /* 0x08EB2A move.w #$1ad, -(a7) */
    push_word(m, r, 0x0050u);                       /* 0x08EB2E move.w #$50, -(a7) */
    push_word(m, r, d1w);                           /* 0x08EB32 move.w d1, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08EB34 move.w #$0, -(a7) */
    push_long(m, r, 0x0001805Eu);                   /* 0x08EB38 move.l #$1805e, -(a7) */
    push_long(m, r, 0x0008EB44u);                   /* 0x08EB3E jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;                                 /* 0x08EB44 lea.l $e(a7), a7 */

    d0w = (uint16_t)r->d[0];
    d1w = (uint16_t)(d0w + 0x0090u);                /* 0x08EB48..0x08EB4A move.w d0, d1; addi.w #$90, d1 */
    r->d[1] = set_word(r->d[1], d1w);

    push_word(m, r, 0x0000u);                       /* 0x08EB4E move.w #$0, -(a7) */
    push_word(m, r, 0x01AFu);                       /* 0x08EB52 move.w #$1af, -(a7) */
    push_word(m, r, 0x0050u);                       /* 0x08EB56 move.w #$50, -(a7) */
    push_word(m, r, d1w);                           /* 0x08EB5A move.w d1, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08EB5C move.w #$0, -(a7) */
    push_long(m, r, 0x000182C8u);                   /* 0x08EB60 move.l #$182c8, -(a7) */
    push_long(m, r, 0x0008EB6Cu);                   /* 0x08EB66 jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;                                 /* 0x08EB6C lea.l $e(a7), a7 */

    d0w = (uint16_t)r->d[0];
    d1w = (uint16_t)(d0w + 0x0060u);                /* 0x08EB70..0x08EB72 move.w d0, d1; addi.w #$60, d1 */
    r->d[1] = set_word(r->d[1], d1w);

    push_word(m, r, 0x0000u);                       /* 0x08EB76 move.w #$0, -(a7) */
    push_word(m, r, 0x01ACu);                       /* 0x08EB7A move.w #$1ac, -(a7) */
    push_word(m, r, 0x0050u);                       /* 0x08EB7E move.w #$50, -(a7) */
    push_word(m, r, d1w);                           /* 0x08EB82 move.w d1, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08EB84 move.w #$0, -(a7) */
    push_long(m, r, 0x00018138u);                   /* 0x08EB88 move.l #$18138, -(a7) */
    push_long(m, r, 0x0008EB94u);                   /* 0x08EB8E jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;                                 /* 0x08EB94 lea.l $e(a7), a7 */

    r->a[7] += 4u;                                  /* 0x08EB98 rts */
    return 0;
}
