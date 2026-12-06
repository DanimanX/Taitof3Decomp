/* ROM 0x0AEFC4: color-3 entry of the pickup handler table at 0x0AF1C4: clear
 * the low word of D5 and run the level raise 0x0AE84C (which returns to the
 * caller of this table entry). */
#include "bb_auto.h"

int Bb_0AEFC4(const f3mem_t *m, f3regs_t *r)
{
    r->d[5] &= 0xFFFF0000u;   /* 0x0AEFC4 clr.w d5 */
    return Bb_0AE84C(m, r);   /* 0x0AEFC6 jmp 0x0AE84C (its rts pops our return) */
}
