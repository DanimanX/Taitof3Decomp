/* ROM 0x1590B4: clear the 16-bit timer/counter word at A5+0x1C10 (0x409C10). */
#include "ea_auto.h"

int Ea_1590B4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x1C10u, 0u);                     /* 0x1590B4 move.w #$0,$1c10(a5) */
    r->a[7] += 4u;                                 /* 0x1590BA rts pops the return PC */
    return 0;
}
