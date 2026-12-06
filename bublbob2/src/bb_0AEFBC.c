/* ROM 0x0AEFBC: color-2 entry of the pickup handler table at 0x0AF1C4: select
 * pickup type 2 and run the pickup dispatcher 0x0AE7D8 (which returns to the
 * caller of this table entry). */
#include "bb_auto.h"

int Bb_0AEFBC(const f3mem_t *m, f3regs_t *r)
{
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 2u;   /* 0x0AEFBC move.w #$2,d3 */
    return Bb_0AE7D8(m, r);                   /* 0x0AEFC0 jmp 0x0AE7D8 (its rts pops our return) */
}
