/* ROM 0x015EC2: check the block map after crossing a horizontal tile boundary.
 * Fixed (Codewhale, stack check): added the missing movem.l prologue save below SP (and the matching rts/stack accounting).
 */

#include "bb_auto.h"

static int s_015EC2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6], box = r->a[4], a5 = r->a[5]; /* 0x015EC2 movem */
    uint32_t x = rd32(m, object + 6u), previous = rd32(m, object + 0x1Au);
    if (x == previous) /* 0x015EC6-0x015ECE */
        goto done;
    unsigned leftward = (x - previous) >> 31;
    unsigned previous_left = (previous - x) >> 31;
    uint16_t left = rd16(m, box), right = rd16(m, box + 2u);
    int column = (int16_t)((x >> 16) + (leftward ? left : right)) >> 3; /* 0x015ED2-0x015EDC */
    int old_column = (int16_t)((previous >> 16) + (previous_left ? right : left)) >> 3; /* 0x015EDE-0x015EF0 */
    if (column == old_column) /* 0x015EF2-0x015EF4 */
        goto done;

    uint16_t boundary;
    if (column >= 38) { /* 0x015EF8-0x015EFC */
        boundary = 0x130u; /* 0x015F9A */
        goto right_wall;
    }
    if (column < 2) { /* 0x015F00-0x015F04 */
        boundary = 8u; /* 0x015FB6 */
        goto left_wall;
    }

    uint16_t y = rd16(m, object + 0xAu);
    int first = (int16_t)(rd16(m, box + 4u) + y) >> 3; /* 0x015F08-0x015F10 */
    first = first >= 28 ? 27 : first < 2 ? 2 : first; /* 0x015F12-0x015F24 */
    int last = (int16_t)(rd16(m, box + 6u) + y) >> 3; /* 0x015F28-0x015F30 */
    last = last < 2 ? 2 : last >= 28 ? 27 : last; /* 0x015F32-0x015F44 */
    uint16_t count = (uint16_t)(last - first); /* 0x015F48 */
    uint32_t first_tile = a5 - 0xB22u + (uint32_t)(first * 36 + column); /* 0x015F4A-0x015F50 */

    if (count == 0) { /* 0x015F56-0x015F5E */
        if (rd8(m, first_tile) != 0)
            goto done;
    } else {
        uint32_t tile = first_tile; /* 0x015F60 */
        uint32_t solid = 0; /* 0x015F62 */
        do {
            solid += rd8(m, tile) == 0; /* 0x015F64-0x015F68 */
            tile += 36u; /* 0x015F6A */
        } while (count-- != 0); /* 0x015F6E */
        uint8_t low_count = (uint8_t)solid;
        if (low_count == 0) /* 0x015F72-0x015F74 */
            goto done;
        if (((uint8_t)(low_count - 2u) & 0x80u) && rd8(m, first_tile) == 0) { /* 0x015F76-0x015F7E */
            wr8(m, a5 + 0x218u, 1u); /* 0x015F80 */
            wr16(m, a5 + 0x214u, (uint16_t)column); /* 0x015F86-0x015F8A */
            goto done;
        }
    }
    boundary = (uint16_t)(column * 8); /* 0x015F8C */
    if (leftward) /* 0x015F8E-0x015F98 */
        goto left_wall;

right_wall:
    wr16(m, a5 + 0x210u, (uint16_t)(boundary - 1u - right)); /* 0x015F9E-0x015FA4 */
    wr8(m, object + 1u, rd8(m, object + 1u) | 0x04u); /* 0x015FA8 */
    wr8(m, object + 1u, rd8(m, object + 1u) | 0x02u); /* 0x015FAE */
    goto done; /* 0x015FB4 */

left_wall:
    wr16(m, a5 + 0x210u, (uint16_t)(boundary + 8u - left)); /* 0x015FBA-0x015FBE */
    wr8(m, object + 1u, rd8(m, object + 1u) | 0x08u); /* 0x015FC2 */
    wr8(m, object + 1u, rd8(m, object + 1u) | 0x02u); /* 0x015FC8 */
done:
    r->a[7] += 4u; /* 0x015FCE-0x015FD2 */
    return 0;
}

/* prologue/epilogue restore: the ROM saves d4-d7/a0-a1 at entry (movem.l d4-d7/a0-a1,-(a7))
 * and pops it before the rts; the body is s_015EC2 (unchanged translation). */
int Bb_015EC2(const f3mem_t *m, f3regs_t *r)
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
    rc = s_015EC2(m, r);
    r->a[7] = sp0 + 4u;                     /* movem.l (a7)+ ; rts */
    return rc;
}
