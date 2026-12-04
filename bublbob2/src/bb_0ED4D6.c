/* ROM 0x0ED4D6: count consecutive inactive samples for one coin input. */
#include "bb_auto.h"

int Bb_0ED4D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t mask = 1u << (r->d[2] & 31u);

    if ((r->d[1] & mask) || rd8(m, r->a[5] - 0x7E62u)) { /* 0x0ED4D6-0x0ED4DE */
        wr8(m, a0, 0u);                            /* 0x0ED4EC */
    } else {
        uint8_t count = (uint8_t)(rd8(m, a0) + 1u); /* 0x0ED4E0 */

        wr8(m, a0, count);
        /* 0x0ED516 enters the nonreturning Line-A error handler. */
        if (count > 0x1Eu)                         /* 0x0ED4E2-0x0ED4E6 */
            return -1;
    }
    r->a[7] += 4u;                                 /* 0x0ED4EA / 0x0ED4EE */
    return 0;
}
