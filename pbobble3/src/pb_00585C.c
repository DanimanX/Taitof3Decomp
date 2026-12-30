/* ROM 0x00585C: clear buffer 0x610000..0x610FFF (0x400 longs) and reset A5-0x670 / A5-0x668 / A5-0x664 to 0. */
#include "pb_auto.h"

int Pb_00585C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = 0x00610000u;
    uint16_t d0_w;

    r->a[7] = sp - 16u;                             /* 0x00585C movem.l d0-d1/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    for (d0_w = 0x03FFu; ; d0_w--) {                /* 0x005860..0x00586E */
        wr32(m, a0, 0u);
        a0 += 4u;
        if (d0_w == 0u) {
            break;
        }
    }

    wr32(m, a5 - 0x0670u, 0u);                      /* 0x005874 move.l d0,-$670(a5) */
    wr32(m, a5 - 0x0668u, 0u);                      /* 0x005878 move.l d0,-$668(a5) */
    wr32(m, a5 - 0x0664u, 0u);                      /* 0x00587C move.l d0,-$664(a5) */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x005880 movem.l (a7)+,d0-d1/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                              /* 0x005884 rts */
    return 0;
}
