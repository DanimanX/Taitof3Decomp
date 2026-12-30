/* ROM 0x08E12A: write region copyright banner from table (0x08E166[*(uint16_t*)0x1FFFFE]) to 0x61CC88 and "ALL RIGHTS RESERVED" to 0x61CD94 via Pb_005688. */
#include "pb_auto.h"

int Pb_08E12A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx;
    uint32_t str_ptr;

    idx = rd16(m, 0x001FFFFEu);                    /* 0x08E12A move.w $1ffffe.l,d0 */
    idx = (uint16_t)(idx << 2);                    /* 0x08E130 lsl.w #$2,d0 */
    r->d[0] = set_word(r->d[0], idx);

    push_word(m, r, 0x000Au);                      /* 0x08E132 move.w #$a,-(a7) */
    push_long(m, r, 0x0061CC88u);                  /* 0x08E136 pea.l $61cc88.l */
    str_ptr = rd32(m, (uint32_t)(0x0008E166 + (int32_t)(int16_t)idx)); /* 0x08E13C move.l $8e166(pc,d0.w),-(a7) */
    push_long(m, r, str_ptr);
    push_long(m, r, 0x0008E146u);                  /* 0x08E140 jsr $5688.l */
    Pb_005688(m, r);
    r->a[7] += 10u;                                /* 0x08E146 lea.l $a(a7),a7 */

    push_word(m, r, 0x000Au);                      /* 0x08E14A move.w #$a,-(a7) */
    push_long(m, r, 0x0061CD94u);                  /* 0x08E14E pea.l $61cd94.l */
    push_long(m, r, 0x0008E1DDu);                  /* 0x08E154 move.l #$8e1dd,-(a7) */
    push_long(m, r, 0x0008E160u);                  /* 0x08E15A jsr $5688.l */
    Pb_005688(m, r);
    r->a[7] += 10u;                                /* 0x08E160 lea.l $a(a7),a7 */

    r->a[7] += 4u;                                 /* 0x08E164 rts */
    return 0;
}
