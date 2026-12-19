/* ROM 0x04DC38: add two stack words to D2/D3, then subtract two A5-relative words */
#include "kk_auto.h"

int Kk_04DC38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t sp = r->a[7];

    /* 0x04DC38  add.w (a6), d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | ((uint16_t)(r->d[2] + rd16(m, a6)));

    /* 0x04DC3A  add.w $2(a6), d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | ((uint16_t)(r->d[3] + rd16(m, a6 + 2u)));

    /* 0x04DC3E  sub.w -$7ed4(a5), d2  =>  addr = 0x408000 - 0x7ED4 = 0x40012C */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | ((uint16_t)(r->d[2] - rd16(m, a5 - 0x7ED4u)));

    /* 0x04DC42  sub.w -$7edc(a5), d3  =>  addr = 0x408000 - 0x7EDC = 0x400124 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | ((uint16_t)(r->d[3] - rd16(m, a5 - 0x7EDCu)));

    /* 0x04DC46  rts */
    r->a[7] = sp + 4u;
    return 0;
}
