/* ROM 0x159074: add 4 to the 16-bit counter at A5+0x1C10 (0x409C10), then rts.
 *
 *   159074  addi.w #$4,$1c10(a5)
 *   15907A  rts
 *
 * No other register or memory byte is touched; the rts pops the return
 * address (A7 = entry SP + 4). */
#include "ea_auto.h"

int Ea_159074(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x1C10u, (uint16_t)(rd16(m, a5 + 0x1C10u) + 4u)); /* 0x159074 */
    r->a[7] += 4u;                                                 /* 0x15907A rts */
    return 0;
}
