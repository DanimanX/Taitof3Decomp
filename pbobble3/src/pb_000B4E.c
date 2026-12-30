/* ROM 0x000B4E: thunk branching to Pb_000B66. */
#include "pb_auto.h"

int Pb_000B4E(const f3mem_t *m, f3regs_t *r)
{
    return Pb_000B66(m, r);                         /* 0x000B4E bra.b $b66 */
}
