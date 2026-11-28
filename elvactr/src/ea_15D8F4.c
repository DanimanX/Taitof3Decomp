/* ROM 0x15D8F4: store 0x0A into the word at A4+0x54 */
#include "ea_auto.h"

int Ea_15D8F4(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x54u, 0x000Au);  /* 0x15D8F4 move.w #$a, $54(a4) */
    r->a[7] += 4u;                       /* 0x15D8FA rts */
    return 0;
}
