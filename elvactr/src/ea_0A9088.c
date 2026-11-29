/* ROM 0x0A9088: set the long at A4+0x64 to 0xFFFE0000 */
#include "ea_auto.h"

int Ea_0A9088(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    wr32(m, r->a[4] + 0x64u, 0xFFFE0000u);         /* 0x0A9088 */
    r->a[7] = sp + 4u;                              /* 0x0A9090 rts */
    return 0;
}
