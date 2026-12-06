/* ROM 0x0D3724: handle state 0 by checking the path and turning at walls.
 * Fix: check_clear_space writes its movem.l d0-d5/a0-a1 frame, restores it, and leaves D0 = row at each 0x2160 probe.
 * Fixed (stack compare): same check_clear_space bug: movem.l d0-d5/a0-a1 frame + epilogue restore, and D0 = row at each 0x2160 probe
 */
#include "bb_auto.h"

/* ROM 0x002160: read a tile from the supplied 36-column map. */
static void read_map_tile(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0101u);                           /* 0x002160 */
    uint32_t map = rd32(m, sp + 4u);                     /* 0x002164 */
    uint16_t row = rd16(m, sp + 10u);                    /* 0x002168 */
    int16_t index = (int16_t)(36u * row + rd16(m, sp + 12u)); /* 0x00216C-0x002170 */
    wr16(m, sp + 8u, rd8(m, map + index));               /* 0x002174-0x00217C */
    r->a[7] = sp + 4u;                                   /* 0x002180-0x002184 */
}

/* Build the frame for a tile probe at the specified call site. */
static uint16_t probe_tile(const f3mem_t *m, f3regs_t *r,
                           uint16_t row, uint16_t col, uint32_t ret)
{
    push_word(m, r, col);
    push_word(m, r, row);
    push_word(m, r, 0u);
    push_long(m, r, r->a[5] - 0xAD8u);
    push_long(m, r, ret);
    read_map_tile(m, r);
    uint16_t tile = rd16(m, r->a[7] + 4u);
    r->a[7] += 10u;
    return tile;
}

/* ROM 0x0D3B96: after a state reset, check how much clear space surrounds the enemy. */
static void check_clear_space(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    push_movem(m, r, 0x033Fu);                           /* 0x0D3B96 */
    uint8_t flags = rd8(m, a6 + 0x6Eu);                  /* 0x0D3B9A */
    if (flags & 8u) {
        wr8(m, a6 + 0x6Eu, flags & ~8u);                 /* 0x0D3BA4 */
        uint16_t clear = 0u;                             /* 0x0D3BAA */
        uint16_t col = (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u); /* 0x0D3BAC-0x0D3BB2 */
        uint16_t row = (uint16_t)((rd16(m, a6 + 0xAu) >> 3) - 1u); /* 0x0D3BB6-0x0D3BBC */
        r->d[0] = set_word(r->d[0], row);                /* 0x0D3BBE move.w d0,-(a7): the callee saves D0 */

        while (probe_tile(m, r, row, col, 0x0D3BCEu) == 0u) { /* 0x0D3BB4-0x0D3BD8 */
            ++clear;                                     /* 0x0D3BDC */
            if ((int16_t)++col > 0x24)                   /* 0x0D3BDA, 0x0D3BDE-0x0D3BE4 */
                break;
        }
        col = (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u);  /* 0x0D3BE6-0x0D3BEC */
        row = (uint16_t)((rd16(m, a6 + 0xAu) >> 3) - 1u); /* 0x0D3BF0-0x0D3BF6 */
        r->d[0] = set_word(r->d[0], row);                /* 0x0D3BF8 move.w d0,-(a7): the callee saves D0 */
        while (probe_tile(m, r, row, col, 0x0D3C08u) == 0u) { /* 0x0D3BEE-0x0D3C12 */
            ++clear;                                     /* 0x0D3C16 */
            if ((int16_t)--col < 0)                      /* 0x0D3C14, 0x0D3C18-0x0D3C1C */
                break;
        }
        if ((int16_t)clear < 5)                          /* 0x0D3C1E-0x0D3C22 */
            wr8(m, a6 + 0x63u, 2u);                     /* 0x0D3C24 */
    }
    /* 0x0D3C2A movem.l (a7)+,d0-d5/a0-a1: restore the saved registers. */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[1] = rd32(m, r->a[7] + 28u);
    r->a[7] += 36u;                                     /* 0x0D3C2A-0x0D3C2E */
}

static void turn_at_wall(const f3mem_t *m, f3regs_t *r,
                         uint32_t right_ret, uint32_t left_ret)
{
    uint32_t a6 = r->a[6];
    int left = rd8(m, a6 + 0x62u) != 0u;                /* 0x0D3734 */

    if (!(rd8(m, a6 + 1u) & (left ? 8u : 4u))) {        /* 0x0D373A / 0x0D3780 */
        uint16_t row = (uint16_t)((rd16(m, a6 + 0xAu) >> 3) - 1u);
        r->d[3] = set_word(r->d[3], row);               /* 0x0D3742-0x0D3748 / 0x0D3788-0x0D378E */
        r->d[2] = 1u;                                  /* 0x0D374A / 0x0D3790 */
        do {
            uint16_t col = (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u);
            if (left)
                col -= (uint16_t)r->d[2];
            else
                col += (uint16_t)r->d[2];               /* 0x0D374C-0x0D3754 / 0x0D3792-0x0D379A */
            uint16_t tile = probe_tile(m, r, row, col, left ? left_ret : right_ret);
            r->d[1] = set_word(r->d[1], tile);          /* 0x0D3756-0x0D3770 / 0x0D379C-0x0D37B6 */
            if (tile == 0u)                             /* 0x0D3772 / 0x0D37B8 */
                return;
            r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));
        } while ((uint16_t)r->d[2] != 0xFFFFu);          /* 0x0D3774 / 0x0D37BA */
    }
    wr8(m, a6 + 0x62u, (uint8_t)!left);                  /* 0x0D3778 / 0x0D37BE */
}

int Bb_0D3724(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    push_long(m, r, 0x0D3728u);                          /* 0x0D3724 */
    check_clear_space(m, r);
    wr8(m, a6 + 0x6Eu, (rd8(m, a6 + 0x6Eu) & ~1u) | 2u); /* 0x0D3728-0x0D372E */
    turn_at_wall(m, r, 0x0D3768u, 0x0D37AEu);            /* 0x0D3734-0x0D37BE */
    r->a[7] += 4u;                                      /* 0x0D37C2 */
    return 0;
}
