/* ROM 0x05C738: zero-fill 4 KiB at 0x610000..0x610FFF, preserving D0-D1/A0. */
#include "kk_auto.h"

int Kk_05C738(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0;

    r->a[7] = sp - 12u;                                            /* 0x05C738 movem.l d0-d1/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    for (a0 = 0x00610000u; (int32_t)a0 < 0x00611000; a0 += 4u) {   /* 0x05C73C..0x05C74E lea $610000,a0 ; clr loop */
        wr32(m, a0, 0u);                                           /* 0x05C742 move.l #0,(a0)+ */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x05C752 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                                             /* 0x05C756 rts */
    return 0;
}
