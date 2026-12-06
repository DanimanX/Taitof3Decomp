/* ROM 0x015964: resolve an entirely solid left-side column within the playable rows.
 * Fixed (Codewhale, stack check): added the missing movem.l prologue save below SP (and the matching rts/stack accounting).
 */

#include "bb_auto.h"

static int s_015964(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6], box = r->a[4]; /* 0x015964 movem */
    uint16_t left = rd16(m, box);
    uint16_t column = (uint16_t)(rd16(m, object + 6u) - 1u + left); /* 0x015968-0x01596E */

    if ((uint16_t)(column - 16u) & 0x8000u) { /* 0x015970-0x015974 */
        column = 2u; /* 0x015976-0x01597A */
    } else {
        column >>= 3; /* 0x01597C */
        uint32_t previous = rd32(m, object + 0x1Au);
        uint16_t old_column = (uint16_t)((previous >> 16) + left) >> 3; /* 0x01597E-0x015984 */
        uint16_t y = rd16(m, object + 0xAu);
        int first = (int16_t)(rd16(m, box + 4u) + y) >> 3; /* 0x015986-0x01598E */
        if (first < 3 || first >= 27) /* 0x015990-0x01599C */
            goto done;
        int last = (int16_t)(rd16(m, box + 6u) + y) >> 3; /* 0x0159A0-0x0159A8 */
        if (last < 3 || last >= 27) /* 0x0159AA-0x0159B6 */
            goto done;
        uint16_t count = (uint16_t)(last - first); /* 0x0159BA */
        uint32_t tile = r->a[5] - 0xB22u + (int16_t)(first * 36 + column); /* 0x0159BC-0x0159C2 */
        uint8_t open = 0; /* 0x0159C8 */
        do {
            open -= rd8(m, tile) != 0; /* 0x0159CA-0x0159CE */
            tile += 36u; /* 0x0159D0 */
        } while (count-- != 0); /* 0x0159D4 */
        if (open != 0) /* 0x0159D8-0x0159DA */
            goto done;
        if (column == old_column) { /* 0x0159DC-0x0159DE */
            wr32(m, object + 6u, previous); /* 0x0159E0-0x0159E6 */
            goto flags;
        }
        ++column; /* 0x0159E8 */
    }

    wr16(m, object + 6u, (uint16_t)((column << 3) - left)); /* 0x0159EA-0x0159EE */
    wr16(m, object + 8u, 0xFFFFu); /* 0x0159F2 */
flags:
    wr8(m, object + 1u, rd8(m, object + 1u) | 0x08u); /* 0x0159F8 */
    wr8(m, object + 1u, rd8(m, object + 1u) | 0x02u); /* 0x0159FE */
done:
    r->a[7] += 4u; /* 0x015A04-0x015A08 */
    return 0;
}

/* prologue/epilogue restore: the ROM saves d3-d7/a0-a1/a6 at entry (movem.l d3-d7/a0-a1/a6,-(a7))
 * and pops it before the rts; the body is s_015964 (unchanged translation). */
int Bb_015964(const f3mem_t *m, f3regs_t *r)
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
    rc = s_015964(m, r);
    r->a[7] = sp0 + 4u;                     /* movem.l (a7)+ ; rts */
    return rc;
}
