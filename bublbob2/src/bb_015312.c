/* ROM 0x015312: bottom-floor vertical landing check (type 5, direction D5 = 6)
 * for object A6 with hitbox A4 against map A5-0xB22. Computes clamped old/new
 * bottom rows in [2, 0x1B]; only proceeds when they differ and new row >= 0x1B.
 * Scans row old_row across hitbox X columns [2..0x25]: counts tiles with
 * map[old_row+1][c] == 0, aborting if map[old_row][c] == 0 too. If at least one
 * landing tile was found, snaps A6+0xA to row d7 (preserving D7 entry high word
 * as fraction) and sets bit 1 of +2 and bit 0 of +1.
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

static int s_015312(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a6 = r->a[6];
    uint16_t y1 = rd16(m, a4 + 6u);
    uint16_t x = rd16(m, a6 + 6u);
    uint16_t y = rd16(m, a6 + 0x0Au);
    uint16_t d6 = rd16(m, a6 + 0x1Eu);
    uint16_t d7, d4, d5;
    uint32_t a0;

    if (d6 == y)                                /* 0x01531A-0x015320 */
        d6 = (uint16_t)(d6 - 1u);
    d6 = clamp_row(ASR3((uint16_t)(d6 + y1 + 3u))); /* 0x015322-0x01533C */
    d7 = clamp_row(ASR3((uint16_t)(y + y1 + 3u)));  /* 0x015340-0x01535E */
    if (d6 == d7 || MI(d7, 0x1Bu))              /* 0x015362-0x01536C */
        goto out;
    d4 = (uint16_t)((uint16_t)(rd16(m, a4) + x) >> 3); /* 0x015370-0x015376 */
    if (MI(d4, 2u))                             /* 0x015378-0x01537E */
        d4 = 2u;
    d5 = (uint16_t)((uint16_t)(rd16(m, a4 + 2u) + x) >> 3); /* 0x015382-0x01538A */
    if (!MI(d5, 0x26u))                         /* 0x01538C-0x015392 */
        d5 = 0x25u;
    d5 = (uint16_t)(d5 - d4);                   /* 0x015396 */
    d6 = (uint16_t)((uint32_t)d6 * 0x24u + d4); /* 0x015398-0x01539C */
    a0 = a5 - 0x0B22u + SX(d6);                 /* 0x01539E lea $f4de(a5,d6.w),a0 */
    d6 = 0u;                                    /* 0x0153A4 */
    for (;;) {
        if (rd8(m, a0 + 0x24u) == 0u) {         /* 0x0153A6-0x0153AA */
            d6 = (uint16_t)(d6 + 1u);           /* 0x0153AC */
            if (rd8(m, a0) == 0u)               /* 0x0153AE-0x0153B0 */
                goto out;
        }
        a0 += 1u;                               /* 0x0153B2 */
        if (d5-- == 0u)                         /* 0x0153B6 */
            break;
    }
    if ((uint8_t)d6 == 0u)                      /* 0x0153BA-0x0153BC */
        goto out;
    d7 = (uint16_t)((uint16_t)(d7 << 3) - 3u - y1); /* 0x0153BE-0x0153C2 */
    wr32(m, a6 + 0x0Au, ((uint32_t)d7 << 16) | (r->d[7] >> 16)); /* 0x0153C6-0x0153C8 */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x02u)); /* 0x0153CC */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x01u)); /* 0x0153D2 */
out:
    r->a[7] += 4u;                              /* 0x0153D8-0x0153DC */
    return 0;
}

/* prologue/epilogue restore: the ROM saves d4-d7/a0-a1 at entry (movem.l d4-d7/a0-a1,-(a7))
 * and pops it before the rts; the body is s_015312 (unchanged translation). */
int Bb_015312(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    int rc;

    r->a[7] = sp0 - 0x18u;                    /* movem.l d4-d7/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0x00u, r->d[4]);
    wr32(m, r->a[7] + 0x04u, r->d[5]);
    wr32(m, r->a[7] + 0x08u, r->d[6]);
    wr32(m, r->a[7] + 0x0Cu, r->d[7]);
    wr32(m, r->a[7] + 0x10u, r->a[0]);
    wr32(m, r->a[7] + 0x14u, r->a[1]);
    rc = s_015312(m, r);
    r->a[7] = sp0 + 4u;                     /* movem.l (a7)+ ; rts */
    return rc;
}
