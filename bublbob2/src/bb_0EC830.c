/* ROM 0x0EC830: add the menu item coordinates to the menu origin. */
#include "bb_auto.h"

int Bb_0EC830(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t origin, item;
    uint16_t x, y, item_y, sum_y;
    uint32_t y_sum;

    wr32(m, sp - 4u, r->a[0]);                       /* 0x0EC830 move.l a0,-(a7) */
    origin = rd32(m, r->a[6] + 8u);                  /* 0x0EC832 */
    x = rd16(m, origin + 8u);                        /* 0x0EC836 */
    y = rd16(m, origin + 10u);                       /* 0x0EC83A */
    item = rd32(m, r->a[6] - 10u);                   /* 0x0EC83E */
    x = (uint16_t)(x + rd16(m, item + 8u));           /* 0x0EC842 */
    item_y = rd16(m, item + 10u);                    /* 0x0EC846 */
    y_sum = (uint32_t)y + item_y;
    sum_y = (uint16_t)y_sum;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | x;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | sum_y;
    r->sr = (uint16_t)((r->sr & ~0x1Fu) |
                      (y_sum > 0xFFFFu ? 0x11u : 0u) |
                      (sum_y & 0x8000u ? 0x08u : 0u) |
                      (sum_y == 0u ? 0x04u : 0u) |
                      ((~(y ^ item_y) & (y ^ sum_y) & 0x8000u) ? 0x02u : 0u));
    r->a[0] = rd32(m, sp - 4u);                      /* 0x0EC84A */
    r->a[7] = sp + 4u;                               /* 0x0EC84C rts */
    return 0;
}
