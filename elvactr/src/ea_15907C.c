/* ROM 0x15907C: add 3 to the 16-bit counter word at A5+0x1C10, then return.
 *
 *   15907C  addi.w #$3,$1c10(a5)   ; word at 0x409C10 += 3 (flags only)
 *   159082  rts
 *
 * No other register or memory byte changes. */
#include "ea_auto.h"

int Ea_15907C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t v;

    v = rd16(m, a5 + 0x1C10u);                     /* 0x15907C */
    wr16(m, a5 + 0x1C10u, (uint16_t)(v + 3u));

    r->a[7] += 4u;                                 /* 0x159082 rts */
    return 0;
}
