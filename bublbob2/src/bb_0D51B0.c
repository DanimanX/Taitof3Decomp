/* ROM 0x0D51B0: turn at walls and scan the collision map above or below.
 * Fix: the 0x2160 probe frames (movem.l d0/a0, pushed map/row/column and return addresses) with D0 = row.
 * Fixed (stack compare): map probes missing the 0x2160 arg pushes + movem.l d0/a0 frame; D0 = row at the probe
 */
#include "bb_auto.h"

/* ROM 0x002160: read a cell from the 36-column collision map. The callee
 * saves D0/A0 and returns the byte in its stack arguments. */
static void read_map_tile(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    push_movem(m, r, 0x0101u);                            /* 0x002160 movem.l d0/a0,-(a7) */
    uint32_t map = rd32(m, sp + 4u);                      /* 0x002164 */
    uint16_t row = rd16(m, sp + 10u);                     /* 0x002168 */
    int16_t offset = (int16_t)(uint16_t)(row * 0x24u + rd16(m, sp + 12u)); /* 0x00216C-0x002170 */
    wr16(m, sp + 8u, rd8(m, map + (uint32_t)(int32_t)offset)); /* 0x002174-0x00217C */
    r->a[7] = sp + 4u;                                    /* 0x002180-0x002184 */
}

/* Push the 0x2160 arguments (column, row, 0, map, return) and return the tile. */
static uint8_t probe_cell(const f3mem_t *m, f3regs_t *r, uint16_t row, uint16_t column,
                          uint32_t ret)
{
    push_word(m, r, column);                              /* 0x0D51E4 / 0x0D524C / 0x0D52EE / 0x0D535A */
    push_word(m, r, row);                                 /* 0x0D51EE / 0x0D524E / 0x0D52FA / 0x0D5362 */
    push_word(m, r, 0u);                                  /* 0x0D51F0 / 0x0D5250 / 0x0D52FC / 0x0D5364 */
    push_long(m, r, r->a[5] - 0x0AD8u);                   /* pea -$ad8(a5) */
    push_long(m, r, ret);                                 /* jsr $2160.l */
    read_map_tile(m, r);
    uint8_t tile = (uint8_t)rd16(m, r->a[7] + 4u);
    r->a[7] += 10u;                                       /* lea $a(a7),a7 */
    return tile;
}

static void reverse_direction(const f3mem_t *m, uint32_t enemy)
{
    wr8(m, enemy + 0x66u, rd8(m, enemy + 0x66u) ^ 1u); /* 0x0D51C8 / 0x0D522A / 0x0D52C2 / 0x0D532A */
    wr8(m, enemy + 0x6Au, (uint8_t)(rd8(m, enemy + 0x6Au) + 1u)); /* 0x0D51CE / 0x0D5230 / 0x0D52C8 / 0x0D5330 */
}

static void follow_ledge(const f3mem_t *m, f3regs_t *r, uint32_t enemy)
{
    int left = rd8(m, enemy + 0x66u) != 0u;              /* 0x0D51B8–0x0D51BC */
    if (rd8(m, enemy + 1u) & (left ? 8u : 4u)) {         /* 0x0D51C0–0x0D51C6 / 0x0D5222–0x0D5228 */
        reverse_direction(m, enemy);                    /* 0x0D51C8–0x0D51D2 / 0x0D522A–0x0D5234 */
        return;
    }

    uint8_t cooldown = rd8(m, enemy + 0x6Bu);
    if (cooldown != 0u) {                                 /* 0x0D51D4–0x0D51D8 / 0x0D5236–0x0D523A */
        wr8(m, enemy + 0x6Bu, (uint8_t)(cooldown - 1u)); /* 0x0D5282–0x0D5286 */
        return;
    }

    uint16_t column = (uint16_t)((rd16(m, enemy + 6u) >> 3) - 2u); /* 0x0D51DC–0x0D51E4 / 0x0D523C–0x0D5244 */
    uint16_t row = (uint16_t)((rd16(m, enemy + 0x0Au) >> 3) - 1u); /* 0x0D51E6–0x0D51EE / 0x0D5246–0x0D524E */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | row;             /* move.w d0,-(a7): the callee saves D0 */
    uint8_t tile = probe_cell(m, r, row, column,
                              left ? 0x0D525Eu : 0x0D51FEu); /* 0x0D51F0–0x0D5202 / 0x0D5250–0x0D5262 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | tile;
    if (tile != 0u || !(rd8(m, enemy + 2u) & 2u)) {       /* 0x0D5206–0x0D5212 / 0x0D5266–0x0D5272 */
        wr8(m, enemy + 0x6Cu, 1u);                       /* 0x0D5214 / 0x0D5274 */
        wr8(m, enemy + 0x6Bu, 0x0Au);                    /* 0x0D521A / 0x0D527A */
    }                                                     /* 0x0D5220 / 0x0D5280 */
}

