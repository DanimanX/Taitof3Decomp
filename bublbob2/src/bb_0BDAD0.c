/* ROM 0x0BDAD0: return a distance and angle between two object positions. */
/* Fixed: the 0x0BDAD0 movem.l d0-d3/a0-a2,-(a7) save frame is now written
 * (arguments/results stay relative to the old sp) and popped at its rts. */
#include "bb_auto.h"

int Bb_0BDAD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 28u;                                      /* 0x0BDAD0 movem.l d0-d3/a0-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->a[0]);
    wr32(m, r->a[7] + 20u, r->a[1]);
    wr32(m, r->a[7] + 24u, r->a[2]);
    uint32_t from = rd32(m, sp + 10u), to = rd32(m, sp + 14u); /* 0x0BDAD0–0x0BDADA */
    uint32_t y = rd32(m, to + 0xAu) - rd32(m, from + 0xAu);   /* 0x0BDAE2–0x0BDAE6 */
    uint32_t x = rd32(m, to + 6u) - rd32(m, from + 6u);       /* 0x0BDADE, 0x0BDAF0 */
    unsigned octant = 0u;                                    /* 0x0BDAD4 */
    if (y & 0x80000000u) {                                   /* 0x0BDAEA–0x0BDAEE */
        octant = 1u;
        y = 0u - y;
    }
    if (x & 0x80000000u) {                                   /* 0x0BDAF4–0x0BDAF8 */
        octant += 2u;
        x = 0u - x;
    }
    if ((int32_t)y >= (int32_t)x) {                          /* 0x0BDAFA–0x0BDB00 */
        uint32_t tmp = x;
        x = y;
        y = tmp;
        octant += 4u;
    }
    if (x == 0u) x = 1u;                                    /* 0x0BDB04–0x0BDB08 */
    int16_t ratio = (int16_t)((y << 8) / x);                 /* 0x0BDB02, 0x0BDB0A */
    uint32_t entry = 0x0BDB94u;                             /* 0x0BDB0E–0x0BDB18 */
    uint16_t step = 0x20u, index = 0x20u;
    while ((step >>= 1) != 0u) {                            /* 0x0BDB1A–0x0BDB1C */
        int16_t previous = (int16_t)rd16(m, entry - 2u);     /* 0x0BDB1E */
        if (ratio < previous) {                             /* 0x0BDB24, 0x0BDB34–0x0BDB38 */
            entry -= step;
            index = (uint16_t)(index - step);
        } else if (ratio > previous && ratio > (int16_t)rd16(m, entry)) {
            entry += step;                                  /* 0x0BDB22, 0x0BDB28–0x0BDB32 */
            index = (uint16_t)(index + step);
        } else {
            break;                                          /* 0x0BDB26, 0x0BDB2C */
        }
    }
    r->d[4] = set_word(r->d[4], index);                     /* 0x0BDB16, 0x0BDB30, 0x0BDB36 */
    uint16_t angle = step;                                   /* 0x0BDB3A–0x0BDB3C */
    if (rd16(m, 0x0BDBB6u + 4u * octant) != 0u)             /* 0x0BDB3E–0x0BDB48 */
        angle = (uint16_t)(0u - angle);
    angle = (uint16_t)(angle + rd16(m, 0x0BDBB4u + 4u * octant)); /* 0x0BDB4A */
    uint32_t factor = rd16(m, 0x0BDBD4u + 2u * step);        /* 0x0BDB52 */
    wr32(m, sp + 4u, (factor * (x >> 16)) << 4);             /* 0x0BDB5A–0x0BDB62, 0x0BDB66 */
    wr16(m, sp + 8u, (uint16_t)(angle << 8));                /* 0x0BDB64, 0x0BDB6A */
    r->a[7] = sp + 4u;                                      /* 0x0BDB6E–0x0BDB72 movem/rts */
    return 0;
}
