/* ROM 0x00580C: clear tilemap/buffer 0x61C000..0x61DFFF (0x800 longs) and reset A5-0x630 / A5-0x62C to 0. */
#include "pb_auto.h"

int Pb_00580C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = 0x0061C000u;
    uint16_t d0_w;

    r->a[7] = sp - 12u;                             /* 0x00580C movem.l d0-d1/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    for (d0_w = 0x07FFu; ; d0_w--) {                /* 0x005810..0x00581E */
        wr32(m, a0, 0u);
        a0 += 4u;
        if (d0_w == 0u) {
            break;
        }
    }

    wr16(m, a5 - 0x0630u, 0u);                      /* 0x005822 move.w d1,-$630(a5) */
    wr16(m, a5 - 0x062Cu, 0u);                      /* 0x005826 move.w d1,-$62c(a5) */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x00582A movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                              /* 0x00582E rts */
    return 0;
}
