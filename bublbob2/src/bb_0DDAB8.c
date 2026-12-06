/* ROM 0x0DDAB8: aim the boss toward (0xA0, 0x70), prepare its movement and restore scroll. 
 * Fixed: inlined 0x0BDC16 with its movem.l d0-d4/a0-a2,-(a7) save.
 */
#include "bb_auto.h"

/* ROM 0x0BDC16: measure angle and distance between two 16.16 positions.
 * Same logic as Bb_0BDC16, plus its movem.l d0-d4/a0-a2,-(a7) save. */
static void h_0BDC16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t y, x, factor;
    unsigned octant = 0u, index = 32u;
    int16_t ratio;
    uint16_t angle;

    wr32(m, sp - 32u, r->d[0]);                    /* 0x0BDC16 movem.l d0-d4/a0-a2,-(a7) */
    wr32(m, sp - 28u, r->d[1]);
    wr32(m, sp - 24u, r->d[2]);
    wr32(m, sp - 20u, r->d[3]);
    wr32(m, sp - 16u, r->d[4]);
    wr32(m, sp - 12u, r->a[0]);
    wr32(m, sp - 8u, r->a[1]);
    wr32(m, sp - 4u, r->a[2]);
    y = rd32(m, sp + 18u) - rd32(m, sp + 10u);     /* 0x0BDC1A-0x0BDC2C */
    x = rd32(m, sp + 22u) - rd32(m, sp + 14u);     /* 0x0BDC1E-0x0BDC3A */
    if (y & 0x80000000u) {                         /* 0x0BDC2E-0x0BDC36 */
        octant = 1u;
        y = 0u - y;
    } else if (y == 0u) {
        y = 1u;
    }
    if (x & 0x80000000u) {                         /* 0x0BDC3C-0x0BDC44 */
        octant += 2u;
        x = 0u - x;
    } else if (x == 0u) {
        x = 1u;
    }
    if ((int32_t)y >= (int32_t)x) {                /* 0x0BDC48-0x0BDC4E */
        uint32_t tmp = x;
        x = y;
        y = tmp;
        octant += 4u;
    }
    ratio = (int16_t)((y << 8) / x);               /* 0x0BDC50-0x0BDC52 */
    while (ratio <= (int16_t)rd16(m, 0x0BDC9Cu + 2u * (index - 1u))) {
        if (--index == 0u)
            break;
    }
    angle = (uint16_t)index;                       /* 0x0BDC62-0x0BDC66 */
    if (rd16(m, 0x0BDCDEu + 4u * octant) != 0u)
        angle = (uint16_t)(0u - angle);
    angle = (uint16_t)(angle + rd16(m, 0x0BDCDCu + 4u * octant));
    factor = rd16(m, 0x0BDCFCu + 2u * index);      /* 0x0BDC7C */
    wr32(m, sp + 4u, (factor * (x >> 16)) << 4);   /* 0x0BDC84-0x0BDC8E */
    wr8(m, sp + 8u, (uint8_t)angle);               /* 0x0BDC92 */
    r->a[7] += 4u;                                 /* 0x0BDC96-0x0BDC9A */
}

int Bb_0DDAB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t boss = r->a[6], globals = r->a[5];
    wr8(m, boss, rd8(m, boss) | 4u); /* 0x0DDAB8 */
    r->d[0] = 0u; /* 0x0DDABC */
    push_long(m, r, 0xA00000u); /* 0x0DDABE */
    push_long(m, r, 0x700000u); /* 0x0DDAC4 */
    push_long(m, r, rd32(m, boss + 6u)); /* 0x0DDACA */
    push_long(m, r, rd32(m, boss + 0xAu)); /* 0x0DDACE */
    push_word(m, r, 0u); /* 0x0DDAD2 */
    push_long(m, r, 0u); /* 0x0DDAD6 */
    push_long(m, r, 0x0DDAE2u); /* 0x0DDADC */
    h_0BDC16(m, r);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 4u)); /* 0x0DDAE2 */
    r->a[7] += 0x16u; /* 0x0DDAE6 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] >> 8); /* 0x0DDAEA–0x0DDAEC */
    push_word(m, r, (uint16_t)r->d[0]); /* 0x0DDAF0 */
    push_word(m, r, 0x20u); /* 0x0DDAF2 */
    push_long(m, r, 0u); /* 0x0DDAF6 */
    push_long(m, r, 0u); /* 0x0DDAFC */
    push_long(m, r, 0x0DDB08u); /* 0x0DDB02 */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    wr32(m, boss + 0x68u, rd32(m, r->a[7] + 4u)); /* 0x0DDB08 */
    wr32(m, boss + 0x6Cu, rd32(m, r->a[7])); /* 0x0DDB0E */
    r->a[7] += 0xCu; /* 0x0DDB12 */
    wr8(m, boss + 0x70u, rd8(m, boss + 0x70u) + 1u); /* 0x0DDB16 */
    wr32(m, boss + 0x26u, 0x0DC668u); /* 0x0DDB1A */
    wr32(m, boss + 0x2Au, 0x0DC668u); /* 0x0DDB22 */
    wr16(m, boss + 0x2Eu, 0u); /* 0x0DDB2A */
    wr16(m, globals - 0x7D60u, rd16(m, globals + 0x6F40u)); /* 0x0DDB2E */
    r->a[7] += 4u; /* 0x0DDB34 */
    return 0;
}
