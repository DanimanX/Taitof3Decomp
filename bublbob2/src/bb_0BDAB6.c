/* ROM 0x0BDAB6: reload enemy decision timer +0x60 and toggle +0x67 when N flag is set, then clear +0x64. */
#include "bb_auto.h"

int Bb_0BDAB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (r->sr & 8u) {                          /* 0x0BDAB6 bpl.b 0x0BDACA */
        uint16_t d1 = rd16(m, a6 + 0x7Au);     /* 0x0BDAB8 */

        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        wr16(m, a6 + 0x60u, d1);               /* 0x0BDABC */
        wr8(m, a6 + 0x64u, 0u);                /* 0x0BDAC0 */
        wr8(m, a6 + 0x67u, (uint8_t)(rd8(m, a6 + 0x67u) ^ 1u)); /* 0x0BDAC4 */
    }
    wr8(m, a6 + 0x64u, 0u);                    /* 0x0BDACA */
    r->a[7] += 4u;                             /* 0x0BDACE */
    return 0;
}
