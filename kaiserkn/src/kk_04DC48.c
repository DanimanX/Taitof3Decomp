/* ROM 0x04DC48: add two 16-bit values from stack args (via A6) to D2/D3, then subtract two 16-bit values from A5-relative memory */
#include "kk_auto.h"

int Kk_04DC48(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t sp = r->a[7];

    /* 0x04DC48  add.w (a6), d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) |
              ((uint16_t)(r->d[2] + (int16_t)rd16(m, a6)));

    /* 0x04DC4A  add.w $2(a6), d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) |
              ((uint16_t)(r->d[3] + (int16_t)rd16(m, a6 + 2u)));

    /* 0x04DC4E  sub.w -$7eb4(a5), d2  =>  addr = 0x408000 - 0x7EB4 = 0x40014C */
    r->d[2] = (r->d[2] & 0xFFFF0000u) |
              ((uint16_t)(r->d[2] - (int16_t)rd16(m, a5 - 0x7EB4u)));

    /* 0x04DC52  sub.w -$7ebc(a5), d3  =>  addr = 0x408000 - 0x7EBC = 0x400144 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) |
              ((uint16_t)(r->d[3] - (int16_t)rd16(m, a5 - 0x7EBCu)));

    /* 0x04DC56  rts */
    r->a[7] = sp + 4u;
    return 0;
}
