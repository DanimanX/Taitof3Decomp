/* ROM 0x0AEFCA: color-1 entry of the pickup handler table at 0x0AF1C4: select
 * pickup type 1 and run the pickup dispatcher 0x0AE7D8. */
#include "bb_auto.h"

int Bb_0AEFCA(const f3mem_t *m, f3regs_t *r)
{
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 1u;   /* 0x0AEFCA move.w #$1,d3 */
    return Bb_0AE7D8(m, r);                   /* 0x0AEFCE jmp 0x0AE7D8 (its rts pops our return) */
}
