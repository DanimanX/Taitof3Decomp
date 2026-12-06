/* ROM 0x0AEFD2: color-0 entry of the pickup handler table at 0x0AF1C4: select
 * pickup type 0 and run the pickup dispatcher 0x0AE7D8. */
#include "bb_auto.h"

int Bb_0AEFD2(const f3mem_t *m, f3regs_t *r)
{
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0u;   /* 0x0AEFD2 move.w #$0,d3 */
    return Bb_0AE7D8(m, r);                   /* 0x0AEFD6 jmp 0x0AE7D8 (its rts pops our return) */
}
