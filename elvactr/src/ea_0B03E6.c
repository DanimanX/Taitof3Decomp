/* ROM 0x0B03E6: set the word at A4+0x4E (object substate) to 2 and return. */
#include "ea_auto.h"

int Ea_0B03E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    wr16(m, r->a[4] + 0x4Eu, 2u);   /* 0x0B03E6 move.w #$2,$4e(a4) */
    r->a[7] = sp + 4u;              /* 0x0B03EC rts */
    return 0;
}
