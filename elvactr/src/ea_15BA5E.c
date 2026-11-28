/* ROM 0x15BA5E: write 10 to the word at A4+0x54 */
#include "ea_auto.h"

int Ea_15BA5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    wr16(m, r->a[4] + 0x54u, 0x000Au); /* 0x15BA5E move.w #$a, $54(a4) */
    r->a[7] = sp + 4u;                  /* 0x15BA64 rts */
    return 0;
}
