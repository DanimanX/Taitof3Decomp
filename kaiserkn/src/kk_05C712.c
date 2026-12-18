/* ROM 0x05C712: zero-fill 4 KiB at 0x613000..0x613FFF, preserving D0-D1/A0-A1. */
#include "kk_auto.h"

int Kk_05C712(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0;

    r->a[7] = sp - 16u;                                            /* 0x05C712 movem.l d0-d1/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    for (a0 = 0x00613000u; (int32_t)a0 < 0x00614000; a0 += 4u) {   /* 0x05C716..0x05C730 lea $613000,a0..a1 ; adda.l #$1000,a1 ; clr loop */
        wr32(m, a0, 0u);                                           /* 0x05C728 move.l #$0,(a0)+ */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x05C732 movem.l (a7)+,d0-d1/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                             /* 0x05C736 rts */
    return 0;
}
