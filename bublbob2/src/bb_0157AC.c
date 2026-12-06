/* ROM 0x0157AC: resolve the left edge against the solid area of the block map.
 * Fixed (Codewhale, stack check): added the missing movem.l prologue save below SP (and the matching rts/stack accounting).
 */

#include "bb_auto.h"

static int s_0157AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6], box = r->a[4]; /* 0x0157AC saves the scratch registers */
    uint16_t left = rd16(m, box);
    uint16_t column = (uint16_t)(rd16(m, object + 6u) - 1u + left); /* 0x0157B0-0x0157B6 */

    if ((uint16_t)(column - 16u) & 0x8000u) { /* 0x0157B8-0x0157BC */
        column = 2u; /* 0x0157BE-0x0157C2 */
    } else {
        column >>= 3; /* 0x0157C4 */
        uint16_t y = rd16(m, object + 0xAu);
        int first = (int16_t)(rd16(m, box + 4u) + y) >> 3; /* 0x0157C6-0x0157CE */
        int last = (int16_t)(rd16(m, box + 6u) + y) >> 3; /* 0x0157E6-0x0157EE */
        first = first >= 27 ? 27 : first < 2 ? 2 : first; /* 0x0157D0-0x0157E2 */
        last = last >= 27 ? 27 : last < 2 ? 2 : last; /* 0x0157F0-0x015802 */
        uint16_t count = (uint16_t)(last - first); /* 0x015806 */
        uint32_t tile = r->a[5] - 0xB22u + (int16_t)(first * 36 + column); /* 0x015808-0x01580E */
        uint8_t solid = 0; /* 0x015814 */
        do {
            solid -= rd8(m, tile) == 0; /* 0x015816-0x01581A */
            tile += 36u; /* 0x01581C */
        } while (count-- != 0); /* 0x015820 */
        if (solid == 0 || rd8(m, tile - 36u) != 0) /* 0x015824-0x01582C */
            goto done;
        ++column; /* 0x01582E */
    }
    wr16(m, object + 6u, (uint16_t)((column << 3) - left)); /* 0x015830-0x015834 */
    wr16(m, object + 8u, 0xFFFFu); /* 0x015838 */
    wr8(m, object + 1u, rd8(m, object + 1u) | 0x08u); /* 0x01583E */
    wr8(m, object + 1u, rd8(m, object + 1u) | 0x02u); /* 0x015844 */

done:
    r->a[7] += 4u; /* 0x01584A-0x01584E */
    return 0;
}

/* prologue/epilogue restore: the ROM saves d3-d7/a0-a1/a6 at entry (movem.l d3-d7/a0-a1/a6,-(a7))
 * and pops it before the rts; the body is s_0157AC (unchanged translation). */
int Bb_0157AC(const f3mem_t *m, f3regs_t *r)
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
    rc = s_0157AC(m, r);
    r->a[7] = sp0 + 4u;                     /* movem.l (a7)+ ; rts */
    return rc;
}
