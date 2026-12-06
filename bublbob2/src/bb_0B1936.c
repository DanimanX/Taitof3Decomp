/* ROM 0x0B1936: Move the effect horizontally, checking the adjacent tile and support.
 * Fix: the in-file helper 0x002160 now writes its own movem.l d0/a0 frame
 * (lowering SP) and rewrites the argument reads from the changed SP. */
#include "bb_auto.h"

/* ROM 0x002160: read a tile from the supplied 36-column map. */
static int read_tile(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t map = rd32(m, sp + 4u);              /* 0x002160-0x002164 */
    uint16_t row = rd16(m, sp + 0xAu);            /* 0x002168 */
    uint16_t col = rd16(m, sp + 0xCu);            /* 0x00216C-0x002170 */
    int16_t index = (int16_t)(row * 0x24u + col);

    r->a[7] = sp - 8u;                            /* 0x002160 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    map = rd32(m, sp + 4u);                       /* 0x002164 movea.l $c(a7),a0 */
    row = rd16(m, sp + 0xAu);                     /* 0x002168 */
    col = rd16(m, sp + 0xCu);                     /* 0x00216C-0x002170 */
    index = (int16_t)(row * 0x24u + col);
    wr16(m, sp + 8u, rd8(m, map + index));        /* 0x002174-0x00217C */
    r->d[0] = rd32(m, r->a[7] + 0u);              /* 0x002180 movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                           /* 0x002184 rts */
    return 0;
}

/* Each coordinate load replaces only the low word before ASR.L. */
static uint16_t tile_coord(f3regs_t *r, uint16_t pixel, uint16_t offset)
{
    uint32_t d2 = (r->d[2] & 0xFFFF0000u) | pixel;
    d2 = (uint32_t)((int32_t)d2 >> 3);
    uint16_t tile = (uint16_t)(d2 - offset);
    r->d[2] = (d2 & 0xFFFF0000u) | tile;
    return tile;
}

static uint16_t probe(const f3mem_t *m, f3regs_t *r,
                      uint16_t col, uint16_t row, uint32_t ret)
{
    r->a[7] -= 6u;
    wr16(m, r->a[7], 0u);
    wr16(m, r->a[7] + 2u, row);
    wr16(m, r->a[7] + 4u, col);
    push_long(m, r, r->a[5] - 0xAD8u);
    push_long(m, r, ret);
    read_tile(m, r);
    uint16_t result = rd16(m, r->a[7] + 4u);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | result;
    r->a[7] += 10u;
    return result;
}

int Bb_0B1936(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6];
    uint8_t reversals;
    uint16_t x = rd16(m, effect + 6u), y = rd16(m, effect + 0xAu);
    uint16_t col = tile_coord(r, x, 2u);         /* 0x0B1936-0x0B193E */
    uint16_t row = tile_coord(r, y, 2u);         /* 0x0B1940-0x0B1948 */
    if (probe(m, r, col, row, 0x0B1958u)) {      /* 0x0B194A-0x0B1962 */
        uint16_t step = rd8(m, effect + 0x2Au) ? 0xFFFFu : 1u;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | step; /* 0x0B1964-0x0B196E */
        col = tile_coord(r, x, 2u) + step;       /* 0x0B1972-0x0B197C */
        row = tile_coord(r, y, 2u);              /* 0x0B197E-0x0B1986 */
        if (!probe(m, r, col, row, 0x0B1996u))  /* 0x0B1988-0x0B19A0 */
            goto reverse;
    }

    if (!rd8(m, effect + 0x2Au)) {              /* 0x0B19A2-0x0B19A6 */
        if ((int16_t)x >= 0x128)                 /* 0x0B19A8-0x0B19AE */
            goto reverse;
        x += 8u;                                 /* 0x0B19B0 */
    } else {
        if ((int16_t)x <= 0x18)                  /* 0x0B19B6-0x0B19BC */
            goto reverse;
        x -= 8u;                                 /* 0x0B19BE */
    }
    wr16(m, effect + 6u, x);
    col = tile_coord(r, x, 2u);                 /* 0x0B19C2-0x0B19CA */
    row = tile_coord(r, y, 1u);                 /* 0x0B19CC-0x0B19D4 */
    if (probe(m, r, col, row, 0x0B19E4u))        /* 0x0B19D6-0x0B19EE */
        wr8(m, effect + 0x28u, 2u);              /* 0x0B19F0 */
    r->a[7] += 4u;                               /* 0x0B19F6 */
    return 0;

reverse:
    reversals = rd8(m, effect + 0x27u);
    wr8(m, effect + 0x27u, reversals == 0xFFu ? reversals : reversals + 1u); /* 0x0B19F8-0x0B19FE */
    wr8(m, effect + 0x2Au, rd8(m, effect + 0x2Au) ^ 1u); /* 0x0B1A02 */
    wr8(m, effect, rd8(m, effect) ^ 2u);          /* 0x0B1A08 */
    r->a[7] += 4u;                               /* 0x0B1A0C */
    return 0;
}
