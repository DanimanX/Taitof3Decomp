/* ROM 0x0AF250: set the flag at A5+0x6AA3 and clear the handler slot. */
#include "bb_auto.h"

int Bb_0AF250(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] + 0x6AA3u, 1u); /* 0x0AF250 */
    wr32(m, r->a[4], 0u);           /* 0x0AF256 */
    r->a[7] += 4u;                  /* 0x0AF258 */
    return 0;
}
