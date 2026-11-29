/* ROM 0x000C18: unpack the palette/colour upload list at 0x416000 into palette
 * RAM 0x440000. 0x417240 is the record count; each 8-byte record is
 * {count.w, src.l, dst.w} and copies count+1 longs to 0x440000+dst.w, dst
 * stepping by 4. Both counts are DBcc counters (they end at 0xFFFF) and the
 * count word 0x417240 is cleared after the run. */
#include "ea_auto.h"

int Ea_000C18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1 = r->d[1], d2 = r->d[2], d3;
    uint32_t a3 = r->a[3];

    r->a[0] = 0x00440000u;                         /* 0x000C18 lea.l $440000.l,a0 */
    wr16(m, 0x00417242u, 0u);                      /* 0x000C1E clr.w $417242.l */
    r->a[2] = 0x00416000u;                         /* 0x000C24 lea.l $416000.l,a2 */
    d3 = set_word(r->d[3], rd16(m, 0x00417240u));  /* 0x000C2A move.w $417240.l,d3 */
    goto outer_test;                               /* 0x000C30 bra.b $c4c */

outer_body:
    d2 = set_word(d2, rd16(m, r->a[2]));           /* 0x000C32 move.w (a2),d2 */
    a3 = rd32(m, r->a[2] + 0x0002u);               /* 0x000C34 movea.l $2(a2),a3 */
    d1 = set_word(d1, rd16(m, r->a[2] + 0x0006u)); /* 0x000C38 move.w $6(a2),d1 */
    goto inner_test;                               /* 0x000C3C bra.b $c44 */

inner_body:
    /* 0x000C3E move.l (a3)+,(a0,d1.w) */
    wr32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)(uint16_t)d1, rd32(m, a3));
    a3 += 4u;
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 4u)); /* 0x000C42 addq.w #4,d1 */

inner_test:
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 1u)); /* 0x000C44 dbra d2 */
    if ((uint16_t)d2 != 0xFFFFu)
        goto inner_body;

    r->d[1] = d1;
    r->d[2] = d2;
    r->a[2] += 8u;                                 /* 0x000C48 lea.l $8(a2),a2 */

outer_test:
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 1u)); /* 0x000C4C dbra d3 */
    if ((uint16_t)d3 != 0xFFFFu)
        goto outer_body;

    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[3] = a3;
    wr16(m, 0x00417240u, 0u);                      /* 0x000C50 clr.w $417240.l */
    r->a[7] += 4u;                                 /* 0x000C56 rts */
    return 0;
}
