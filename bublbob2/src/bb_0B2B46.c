/* ROM 0x0B2B46: clear the difficulty adjustment. */
#include "bb_auto.h"

int Bb_0B2B46(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] + 0x6D3Eu, 0u); /* 0x0B2B46 */
    r->a[7] += 4u;                  /* 0x0B2B4A */
    return 0;
}
