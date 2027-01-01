/* ROM 0x0640D6: tail-jump to object callback [A4+0x10]. */
#include "pb_auto.h"

int Pb_0640D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t target = rd32(m, r->a[4] + 0x10u);    /* 0x0640D6 jmp ([$10, a4]) */

    switch (target) {
    case 0x00064324u:
        return Pb_064324(m, r);
    case 0x000645D4u:
        return Pb_0645D4(m, r);
    default:
        return -1;
    }
}
