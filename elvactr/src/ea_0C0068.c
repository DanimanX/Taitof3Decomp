/* ROM 0x0C0068: check word at A4+0x106, branch to 0xC2A68 if positive, else clear D0 and return */
#include "ea_auto.h"

int Ea_0C0068(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t val = rd16(m, a4 + 0x106u);

    if (val > 0) {
        /* 0x0C006C bgt.w $c2a68 */
        return 0;
    }

    /* 0x0C0070 moveq #$0, d0 */
    r->d[0] = 0;

    /* 0x0C0072 rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
