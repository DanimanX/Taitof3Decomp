/* ROM 0x063BA4: load callback pointer A4+0x18 into A0 and tail-jump to (A0). */
#include "pb_auto.h"

int Pb_063BA4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t target = rd32(m, r->a[4] + 0x18u);     /* 0x063BA4 movea.l $18(a4), a0 */

    r->a[0] = target;
    if (target == 0x00063CEEu) {                    /* 0x063BA8 jmp (a0) */
        return Pb_063CEE(m, r);
    }
    if (target == 0x00063BAAu) {
        return Pb_063BAA(m, r);
    }
    return -1;
}
