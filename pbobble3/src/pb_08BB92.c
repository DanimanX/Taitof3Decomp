/* ROM 0x08BB92: compute tilemap layer pointers A0 and A1 for layer D0.w&3 at word offset D1.w plus A5-0x0626. */
#include "pb_auto.h"

int Pb_08BB92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)(r->d[0] & 3u);         /* 0x08BB92 andi.w #$3,d0 */
    uint32_t a0 = rd32(m, 0x0008BBB8u + (uint32_t)d0 * 4u); /* 0x08BB96 movea.l $8bbb8(pc,d0.w*4),a0 */
    uint32_t a1 = rd32(m, 0x0008BBC8u + (uint32_t)d0 * 4u); /* 0x08BB9E movea.l $8bbc8(pc,d0.w*4),a1 */
    uint32_t row_off = (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u);
    uint32_t col_off = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];

    a0 += row_off;                                  /* 0x08BBA6 adda.w -$626(a5),a0 */
    a1 += row_off;                                  /* 0x08BBAA adda.w -$626(a5),a1 */
    a0 += col_off;                                  /* 0x08BBAE adda.w d1,a0 */
    a0 += col_off;                                  /* 0x08BBB0 adda.w d1,a0 */
    a1 += col_off;                                  /* 0x08BBB2 adda.w d1,a1 */
    a1 += col_off;                                  /* 0x08BBB4 adda.w d1,a1 */

    r->d[0] = set_word(r->d[0], d0);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x08BBB6 rts */
    return 0;
}
