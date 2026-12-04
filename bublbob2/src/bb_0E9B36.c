/* ROM 0x0E9B36: advance the RNG seed and scale its low word by the bound at A6+0xC. */
#include "bb_auto.h"

int Bb_0E9B36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t seed_addr = r->a[5] - 0x7EE4u;
    uint32_t seed = rd32(m, seed_addr);             /* 0x0E9B36 */
    r->d[1] = seed;                                /* 0x0E9B3A */
    uint32_t fourfold = seed << 2;                 /* 0x0E9B3C, 0x0E9B3E */
    uint32_t next_seed = fourfold + seed;           /* 0x0E9B40 */
    wr32(m, seed_addr, next_seed);                  /* 0x0E9B42 */

    uint32_t product = (uint32_t)(uint16_t)next_seed *
                       rd16(m, r->a[6] + 0xCu);    /* 0x0E9B46 */
    uint32_t result = (uint32_t)(int32_t)(int16_t)(product >> 16); /* 0x0E9B4A, 0x0E9B4C */
    wr32(m, r->a[6] - 8u, result);                 /* 0x0E9B4E */
    r->d[0] = result;                              /* 0x0E9B52 */
    r->sr = (uint16_t)((r->sr & ~0x1Fu) |
                       (next_seed < fourfold ? 0x10u : 0u) |
                       (result & 0x80000000u ? 8u : 0u) |
                       (result == 0u ? 4u : 0u));  /* 0x0E9B40 ADD sets X, 0x0E9B52 EXT sets NZVC */
    r->a[7] += 4u;                                 /* 0x0E9B54 */
    return 0;
}
