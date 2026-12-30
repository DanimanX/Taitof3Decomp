/* ROM 0x005518: scale X-flip offset D6.w by 4, add to A1, and set row/col strides D5 = -4 and D6 = 0x80. */
#include "pb_auto.h"

int Pb_005518(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d6 = (uint16_t)(r->d[6] << 2);     /* 0x005518 lsl.w #$2, d6 */

    r->d[6] = set_word(r->d[6], d6);
    r->a[1] += (uint32_t)(int32_t)(int16_t)d6;  /* 0x00551A adda.w d6, a1 */
    r->d[5] = set_word(r->d[5], 0xFFFCu);       /* 0x00551C move.w #$fffc, d5 */
    r->d[6] = set_word(r->d[6], 0x0080u);       /* 0x005520 move.w #$80, d6 */
    (void)m;
    r->a[7] += 4u;                              /* 0x005524 rts */
    return 0;
}
