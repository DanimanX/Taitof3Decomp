/* ROM 0x15BA4E: store 0x1A into the word at A4+0x54 */
#include "ea_auto.h"

int Ea_15BA4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    wr16(m, a4 + 0x54u, 0x1Au);          /* 0x15BA4E move.w #$1a, $54(a4) */

    r->a[7] = sp + 4u;                   /* 0x15BA54 rts */
    return 0;
}
