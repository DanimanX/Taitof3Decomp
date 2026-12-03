/* ROM 0x0D36EA: save the current integer Y for the next update. */
#include "bb_auto.h"

int Bb_0D36EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    wr16(m, a6 + 0x66u, rd16(m, a6 + 0xAu));             /* 0x0D36EA */
    r->a[7] += 4u;                                      /* 0x0D36F0 */
    return 0;
}
