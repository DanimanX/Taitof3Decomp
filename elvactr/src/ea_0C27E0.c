/* ROM 0x0C27E0: clear the object's nine-long work block at A4+0x0E and seed
 * the three "none" ids at A4+0x30/+0x34/+0x38 with -1. A0 ends at A4+0x2E:
 *
 *   0C27E0  a0 = A4+0x0E ; clr.l (a0)+ x8  (A4+0x0E..A4+0x2D)
 *   0C27F4  l(A4+0x30) = l(A4+0x34) = l(A4+0x38) = 0xFFFFFFFF
 *   0C280C  rts */
#include "ea_auto.h"

int Ea_0C27E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = a4 + 0x0Eu;                    /* 0x0C27E0 lea.l $e(a4),a0 */
    int i;

    for (i = 0; i < 8; i++) {                    /* 0x0C27E4..0x0C27F2 clr.l (a0)+ */
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    r->a[0] = a0;                                /* A0 = A4+0x2E */
    wr32(m, a4 + 0x30u, 0xFFFFFFFFu);            /* 0x0C27F4 */
    wr32(m, a4 + 0x34u, 0xFFFFFFFFu);            /* 0x0C27FC */
    wr32(m, a4 + 0x38u, 0xFFFFFFFFu);            /* 0x0C2804 */
    r->a[7] += 4u;                               /* 0x0C280C rts */
    return 0;
}
