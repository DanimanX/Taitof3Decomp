/* ROM 0x15908C: increment the word at A5+0x1C10 */
#include "ea_auto.h"

int Ea_15908C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x15908C addi.w #$1, $1c10(a5) */
    uint16_t v = rd16(m, a5 + 0x1C10u);
    v += 1;
    wr16(m, a5 + 0x1C10u, v);

    r->a[7] = r->a[7] + 4u;
    return 0;
}
