/* ROM 0x0058DA: clear sprite/object buffer 0x613000..0x613FFF and reset
 * three pointers at A5-0x640, A5-0x638, A5-0x634. */
#include "pb_auto.h"

int Pb_0058DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t d0;

    r->a[7] = sp - 20u;                                 /* 0x0058DA movem.l d0-d2/a0-a1,-(SP) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);

    a0 = 0x00613000u;                                   /* 0x0058DE lea $613000.l,a0 */
    d0 = 0x03FFu;                                       /* 0x0058E4 move.w #$3ff,d0 */
    do {                                                /* 0x0058E8..0x0058EC */
        wr32(m, a0, 0u);                                /* 0x0058EA move.l d1,(a0)+ */
        a0 += 4u;
    } while (d0-- != 0u);

    wr32(m, a5 - 0x0640u, 0u);                          /* 0x0058F0..0x0058F2 */
    wr32(m, a5 - 0x0638u, 0u);                          /* 0x0058F6 */
    wr32(m, a5 - 0x0634u, 0u);                          /* 0x0058FA */

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0058FE movem.l (SP)+,d0-d2/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                                  /* 0x005902 rts */
    return 0;
}
