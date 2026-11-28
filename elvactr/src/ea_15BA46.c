/* ROM 0x15BA46: write immediate word 0x22 to the 16-bit offset $54 from A4 */
#include "ea_auto.h"

int Ea_15BA46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x54u, 0x22u);                    /* 0x15BA46 move.w #$22, $54(a4) */

    r->a[7] = r->a[7] + 4u;                        /* 0x15BA4C rts */
    return 0;
}
