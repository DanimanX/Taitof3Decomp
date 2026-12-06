/* ROM 0x0BDC16: measure the angle and distance between two 16.16 positions. */
/* Fixed: the 0x0BDC16 movem.l d0-d4/a0-a2,-(a7) save frame is now written
 * (arguments/results stay relative to the old sp) and popped at its rts. */
#include "bb_auto.h"

int Bb_0BDC16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 32u;                                    /* 0x0BDC16 movem.l d0-d4/a0-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->a[0]);
    wr32(m, r->a[7] + 24u, r->a[1]);
    wr32(m, r->a[7] + 28u, r->a[2]);
    uint32_t y = rd32(m, sp + 18u) - rd32(m, sp + 10u);    /* 0x0BDC16–0x0BDC22, 0x0BDC2C */
    uint32_t x = rd32(m, sp + 22u) - rd32(m, sp + 14u);    /* 0x0BDC1E, 0x0BDC26, 0x0BDC3A */
    unsigned octant = 0u;                                 /* 0x0BDC2A */
    if (y & 0x80000000u) {                                /* 0x0BDC2E–0x0BDC36 */
        octant = 1u;
        y = 0u - y;
    } else if (y == 0u) {
        y = 1u;                                           /* 0x0BDC38 */
    }
    if (x & 0x80000000u) {                                /* 0x0BDC3C–0x0BDC44 */
        octant += 2u;
        x = 0u - x;
    } else if (x == 0u) {
        x = 1u;                                           /* 0x0BDC46 */
    }
    if ((int32_t)y >= (int32_t)x) {                       /* 0x0BDC48–0x0BDC4E */
        uint32_t tmp = x;
        x = y;
        y = tmp;
        octant += 4u;
    }
    int16_t ratio = (int16_t)((y << 8) / x);               /* 0x0BDC50–0x0BDC52 */
    unsigned index = 32u;                                 /* 0x0BDC56–0x0BDC5A, 0x0BDC62 */
    while (ratio <= (int16_t)rd16(m, 0x0BDC9Cu + 2u * (index - 1u))) { /* 0x0BDC5C–0x0BDC5E */
        if (--index == 0u)
            break;
    }
    uint16_t angle = (uint16_t)index;                      /* 0x0BDC62–0x0BDC66 */
    if (rd16(m, 0x0BDCDEu + 4u * octant) != 0u)           /* 0x0BDC68–0x0BDC72 */
        angle = (uint16_t)(0u - angle);
    angle = (uint16_t)(angle + rd16(m, 0x0BDCDCu + 4u * octant)); /* 0x0BDC74 */
    uint32_t factor = rd16(m, 0x0BDCFCu + 2u * index);     /* 0x0BDC7C */
    wr32(m, sp + 4u, (factor * (x >> 16)) << 4);           /* 0x0BDC84–0x0BDC8E */
    wr8(m, sp + 8u, (uint8_t)angle);                      /* 0x0BDC92 */
    r->a[7] = sp + 4u;                                    /* 0x0BDC96–0x0BDC9A movem/rts */
    return 0;
}
