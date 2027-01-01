/* ROM 0x063B9E: load callback pointer A4+0x14 into A0 and tail-jump to (A0). */
#include "pb_auto.h"

int Pb_063B9E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t target = rd32(m, r->a[4] + 0x14u);     /* 0x063B9E movea.l $14(a4), a0 */

    r->a[0] = target;
    if (target == 0x00063CEEu) {                    /* 0x063BA2 jmp (a0) */
        return Pb_063CEE(m, r);
    }
    if (target == 0x00063BAAu) {
        return Pb_063BAA(m, r);
    }
    return -1;
}
