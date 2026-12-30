/* ROM 0x005920: clear 0x400 longs (4096 bytes) at 0x615000..0x615FFF. */
#include "pb_auto.h"

int Pb_005920(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t d0;

    r->a[7] = sp - 12u;                                 /* 0x005920 movem.l d0-d1/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    a0 = 0x00615000u;                                   /* 0x005924 lea.l $615000.l,a0 */
    d0 = 0x03FFu;                                       /* 0x00592A move.w #$3ff,d0 */
    do {                                                /* 0x00592E..0x005932 */
        wr32(m, a0, 0u);                                /* 0x005930 move.l d1,(a0)+ */
        a0 += 4u;
    } while (d0-- != 0u);

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x005936 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                                  /* 0x00593A rts */
    return 0;
}
