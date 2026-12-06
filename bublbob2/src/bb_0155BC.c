/* ROM 0x0155BC: right-wall collision check (type 5, direction D5 = -4) for object A6
 * with hitbox A4 against map A5-0xB22. If X + x1 >= 0x130 or any tile in column
 * (X + x1) >> 3 over clamped rows [2, 0x1B] is solid (0), restores previous X (+0x1A)
 * into +6 and sets bits 1..2 of +1.
 * Fixed (Codewhale, stack check): added the missing movem.l prologue save below SP (and the matching rts/stack accounting).
 */

#include "bb_auto.h"

#define MI(a, b) (((uint16_t)((uint16_t)(a) - (uint16_t)(b))) & 0x8000u)
#define ASR3(x) ((uint16_t)((int16_t)(uint16_t)(x) >> 3))
#define SX(x) ((uint32_t)(int32_t)(int16_t)(uint16_t)(x))

static uint16_t clamp_row(uint16_t v)
{
    if (!MI(v, 0x1Bu))
        return 0x1Bu;
    if (MI(v, 2u))
        return 2u;
    return v;
}

static int s_0155BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a6 = r->a[6];
    uint16_t d7 = (uint16_t)(rd16(m, a6 + 6u) + rd16(m, a4 + 2u)); /* 0x0155C0-0x0155C4 */
    uint16_t y = rd16(m, a6 + 0x0Au);
    uint16_t d4, d5;
    uint32_t a0;

    if (!MI(d7, 0x0130u))                     /* 0x0155C8-0x0155CC */
        goto hit;
    d7 >>= 3;                                   /* 0x0155D4 */
    d4 = clamp_row(ASR3((uint16_t)(rd16(m, a4 + 4u) + y))); /* 0x0155D6-0x0155F2 */
    d5 = clamp_row(ASR3((uint16_t)(rd16(m, a4 + 6u) + y))); /* 0x0155F6-0x015612 */
    d5 = (uint16_t)(d5 - d4);                   /* 0x015616 */
    a0 = a5 - 0x0B22u + SX((uint16_t)((uint32_t)d4 * 0x24u + d7)); /* 0x015618-0x01561E */
    for (;;) {
        if (rd8(m, a0) == 0u)                   /* 0x015624-0x015626 */
            goto hit;
        a0 += 0x24u;                            /* 0x015628 */
        if (d5-- == 0u)                         /* 0x01562C */
            goto out;
    }
hit:
    wr32(m, a6 + 6u, rd32(m, a6 + 0x1Au));      /* 0x015632 */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x06u)); /* 0x015638-0x01563E */
out:
    r->a[7] += 4u;                              /* 0x015644-0x015648 */
    return 0;
}

/* prologue/epilogue restore: the ROM saves d3-d7/a0-a1/a6 at entry (movem.l d3-d7/a0-a1/a6,-(a7))
 * and pops it before the rts; the body is s_0155BC (unchanged translation). */
int Bb_0155BC(const f3mem_t *m, f3regs_t *r)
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
    rc = s_0155BC(m, r);
    r->a[7] = sp0 + 4u;                     /* movem.l (a7)+ ; rts */
    return rc;
}
