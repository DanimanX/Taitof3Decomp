/* ROM 0x15BA56: store 0x12 to A4+0x54 and return */
#include "ea_auto.h"

int Ea_15BA56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    wr16(m, a4 + 0x54u, 0x12u);    /* 0x15BA56 move.w #$12, $54(a4) */
    r->a[7] += 4u;                 /* 0x15BA5C rts */
    return 0;
}
