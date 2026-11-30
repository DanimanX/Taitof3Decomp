#include "bb_auto.h"

/* ROM 0x016ADE: axis-aligned box overlap of the objects at SP+6 (A0) and
 * SP+0xA (A1): each object's box comes from the 16-byte entry
 * 0x016B72 + 16 * byte[+0x18], two variants per axis by the flip bits 1
 * (X: +0/+2 and +4/+6) and 0 (Y: +8/+0xA and +0xA/+8) of byte 0. Writes 1 over the
 * word at SP+4 when they overlap (it was cleared to 0 first).
 * d0-d3/a0-a3 are saved and restored. */
int Bb_016ADE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv[8] = { r->d[0], r->d[1], r->d[2], r->d[3], r->a[0], r->a[1], r->a[2], r->a[3] };
    uint32_t sp, a0, a1, a2, a3, f0, f1;
    int i;

    r->a[7] -= 32u;                             /* 0x016ADE movem.l d0-d3/a0-a3,-(a7) */
    sp = r->a[7];
    for (i = 0; i < 8; i++)
        wr32(m, sp + 4u * (uint32_t)i, sv[i]);
    wr16(m, sp + 0x24u, 0u);                    /* 0x016AE2 */
    a0 = rd32(m, sp + 0x26u);                   /* 0x016AE8 movem.l $26(a7),a0-a1 */
    a1 = rd32(m, sp + 0x2Au);
    a2 = 0x00016B72u + ((uint32_t)rd8(m, a0 + 0x18u) << 4); /* 0x016AEE-0x016AF6 */
    a3 = 0x00016B72u + ((uint32_t)rd8(m, a1 + 0x18u) << 4); /* 0x016AFA-0x016B02 */
    f0 = ((uint32_t)rd8(m, a0) >> 1) & 1u;      /* 0x016B06 bfextu (a0){6:1} */
    f1 = ((uint32_t)rd8(m, a1) >> 1) & 1u;      /* 0x016B0A */
#define W(a) rd16(m, (a))
#define LT(x, y) (((uint16_t)((uint16_t)(x) - (uint16_t)(y)) & 0x8000u) != 0) /* cmp ; bmi */
    if (LT(W(a1 + 6u) + W(a3 + 2u + f1 * 4u), W(a0 + 6u) + W(a2 + f0 * 4u))) /* 0x016B0E-0x016B20 */
        goto out;
    if (LT(W(a0 + 6u) + W(a2 + 2u + f0 * 4u), W(a1 + 6u) + W(a3 + f1 * 4u))) /* 0x016B22-0x016B34 */
        goto out;
    f0 = rd8(m, a0) & 1u;                       /* 0x016B36 bfextu (a0){7:1} */
    f1 = rd8(m, a1) & 1u;
    if (LT(W(a1 + 0x0Au) + W(a3 + 0x0Au + f1 * 4u), W(a0 + 0x0Au) + W(a2 + 8u + f0 * 4u))) /* 0x016B3E-0x016B50 */
        goto out;
    if (LT(W(a0 + 0x0Au) + W(a2 + 0x0Au + f0 * 4u), W(a1 + 0x0Au) + W(a3 + 8u + f1 * 4u))) /* 0x016B52-0x016B64 */
        goto out;
#undef W
#undef LT
    wr16(m, sp + 0x24u, 1u);                    /* 0x016B66 */
out:
    r->a[7] += 32u;                             /* 0x016B6C movem.l (a7)+ restores */
    r->a[7] += 4u;                              /* 0x016B70 rts */
    return 0;
}

