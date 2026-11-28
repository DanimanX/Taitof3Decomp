/* ROM 0x15BA3E: write 0x1a to the word at A4+0x54 */
#include "ea_auto.h"

int Ea_15BA3E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    wr16(m, r->a[4] + 0x54, 0x1a);
    r->a[7] = sp + 4;
    return 0;
}
