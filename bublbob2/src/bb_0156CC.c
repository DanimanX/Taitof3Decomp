/* ROM 0x0156CC: right-wall collision check (type 5, direction D5 = -6) for object A6
 * with hitbox A4 against map A5-0xB22. If X + 1 + x1 >= 0x130, snaps to col 0x26;
 * else requires top/bottom rows in [3, 0x1A] and all tiles in column (X+1+x1)>>3
 * across those rows to be solid (0). Restores +0x1A if same column as old X, else
 * snaps +6 to (col<<3)-x1-1; writes +8 = 0xFFFF and sets bits 1..2 of +1.
 * Fixed (Codewhale, stack check): added the missing movem.l prologue save below SP (and the matching rts/stack accounting).
 */

#include "bb_auto.h"

#define MI(a, b) (((uint16_t)((uint16_t)(a) - (uint16_t)(b))) & 0x8000u)
#define ASR3(x) ((uint16_t)((int16_t)(uint16_t)(x) >> 3))
#define SX(x) ((uint32_t)(int32_t)(int16_t)(uint16_t)(x))

static int s_0156CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a6 = r->a[6];
    uint16_t x1 = rd16(m, a4 + 2u);
    uint16_t d7 = (uint16_t)(rd16(m, a6 + 6u) + 1u + x1); /* 0x0156D0-0x0156D6 */
    uint16_t y = rd16(m, a6 + 0x0Au);
    uint16_t d6, d4, d5;
    uint32_t a0;
    uint8_t d3;

    if (!MI(d7, 0x0130u)) {                    /* 0x0156DA-0x0156DE */
        d7 = 0x26u;                             /* 0x0156E0 */
        goto snap;                              /* 0x0156E4 */
    }
    d7 >>= 3;                                   /* 0x0156E8 */
    d6 = (uint16_t)((uint16_t)(rd16(m, a6 + 0x1Au) + x1) >> 3); /* 0x0156EA-0x0156F2 */
    d4 = ASR3((uint16_t)(rd16(m, a4 + 4u) + y)); /* 0x0156F4-0x0156FC */
    if (!MI(d4, 0x1Bu) || MI(d4, 3u))           /* 0x0156FE-0x01570A */
        goto out;
    d5 = ASR3((uint16_t)(rd16(m, a4 + 6u) + y)); /* 0x01570E-0x015716 */
    if (!MI(d5, 0x1Bu) || MI(d5, 3u))           /* 0x015718-0x015724 */
        goto out;
    d5 = (uint16_t)(d5 - d4);                   /* 0x015728 */
    a0 = a5 - 0x0B22u + SX((uint16_t)((uint32_t)d4 * 0x24u + d7)); /* 0x01572A-0x015730 */
    d3 = 0u;                                    /* 0x015736 */
    for (;;) {
        if (rd8(m, a0) != 0u)                   /* 0x015738-0x01573C */
            d3 = (uint8_t)(d3 - 1u);
        a0 += 0x24u;                            /* 0x01573E */
        if (d5-- == 0u)                         /* 0x015742 */
            break;
    }
    if (d3 != 0u)                               /* 0x015746-0x015748 */
        goto out;
    if (d6 == d7) {                             /* 0x01574A-0x01574C */
        wr32(m, a6 + 6u, rd32(m, a6 + 0x1Au));  /* 0x01574E */
        goto flags;                             /* 0x015754 */
    }
snap:
    d7 = (uint16_t)((uint16_t)(d7 << 3) - x1 - 1u); /* 0x015756-0x01575C */
    wr16(m, a6 + 6u, d7);                       /* 0x01575E */
flags:
    wr16(m, a6 + 8u, 0xFFFFu);                  /* 0x015762 */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x06u)); /* 0x015768-0x01576E */
out:
    r->a[7] += 4u;                              /* 0x015774-0x015778 */
    return 0;
}

/* prologue/epilogue restore: the ROM saves d3-d7/a0-a1/a6 at entry (movem.l d3-d7/a0-a1/a6,-(a7))
 * and pops it before the rts; the body is s_0156CC (unchanged translation). */
int Bb_0156CC(const f3mem_t *m, f3regs_t *r)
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
    rc = s_0156CC(m, r);
    r->a[7] = sp0 + 4u;                     /* movem.l (a7)+ ; rts */
    return rc;
}
