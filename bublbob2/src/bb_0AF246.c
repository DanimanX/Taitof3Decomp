/* ROM 0x0AF246: set the flag at A5+0x6AA2 and clear the handler slot. */
#include "bb_auto.h"

int Bb_0AF246(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] + 0x6AA2u, 1u); /* 0x0AF246 */
    wr32(m, r->a[4], 0u);           /* 0x0AF24C */
    r->a[7] += 4u;                  /* 0x0AF24E */
    return 0;
}
