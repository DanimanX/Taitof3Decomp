/* ROM 0x04DC28: offset (D2.w, D3.w) by word pair at (A6) minus camera origin at A5-0x7EC4 / A5-0x7ECC. */
#include "kk_auto.h"

int Kk_04DC28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];

    d2w = (uint16_t)(d2w + rd16(m, a6));                           /* 0x04DC28 add.w (a6),d2 */
    d3w = (uint16_t)(d3w + rd16(m, a6 + 2u));                      /* 0x04DC2A add.w $2(a6),d3 */
    d2w = (uint16_t)(d2w - rd16(m, (uint32_t)((int32_t)a5 - 0x7EC4))); /* 0x04DC2E sub.w -$7ec4(a5),d2 */
    d3w = (uint16_t)(d3w - rd16(m, (uint32_t)((int32_t)a5 - 0x7ECC))); /* 0x04DC32 sub.w -$7ecc(a5),d3 */

    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->a[7] += 4u;                                                 /* 0x04DC36 rts */
    return 0;
}
