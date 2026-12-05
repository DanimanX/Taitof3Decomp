/* ROM 0x09E2AE: load an ending-scene sprite set: index A5+0x2446 (word) selects
 * index 1..14 picks a descriptor long from 0x09E2C0[idx], which 0x00CFE6 installs. */
#include "bb_auto.h"

int Bb_09E2AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 + 0x2446u);               /* 0x09E2AE move.w $2446(a5),d0 */
    int32_t idx = (int16_t)d0;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = rd32(m, 0x0009E2C0u + (uint32_t)idx * 4u); /* 0x09E2B6 movea.l $8(a16,d0.w*4),a0 */
    push_long(m, r, 0x0009E2C2u);                      /* 0x09E2BC jsr $cfe6.l */
    if (Bb_00CFE6(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                     /* 0x09E2C2 rts */
    return 0;
}
