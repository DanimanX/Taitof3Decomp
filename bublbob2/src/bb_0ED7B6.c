/* ROM 0x0ED7B6: clear timed callback slots whose tag differs from D0.B. */
#include "bb_auto.h"

int Bb_0ED7B6(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0ED7B6 / 0x0ED7D2: D7 and A0 are preserved. */
    uint32_t slot = r->a[5] - 0x795Cu;         /* 0x0ED7BA */
    uint8_t tag = (uint8_t)r->d[0];

    for (unsigned i = 0; i < 8u; ++i) {      /* 0x0ED7BE / 0x0ED7CE */
        if (rd8(m, slot + 1u) != tag) {      /* 0x0ED7C0 / 0x0ED7C4 */
            wr8(m, slot, 0u);               /* 0x0ED7C6 */
            wr8(m, slot + 1u, 0u);          /* 0x0ED7C8 */
        }
        slot += 8u;                        /* 0x0ED7CC */
    }
    r->a[7] += 4u;                          /* 0x0ED7D6 */
    return 0;
}
