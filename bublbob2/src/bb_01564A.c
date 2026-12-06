/* ROM 0x01564A: right-wall collision check (type 5, direction D5 = -2) for object A6
 * with hitbox A4 against map A5-0xB22. If X + x1 >= 0x130, restores previous X (+0x1A);
 * else requires both top and bottom rows in [3, 0x1A] and restores previous X if any
 * tile in column (X + x1) >> 3 over those rows is solid (0). Sets bits 1..2 of +1.
 * Fixed (Codewhale, stack check): added the missing movem.l prologue save below SP (and the matching rts/stack accounting).
 */

#include "bb_auto.h"

#define MI(a, b) (((uint16_t)((uint16_t)(a) - (uint16_t)(b))) & 0x8000u)
#define ASR3(x) ((uint16_t)((int16_t)(uint16_t)(x) >> 3))
#define SX(x) ((uint32_t)(int32_t)(int16_t)(uint16_t)(x))

static int s_01564A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a6 = r->a[6];
    uint16_t d7 = (uint16_t)(rd16(m, a6 + 6u) + rd16(m, a4 + 2u)); /* 0x01564E-0x015652 */
    uint16_t y = rd16(m, a6 + 0x0Au);
    uint16_t d4, d5;
    uint32_t a0;

    if (!MI(d7, 0x0130u))                     /* 0x015656-0x01565A */
        goto hit;
    d7 >>= 3;                                   /* 0x015662 */
    d4 = ASR3((uint16_t)(rd16(m, a4 + 4u) + y)); /* 0x015664-0x01566C */
    if (!MI(d4, 0x1Bu) || MI(d4, 3u))           /* 0x01566E-0x01567A */
        goto out;
    d5 = ASR3((uint16_t)(rd16(m, a4 + 6u) + y)); /* 0x01567E-0x015686 */
    if (!MI(d5, 0x1Bu) || MI(d5, 3u))           /* 0x015688-0x015694 */
        goto out;
    d5 = (uint16_t)(d5 - d4);                   /* 0x015698 */
    a0 = a5 - 0x0B22u + SX((uint16_t)((uint32_t)d4 * 0x24u + d7)); /* 0x01569A-0x0156A0 */
    for (;;) {
        if (rd8(m, a0) == 0u)                   /* 0x0156A6-0x0156A8 */
            goto hit;
        a0 += 0x24u;                            /* 0x0156AA */
        if (d5-- == 0u)                         /* 0x0156AE */
            goto out;
    }
hit:
    wr32(m, a6 + 6u, rd32(m, a6 + 0x1Au));      /* 0x0156B4 */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x06u)); /* 0x0156BA-0x0156C0 */
out:
    r->a[7] += 4u;                              /* 0x0156C6-0x0156CA */
    return 0;
}

/* prologue/epilogue restore: the ROM saves d3-d7/a0-a1/a6 at entry (movem.l d3-d7/a0-a1/a6,-(a7))
 * and pops it before the rts; the body is s_01564A (unchanged translation). */
int Bb_01564A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    int rc;

    r->a[7] = sp0 - 0x20u;                    /* movem.l d3-d7/a0-a1/a6,-(a7) */
    wr32(m, r->a[7] + 0x00u, r->d[3]);
    wr32(m, r->a[7] + 0x04u, r->d[4]);
    wr32(m, r->a[7] + 0x08u, r->d[5]);
    wr32(m, r->a[7] + 0x0Cu, r->d[6]);
    wr32(m, r->a[7] + 0x10u, r->d[7]);
    wr32(m, r->a[7] + 0x14u, r->a[0]);
    wr32(m, r->a[7] + 0x18u, r->a[1]);
    wr32(m, r->a[7] + 0x1Cu, r->a[6]);
    rc = s_01564A(m, r);
    r->a[7] = sp0 + 4u;                     /* movem.l (a7)+ ; rts */
    return rc;
}
