/* ROM 0x159084: add 2 to the 16-bit counter at A5+0x1C10, nothing else. */
#include "ea_auto.h"

int Ea_159084(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t v = (uint16_t)(rd16(m, a5 + 0x1C10u) + 2u);   /* 0x159084 addi.w #$2,$1c10(a5) */
    wr16(m, a5 + 0x1C10u, v);                              /* 0x15908A (rts) */
    r->a[7] += 4u;                                         /* rts pops the return address */
    return 0;
}
