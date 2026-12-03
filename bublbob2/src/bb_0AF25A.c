/* ROM 0x0AF25A: set the flag at A5+0x6CF2 and clear the handler slot. */
#include "bb_auto.h"

int Bb_0AF25A(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] + 0x6CF2u, 1u); /* 0x0AF25A */
    wr32(m, r->a[4], 0u);           /* 0x0AF260 */
    r->a[7] += 4u;                  /* 0x0AF262 */
    return 0;
}
