/* ROM 0x003FEA: call routine at 0x3FF4, then branch to 0x3FB6 */
#include "ea_auto.h"

int Ea_003FEA(const f3mem_t *m, f3regs_t *r)
{
    Ea_003FF4(m, r);
    return 0;
}
