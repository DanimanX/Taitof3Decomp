/* ROM 0x0AD872: install the pending object pointer when the countdown
 * underflows or the transition flag is set, then clear the caller object. */
#include "bb_auto.h"

int Bb_0AD872(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    if ((rd8(m, a5 + 0x6A61u) & 1u) == 0u) {         /* 0x0AD872-0x0AD878 */
        uint16_t timer = rd16(m, a4 + 0x26u);

        wr16(m, a4 + 0x26u, (uint16_t)(timer - 1u));   /* 0x0AD87A */
        if (timer != 0u) {                            /* 0x0AD87E */
            r->a[7] += 4u;                              /* 0x0AD880 */
            return 0;
        }
    }
    wr32(m, a5 + 0x158u, rd32(m, a5 + 0x6CA4u));      /* 0x0AD882 */
    wr32(m, a4, 0u);                                    /* 0x0AD888 */
    r->a[7] += 4u;                                      /* 0x0AD88A */
    return 0;
}
