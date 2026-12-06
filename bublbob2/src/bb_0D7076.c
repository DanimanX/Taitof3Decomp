/* ROM 0x0D7076: turn at walls and use the block map to trigger jumps or climbing.
 * Fixed (stack compare): read_map_cell (ROM 0x002160) movem.l d0/a0 frame added
 */
/* Stack fix: read_map_cell pushes the 0x002160 movem.l d0/a0 frame. */
#include "bb_auto.h"

/* ROM 0x002160: return the 36-column map cell through the output word. */
static void read_map_cell(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp;
    uint32_t map;
    uint16_t row;
    uint16_t index;
    uint8_t tile;

    push_movem(m, r, 0x0101u);                 /* 0x002160 movem.l d0/a0,-(a7) */
    sp = r->a[7];
    map = rd32(m, sp + 0xCu);                  /* 0x002164 */
    row = rd16(m, sp + 0x12u);                 /* 0x002168 */
    index = (uint16_t)(row * 36u + rd16(m, sp + 0x14u)); /* 0x00216C-0x002170 */
    tile = rd8(m, map + (uint32_t)(int32_t)(int16_t)index); /* 0x002174-0x002178 */

    wr16(m, sp + 0x10u, tile);                 /* 0x00217C */
    r->d[0] = rd32(m, sp);                     /* 0x002180 movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, sp + 4u);
    r->a[7] = sp + 12u;                        /* 0x002184 rts */
}

static uint16_t probe(const f3mem_t *m, f3regs_t *r, uint16_t column,
                      uint16_t row, uint32_t return_pc)
{
    uint16_t tile;

    /* 0x0D70AA-0x0D70C8, 0x0D710A-0x0D7128,
       0x0D719E-0x0D71BE, 0x0D71FA-0x0D721A */
    push_word(m, r, column);
    r->d[0] = set_word(r->d[0], row);
    push_word(m, r, row);
    push_word(m, r, 0u);
    push_long(m, r, r->a[5] - 0xAD8u);
    push_long(m, r, return_pc);
    read_map_cell(m, r);
    tile = rd16(m, r->a[7] + 4u);
    r->d[0] = set_word(r->d[0], tile);
    r->a[7] += 10u;
    return tile;
}

static void turn(const f3mem_t *m, uint32_t enemy)
{
    wr8(m, enemy + 0x66u, rd8(m, enemy + 0x66u) ^ 1u);
    wr8(m, enemy + 0x6Au, rd8(m, enemy + 0x6Au) + 1u);
}

int Bb_0D7076(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint8_t wall;
    uint16_t column, row;
    int left;

    if (rd8(m, enemy + 0x67u) == 0u) {         /* 0x0D7076-0x0D707A */
        left = rd8(m, enemy + 0x66u) != 0u;   /* 0x0D707E-0x0D7082 */
        wall = left ? 8u : 4u;                /* 0x0D7086, 0x0D70E8 */
        if (rd8(m, enemy + 1u) & wall) {       /* 0x0D708C, 0x0D70EE */
            turn(m, enemy);                   /* 0x0D708E-0x0D7098, 0x0D70F0-0x0D70FA */
            goto out;
        }
        if (rd8(m, enemy + 0x6Bu) != 0u) {    /* 0x0D709A-0x0D709E, 0x0D70FC-0x0D7100 */
            wr8(m, enemy + 0x6Bu, rd8(m, enemy + 0x6Bu) - 1u); /* 0x0D7148-0x0D714C */
            goto out;
        }
        column = (uint16_t)((rd16(m, enemy + 6u) >> 3) - 2u); /* 0x0D70A2-0x0D70A8, 0x0D7102-0x0D7108 */
        row = (uint16_t)((rd16(m, enemy + 0x0Au) >> 3) - 1u); /* 0x0D70AC-0x0D70B2, 0x0D710C-0x0D7112 */
        if (probe(m, r, column, row, left ? 0x0D7124u : 0x0D70C4u) != 0u ||
            !(rd8(m, enemy + 2u) & 2u)) {     /* 0x0D70CC-0x0D70D8, 0x0D712C-0x0D7138 */
            wr8(m, enemy + 0x6Cu, 1u);        /* 0x0D70DA, 0x0D713A */
            wr8(m, enemy + 0x6Bu, 10u);       /* 0x0D70E0-0x0D70E6, 0x0D7140-0x0D7146 */
        }
        goto out;
    }

    if (rd8(m, enemy + 0x64u) == 1u) {         /* 0x0D714E-0x0D7154 */
        uint16_t saved_y = rd16(m, enemy + 0x62u);

        r->d[0] = set_word(r->d[0], saved_y);  /* 0x0D7156 */
        if ((int16_t)saved_y <= (int16_t)rd16(m, enemy + 0x0Au)) { /* 0x0D715A-0x0D715E */
            wr8(m, enemy + 0x64u, 2u);        /* 0x0D7160-0x0D7166 */
            goto out;
        }
        wr8(m, enemy + 0x64u, 0u);            /* 0x0D7168 */
    }
    left = rd8(m, enemy + 0x66u) != 0u;       /* 0x0D716C-0x0D7170 */
    wall = left ? 8u : 4u;                    /* 0x0D7172, 0x0D71CE */
    if (rd8(m, enemy + 1u) & wall) {           /* 0x0D7178, 0x0D71D4 */
        uint32_t x = rd32(m, enemy + 6u);

        wr32(m, enemy + 6u, left ? x + r->d[5] : x - r->d[5]); /* 0x0D717A, 0x0D71D6 */
        turn(m, enemy);                       /* 0x0D717E-0x0D7188, 0x0D71DA-0x0D71E4 */
        goto out;
    }
    if ((int16_t)rd16(m, enemy + 0x0Au) <= 0x38) /* 0x0D718A-0x0D7190, 0x0D71E6-0x0D71EC */
        goto out;
    column = (uint16_t)((rd16(m, enemy + 6u) >> 3) - 2u); /* 0x0D7192-0x0D7198, 0x0D71EE-0x0D71F4 */
    r->d[1] = set_word(r->d[1], column);
    r->d[2] = set_word(r->d[2], 4u);           /* 0x0D719A, 0x0D71F6 */
    for (uint16_t remaining = 4u;; --remaining) {
        row = (uint16_t)((rd16(m, enemy + 0x0Au) >> 3) - remaining - 2u); /* 0x0D71A0-0x0D71A8, 0x0D71FC-0x0D7204 */
        if (probe(m, r, column, row, left ? 0x0D7216u : 0x0D71BAu) == 0u) { /* 0x0D71C2-0x0D71C4, 0x0D721E-0x0D7220 */
            wr8(m, enemy + 0x64u, 1u);        /* 0x0D7228-0x0D722E */
            break;
        }
        r->d[2] = set_word(r->d[2], (uint16_t)(remaining - 1u)); /* 0x0D71C8, 0x0D7222 dbra */
        if (remaining == 0u)
            break;
    }

out:
    r->a[7] += 4u;                            /* rts, including 0x0D71CC and 0x0D7226 */
    return 0;
}
