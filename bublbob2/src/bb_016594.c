/* ROM 0x016594: classify a horizontal run of map tiles in the caller's count word.
 * Fixed (Codewhale, stack check): added the missing movem.l prologue save below SP (and the matching rts/stack accounting).
 */

#include "bb_auto.h"

static int s_016594(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] + 0x20u; /* 0x016594 movem */
    uint32_t first = rd32(m, sp + 6u), tile = first; /* 0x01659A-0x01659E */
    uint16_t count = rd16(m, sp + 4u); /* 0x0165A0-0x0165A4 */
    uint16_t width = (uint16_t)(count + 1u); /* 0x0165A6 */
    uint32_t solid = 0, after_solid = 0; /* 0x016598 */
    do {
        if (rd8(m, tile++) == 0) { /* 0x0165A8-0x0165AA */
            ++solid; /* 0x0165AC */
            after_solid = tile; /* 0x0165AE */
        }
    } while (count-- != 0); /* 0x0165B0 */

    uint16_t result;
    if ((uint16_t)solid == width) { /* 0x0165B4-0x0165B6 */
        result = 4u; /* 0x0165F8 */
    } else if (!((uint16_t)(solid - 2u) & 0x8000u)) { /* 0x0165B8-0x0165BC */
        result = 3u; /* 0x016600 */
    } else if ((uint16_t)solid == 1u) { /* 0x0165BE-0x0165C2 */
        int adjacent;
        if (after_solid == first) { /* 0x0165C4-0x0165C6 */
            tile = first - 1u; /* 0x0165C8 */
            adjacent = !((tile - 0x407528u) & 0x80000000u) && rd8(m, tile) == 0; /* 0x0165CC-0x0165D8 */
        } else {
            adjacent = ((tile - 0x4078D0u) & 0x80000000u) && rd8(m, tile) == 0; /* 0x0165DA-0x0165E6 */
        }
        result = adjacent ? 2u : 1u; /* 0x0165E8-0x0165F6 */
    } else {
        result = 0u; /* 0x016608 */
    }

    wr16(m, sp + 4u, result); /* 0x0165E8/0x0165F0/0x0165F8/0x016600/0x016608 */
    r->a[7] = sp + 4u; /* 0x01660E-0x016612 */
    return 0;
}

/* prologue/epilogue restore: the ROM saves d0/d5-d7/a0-a3 at entry (movem.l d0/d5-d7/a0-a3,-(a7))
 * and pops it before the rts; the body is s_016594 (unchanged translation). */
int Bb_016594(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    int rc;

    r->a[7] = sp0 - 0x20u;                    /* movem.l d0/d5-d7/a0-a3,-(a7) */
    wr32(m, r->a[7] + 0x00u, r->d[0]);
    wr32(m, r->a[7] + 0x04u, r->d[5]);
    wr32(m, r->a[7] + 0x08u, r->d[6]);
    wr32(m, r->a[7] + 0x0Cu, r->d[7]);
    wr32(m, r->a[7] + 0x10u, r->a[0]);
    wr32(m, r->a[7] + 0x14u, r->a[1]);
    wr32(m, r->a[7] + 0x18u, r->a[2]);
    wr32(m, r->a[7] + 0x1Cu, r->a[3]);
    rc = s_016594(m, r);
    r->a[7] = sp0 + 4u;                     /* movem.l (a7)+ ; rts */
    return rc;
}
