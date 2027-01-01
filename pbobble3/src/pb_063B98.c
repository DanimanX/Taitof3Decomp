/* ROM 0x063B98: tail-jump to object handler at A4+0x10. */
#include "pb_auto.h"

int Pb_063B98(const f3mem_t *m, f3regs_t *r)
{
    uint32_t target = rd32(m, r->a[4] + 0x10u);     /* 0x063B98 movea.l $10(a4), a0 */

    r->a[0] = target;
    switch (target) {                               /* 0x063B9C jmp (a0) */
    case 0x00063BAAu:
        return Pb_063BAA(m, r);
    case 0x00063CEEu:
        return Pb_063CEE(m, r);
    default:
        return -1;
    }
}
