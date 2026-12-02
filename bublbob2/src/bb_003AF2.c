/* ROM 0x003AF2: rotate 3D vector (words at +0, +4, +8 of struct ptr SP+10)
 * by Euler angle byte offsets (SP+4, SP+6, SP+8) using sin/cos tables at
 * 0x005D16 / 0x005B16, storing 32-bit results at +0x0C, +0x10, +0x14.
 * All saved registers d0-d7/a0-a1/a6 are restored. */
#include "bb_auto.h"

static uint32_t mswap(int16_t f, uint32_t d)
{
    uint32_t p = (uint32_t)((int32_t)f * (int32_t)(int16_t)(uint16_t)d);
    return (p << 16) | (p >> 16);
}

static int16_t rd_tbl(const f3mem_t *m, uint32_t base, uint16_t off)
{
    return (int16_t)rd16(m, base + (uint32_t)(int32_t)(int16_t)off);
}

int Bb_003AF2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv[11];
    uint32_t a6, d0, d1;
    int16_t d2, d3, d4, d5, d6, d7;
    uint16_t vx, vy, vz;
    int i;

    for (i = 0; i < 8; i++)                    /* 0x003AF2 movem.l d0-d7/a0-a1/a6,-(a7) */
        sv[i] = r->d[i];
    sv[8] = r->a[0]; sv[9] = r->a[1]; sv[10] = r->a[6];
    for (i = 0; i < 11; i++)
        wr32(m, sp - 44u + 4u * (uint32_t)i, sv[i]);
    r->a[7] = sp - 44u;

    a6 = rd32(m, sp + 10u);                    /* 0x003AF6 movea.l $36(a7),a6 */
    d2 = rd_tbl(m, 0x00005D16u, rd16(m, sp + 8u)); /* 0x003B02-0x003B06 */
    d3 = rd_tbl(m, 0x00005B16u, rd16(m, sp + 8u)); /* 0x003B0A */
    d4 = rd_tbl(m, 0x00005D16u, rd16(m, sp + 6u)); /* 0x003B0E-0x003B12 */
    d5 = rd_tbl(m, 0x00005B16u, rd16(m, sp + 6u)); /* 0x003B16 */
    d6 = rd_tbl(m, 0x00005D16u, rd16(m, sp + 4u)); /* 0x003B1A-0x003B1E */
    d7 = rd_tbl(m, 0x00005B16u, rd16(m, sp + 4u)); /* 0x003B22 */

    vx = rd16(m, a6 + 0x00u);
    vy = rd16(m, a6 + 0x04u);
    vz = rd16(m, a6 + 0x08u);

    d0 = mswap(d7, mswap(d5, vx));             /* 0x003B26-0x003B30 */
    d1 = d0;                                   /* 0x003B32 */
    d0 = mswap(d6, mswap(d4, mswap(d2, vx)));  /* 0x003B34-0x003B42 */
    d1 += d0;                                  /* 0x003B44 */
    d0 = mswap(d6, mswap(d3, vy));             /* 0x003B46-0x003B50 */
    d1 += d0;                                  /* 0x003B52 */
    d0 = mswap(d7, mswap(d4, vz));             /* 0x003B54-0x003B5E */
    d1 -= d0;                                  /* 0x003B60 */
    d0 = mswap(d6, mswap(d5, mswap(d2, vz)));  /* 0x003B62-0x003B70 */
    d1 += d0;                                  /* 0x003B72 */
    wr32(m, a6 + 0x0Cu, d1);                   /* 0x003B74 move.l d1,$c(a6) */

    d0 = mswap(d6, mswap(d4, mswap(d2, vx)));  /* 0x003B78-0x003B86 */
    d1 = d0;                                   /* 0x003B88 */
    d0 = mswap(d6, mswap(d5, vx));             /* 0x003B8A-0x003B94 */
    d1 -= d0;                                  /* 0x003B96 */
    d0 = mswap(d7, mswap(d3, vy));             /* 0x003B98-0x003BA2 */
    d1 += d0;                                  /* 0x003BA4 */
    d0 = mswap(d6, mswap(d4, vz));             /* 0x003BA6-0x003BB0 */
    d1 += d0;                                  /* 0x003BB2 */
    d0 = mswap(d7, mswap(d5, mswap(d2, vz)));  /* 0x003BB4-0x003BC2 */
    d1 += d0;                                  /* 0x003BC4 */
    wr32(m, a6 + 0x10u, d1);                   /* 0x003BC6 move.l d1,$10(a6) */

    d0 = mswap(d4, mswap(d3, vx));             /* 0x003BCA-0x003BD4 */
    d1 = d0;                                   /* 0x003BD6 */
    d0 = mswap(d2, vy);                        /* 0x003BD8-0x003BDE */
    d1 -= d0;                                  /* 0x003BE0 */
    d0 = mswap(d5, mswap(d3, vz));             /* 0x003BE2-0x003BEE */
    d1 += d0;                                  /* 0x003BF0 */
    wr32(m, a6 + 0x14u, d1);                   /* 0x003BF0 move.l d1,$14(a6) */

    for (i = 0; i < 8; i++)                    /* 0x003BF4 movem.l (a7)+ */
        r->d[i] = sv[i];
    r->a[0] = sv[8]; r->a[1] = sv[9]; r->a[6] = sv[10];
    r->a[7] = sp + 4u;                         /* 0x003BF8 rts */
    return 0;
}
