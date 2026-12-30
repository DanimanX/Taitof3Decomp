/* ROM 0x005904: clear 0x400 longs (4 KiB) at 0x614000..0x614FFF. */
#include "pb_auto.h"

int Pb_005904(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = 0x00614000u;                      /* 0x005908 lea.l $614000.l, a0 */
    uint16_t d0_w;

    r->a[7] = sp - 12u;                             /* 0x005904 movem.l d0-d1/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    for (d0_w = 0x03FFu; ; d0_w--) {                /* 0x00590E..0x005916 */
        wr32(m, a0, 0u);                            /* 0x005914 move.l d1, (a0)+ */
        a0 += 4u;
        if (d0_w == 0u) {
            break;
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x00591A movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                              /* 0x00591E rts */
    return 0;
}
