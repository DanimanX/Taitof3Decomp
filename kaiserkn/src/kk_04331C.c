/* ROM 0x04331C: branch directly to Kk_043336 to populate 12-stage tournament opponent order at A5+0x456E. */
#include "kk_auto.h"

int Kk_04331C(const f3mem_t *m, f3regs_t *r)
{
    return Kk_043336(m, r);                                        /* 0x04331C bra.b $43336 */
}
