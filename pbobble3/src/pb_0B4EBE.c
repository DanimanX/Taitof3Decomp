/* partial 0x0B4EBE: step object A0 position (+0x0C, +0x0E) by signed-magnitude 16.16 fixed-point velocity (+0x20, +0x24) with fractional accumulators (+0x28, +0x2C). */
#include "pb_auto.h"

int Pb_0B4EBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0, d1;

    if ((rd8(m, a0 + 0x20u) & 0x80u) == 0u) {       /* 0x0B4EBE */
        /* 0x0B4EC8 (no capture reaches it yet, not counted) */
        d0 = rd32(m, a0 + 0x20u) & 0x7FFFFFFFu;
        d1 = rd32(m, a0 + 0x28u) + d0;
        d0 = d1 & 0xFFFFu;
        wr32(m, a0 + 0x28u, d0);
        d1 = (d1 >> 16) | (d1 << 16);
        wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, a0 + 0x0Cu) + (uint16_t)d1));
    } else {
        d0 = rd32(m, a0 + 0x20u) & 0x7FFFFFFFu;     /* 0x0B4EEC */
        d1 = rd32(m, a0 + 0x28u);                   /* 0x0B4EF6 */
        d0 += d1;                                   /* 0x0B4EFA */
        d1 = d0;                                    /* 0x0B4EFC */
        d0 &= 0xFFFFu;                              /* 0x0B4EFE */
        wr32(m, a0 + 0x28u, d0);                    /* 0x0B4F04 */
        d1 = (d1 >> 16) | (d1 << 16);               /* 0x0B4F08 swap d1 */
        wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, a0 + 0x0Cu) - (uint16_t)d1)); /* 0x0B4F0A */
    }

    if ((rd8(m, a0 + 0x24u) & 0x80u) == 0u) {       /* 0x0B4F0E */
        /* 0x0B4F18 (no capture reaches it yet, not counted) */
        d0 = rd32(m, a0 + 0x24u) & 0x7FFFFFFFu;
        d1 = rd32(m, a0 + 0x2Cu) + d0;
        d0 = d1 & 0xFFFFu;
        wr32(m, a0 + 0x2Cu, d0);
        d1 = (d1 >> 16) | (d1 << 16);
        wr16(m, a0 + 0x0Eu, (uint16_t)(rd16(m, a0 + 0x0Eu) + (uint16_t)d1));
    } else {
        d0 = rd32(m, a0 + 0x24u) & 0x7FFFFFFFu;     /* 0x0B4F3C */
        d1 = rd32(m, a0 + 0x2Cu);                   /* 0x0B4F46 */
        d0 += d1;                                   /* 0x0B4F4A */
        d1 = d0;                                    /* 0x0B4F4C */
        d0 &= 0xFFFFu;                              /* 0x0B4F4E */
        wr32(m, a0 + 0x2Cu, d0);                    /* 0x0B4F54 */
        d1 = (d1 >> 16) | (d1 << 16);               /* 0x0B4F58 swap d1 */
        wr16(m, a0 + 0x0Eu, (uint16_t)(rd16(m, a0 + 0x0Eu) - (uint16_t)d1)); /* 0x0B4F5A */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                  /* 0x0B4F5E rts */
    return 0;
}
