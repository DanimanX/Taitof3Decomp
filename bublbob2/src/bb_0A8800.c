/* ROM 0x0A8800: latch the enemy's current (X, Y) word position into A6+0x68 /
 * A6+0x6A, setting bit 6 of A6+0x64 (and clearing A6+0x6C) when A6+0x6C == 5
 * or bit 6 of A6+0x65 otherwise. */
#include "bb_auto.h"

int Bb_0A8800(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x6Cu) != 5u) {                     /* 0x0A8800-0x0A8806 */
        wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) | 0x40u)); /* 0x0A8808 */
        wr16(m, a6 + 0x68u, rd16(m, a6 + 0x06u));      /* 0x0A880E */
        wr16(m, a6 + 0x6Au, rd16(m, a6 + 0x0Au));      /* 0x0A8814 */
        r->a[7] += 4u;                                  /* 0x0A881A rts */
        return 0;
    }
    wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) | 0x40u)); /* 0x0A881C */
    wr16(m, a6 + 0x68u, rd16(m, a6 + 0x06u));          /* 0x0A8822 */
    wr16(m, a6 + 0x6Au, rd16(m, a6 + 0x0Au));          /* 0x0A8828 */
    wr8(m, a6 + 0x6Cu, 0u);                             /* 0x0A882E */
    r->a[7] += 4u;                                      /* 0x0A8832 rts */
    return 0;
}
