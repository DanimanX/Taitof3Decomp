/* ROM 0x0B2B3E: set the difficulty adjustment to 16. */
#include "bb_auto.h"

int Bb_0B2B3E(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] + 0x6D3Eu, 0x10u); /* 0x0B2B3E */
    r->a[7] += 4u;                     /* 0x0B2B44 */
    return 0;
}
