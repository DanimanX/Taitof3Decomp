/* ROM 0x0AE430: count down the results display and signal completion. */
#include "bb_auto.h"

int Bb_0AE430(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t timer = rd16(m, a4 + 0x26u);             /* 0x0AE430 */
    wr16(m, a4 + 0x26u, (uint16_t)(timer - 1u));
    if (timer == 0u) {                               /* 0x0AE434 */
        wr16(m, a5 + 0x102u, 0xFFFFu);                /* 0x0AE436 */
        wr8(m, a5 + 0x1F6u, 1u);                     /* 0x0AE43C */
        wr8(m, a5 + 0x6A61u, rd8(m, a5 + 0x6A61u) | 1u); /* 0x0AE442 */
        wr8(m, a5 + 0x6CE6u, 0u);                    /* 0x0AE448 */
        wr32(m, a4, 0u);                             /* 0x0AE44C */
    }
    r->a[7] += 4u;                                   /* 0x0AE44E */
    return 0;
}
