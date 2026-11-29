/* ROM 0x13840E: three-axis lookup - pick one of three per-axis word tables with
 * D1.w and read the entry at D0.w from each:
 *
 *   13840E  movea.l $138434(pc,d1.w*4),a0    (long tables at 0x138434/0x138440/
 *   138416  movea.l $138440(pc,d1.w*4),a1     0x13844C, each 3 entries pointing
 *   13841E  movea.l $13844C(pc,d1.w*4),a2     at a word table)
 *   138426  d1.w = (a0,d0.w*2) ; d2.w = (a1,d0.w*2) ; d3.w = (a2,d0.w*2) ; rts
 *
 * Both indices are word-sized and sign-extended before scaling.
 */
#include "ea_auto.h"

int Ea_13840E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    int32_t d1w = (int16_t)(uint16_t)r->d[1];
    int32_t d0w = (int16_t)(uint16_t)r->d[0];
    uint32_t a0, a1, a2;
    uint32_t off0 = (uint32_t)(d0w * 2);

    a0 = rd32(m, 0x138434u + (uint32_t)(d1w * 4));  /* 0x13840E */
    a1 = rd32(m, 0x138440u + (uint32_t)(d1w * 4));  /* 0x138416 */
    a2 = rd32(m, 0x13844Cu + (uint32_t)(d1w * 4));  /* 0x13841E */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;

    r->d[1] = set_word(r->d[1], rd16(m, a0 + off0));   /* 0x138426 */
    r->d[2] = set_word(r->d[2], rd16(m, a1 + off0));   /* 0x13842A */
    r->d[3] = set_word(r->d[3], rd16(m, a2 + off0));   /* 0x13842E */
    r->a[7] = sp + 4u;                                 /* 0x138432 rts */
    return 0;
}
