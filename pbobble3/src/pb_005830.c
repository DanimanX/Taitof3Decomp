/* ROM 0x005830: clear 30x20 tilemap region (0x61C000, stride 0x80, 20 longs per row). */
#include "pb_auto.h"

int Pb_005830(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint32_t a0 = 0x0061C000u;                      /* 0x005834 lea.l $61c000.l, a0 */
    uint16_t d1, d2;

    r->a[7] = save_sp;                              /* 0x005830 movem.l d0-d3/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->a[0]);

    for (d1 = 0x001Du; ; d1--) {                    /* 0x00583C..0x005852 dbra d1, $5840 */
        uint32_t row = a0;                          /* 0x005844 move.l a0, d3 */
        for (d2 = 0x0013u; ; d2--) {                /* 0x005840..0x005848 dbra d2, $5846 */
            wr32(m, a0, 0u);                        /* 0x005846 move.l d0, (a0)+ */
            a0 += 4u;
            if (d2 == 0u) {
                break;
            }
        }
        a0 = row + 0x80u;                           /* 0x00584C..0x00584E movea.l d3, a0 ; lea $80(a0), a0 */
        if (d1 == 0u) {
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x005856 movem.l (a7)+, d0-d3/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x00585A rts */
    return 0;
}
