/* ROM 0x0ED6A4: set the flag at A5-0x7D8C. */
#include "bb_auto.h"

int Bb_0ED6A4(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] - 0x7D8Cu, 0xFFu); /* 0x0ED6A4 */
    r->a[7] += 4u;                     /* 0x0ED6A8 */
    return 0;
}