static void check_overhead(const f3mem_t *m, f3regs_t *r, uint32_t enemy)
{
    uint16_t y = rd16(m, enemy + 0x0Au);
    if (rd8(m, enemy + 0x64u) == 1u) {                   /* 0x0D5288–0x0D528E */
        uint16_t last_y = rd16(m, enemy + 0x62u);         /* 0x0D5290 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | last_y;
        if ((int16_t)last_y <= (int16_t)y) {              /* 0x0D5294–0x0D5298 */
            wr8(m, enemy + 0x64u, 2u);                   /* 0x0D529A */
            uint16_t timer = rd16(m, enemy + 0x7Au) >> 1; /* 0x0D52A0–0x0D52A4 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | timer;
            wr16(m, enemy + 0x72u, timer);               /* 0x0D52A6 */
            return;                                      /* 0x0D52AA */
        }
        wr8(m, enemy + 0x64u, 0u);                       /* 0x0D52AC */
    }

    int left = rd8(m, enemy + 0x66u) != 0u;              /* 0x0D52B0–0x0D52B4 */
    if (rd8(m, enemy + 1u) & (left ? 8u : 4u)) {         /* 0x0D52B6–0x0D52BC / 0x0D531E–0x0D5324 */
        uint32_t x = rd32(m, enemy + 6u);
        wr32(m, enemy + 6u, left ? x + r->d[5] : x - r->d[5]); /* 0x0D52BE / 0x0D5326 */
        reverse_direction(m, enemy);                    /* 0x0D52C2–0x0D52CC / 0x0D532A–0x0D5334 */
        return;
    }

    uint16_t timer = rd16(m, enemy + 0x72u);
    if (!(timer & 0x8000u)) {                             /* 0x0D52CE–0x0D52D2 / 0x0D5336–0x0D533A */
        wr16(m, enemy + 0x72u, (uint16_t)(timer - 1u));   /* 0x0D52D4–0x0D52D8 / 0x0D533C–0x0D5340 */
        return;
    }
    if ((int16_t)y <= 0x38)                              /* 0x0D52DA–0x0D52E0 / 0x0D5342–0x0D5348 */
        return;

    uint16_t column = (uint16_t)((rd16(m, enemy + 6u) >> 3) - 2u); /* 0x0D52E2–0x0D52E8 / 0x0D534A–0x0D5350 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | column;
    for (int row_offset = 4; row_offset >= 0; --row_offset) { /* 0x0D52EA / 0x0D5318 / 0x0D5352 / 0x0D537E */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)row_offset;
        uint16_t row = (uint16_t)((y >> 3) - row_offset - 2); /* 0x0D52EE–0x0D52FA / 0x0D5356–0x0D5362 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | row;         /* move.w d0,-(a7): the callee saves D0 */
        uint8_t tile = probe_cell(m, r, row, column,
                                  left ? 0x0D5372u : 0x0D530Au); /* 0x0D52FC–0x0D530E / 0x0D5364–0x0D5376 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | tile;
        if (tile == 0u) {                                /* 0x0D5312–0x0D5314 / 0x0D537A–0x0D537C */
            wr8(m, enemy + 0x64u, 1u);                   /* 0x0D5384–0x0D538A */
            return;
        }
    }
    r->d[2] |= 0xFFFFu;                                  /* 0x0D5318–0x0D531C / 0x0D537E–0x0D5382 */
}

int Bb_0D51B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 0x67u) != 0u)                    /* 0x0D51B0–0x0D51B4 */
        check_overhead(m, r, enemy);
    else
        follow_ledge(m, r, enemy);
    r->a[7] += 4u;                                       /* branch RTS */
    return 0;
}
