/* ROM 0x0B2B4C: increment the difficulty adjustment and cap it at 31. */
#include "bb_auto.h"

int Bb_0B2B4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t adjustment = r->a[5] + 0x6D3Eu;
    uint16_t next = (uint16_t)(rd16(m, adjustment) + 1u);

    wr16(m, adjustment, next);         /* 0x0B2B4C */
    if ((int16_t)next >= 0x20)          /* 0x0B2B50-0x0B2B56 */
        wr16(m, adjustment, 0x1Fu);    /* 0x0B2B58 */
    r->a[7] += 4u;                     /* 0x0B2B5E */
    return 0;
}
