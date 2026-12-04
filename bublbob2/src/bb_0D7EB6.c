/* ROM 0x0D7EB6: respond to walls and check map cells for walking and jumping. */
#include "bb_auto.h"

/* ROM 0x002160: return the map byte at row * 36 + column in the word at SP+8. */
static void read_map_cell(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0101u);                                    /* 0x002160 */
    uint32_t map = rd32(m, sp + 4u);                              /* 0x002164 */
    uint16_t row = rd16(m, sp + 10u), column = rd16(m, sp + 12u);  /* 0x002168-0x002170 */
    int16_t index = (int16_t)(row * 36u + column);
    wr16(m, sp + 8u, rd8(m, map + (uint32_t)(int32_t)index));      /* 0x002174-0x00217C */
    r->a[7] = sp + 4u;                                            /* 0x002180-0x002184 */
}

static uint16_t probe_map_cell(const f3mem_t *m, f3regs_t *r, uint16_t column,
                               uint16_t row, uint32_t return_pc)
{
    r->d[0] = set_word(r->d[0], row);
    push_word(m, r, column);                                     /* 0x0D7EEA / 0x0D7F4A / 0x0D7FDE / 0x0D803C */
    push_word(m, r, row);                                        /* 0x0D7EF4 / 0x0D7F54 / 0x0D7FEA / 0x0D8048 */
    push_word(m, r, 0u);                                         /* 0x0D7EF6 / 0x0D7F56 / 0x0D7FEC / 0x0D804A */
    push_long(m, r, r->a[5] - 0xAD8u);                           /* 0x0D7EFA / 0x0D7F5A / 0x0D7FF0 / 0x0D804E */
    push_long(m, r, return_pc);                                  /* 0x0D7EFE / 0x0D7F5E / 0x0D7FF4 / 0x0D8052 */
    read_map_cell(m, r);
    uint16_t tile = rd16(m, r->a[7] + 4u);                       /* 0x0D7F04 / 0x0D7F64 / 0x0D7FFA / 0x0D8058 */
    r->d[0] = set_word(r->d[0], tile);
    r->a[7] += 10u;                                              /* 0x0D7F08 / 0x0D7F68 / 0x0D7FFE / 0x0D805C */
    return tile;
}

static void reverse_direction(const f3mem_t *m, uint32_t actor)
{
    wr8(m, actor + 0x66u, rd8(m, actor + 0x66u) ^ 1u);            /* 0x0D7ECE / 0x0D7F30 / 0x0D7FBE / 0x0D801A / 0x0D7E92 / 0x0D7EAA */
    wr8(m, actor + 0x6Au, (uint8_t)(rd8(m, actor + 0x6Au) + 1u)); /* 0x0D7ED4 / 0x0D7F36 / 0x0D7FC4 / 0x0D8020 / 0x0D7E98 / 0x0D7EB0 */
}

static void walk_and_probe(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    int left = rd8(m, actor + 0x66u) != 0u;                     /* 0x0D7EBE-0x0D7EC2 */
    if (rd8(m, actor + 1u) & (left ? 8u : 4u)) {                /* 0x0D7EC6-0x0D7ECC / 0x0D7F28-0x0D7F2E */
        reverse_direction(m, actor);
        return;
    }

    uint8_t delay = rd8(m, actor + 0x6Bu);                       /* 0x0D7EDA-0x0D7EDE / 0x0D7F3C-0x0D7F40 */
    if (delay != 0u) {
        wr8(m, actor + 0x6Bu, (uint8_t)(delay - 1u));            /* 0x0D7F88 */
        return;
    }

    uint16_t column = (uint16_t)((rd16(m, actor + 6u) >> 3) - 2u); /* 0x0D7EE2-0x0D7EE8 / 0x0D7F42-0x0D7F48 */
    uint16_t row = (uint16_t)((rd16(m, actor + 0xAu) >> 3) - 1u);  /* 0x0D7EEC-0x0D7EF2 / 0x0D7F4C-0x0D7F52 */
    uint16_t tile = probe_map_cell(m, r, column, row, left ? 0x0D7F64u : 0x0D7F04u);
    if (tile != 0u || !(rd8(m, actor + 2u) & 2u)) {              /* 0x0D7F0C-0x0D7F18 / 0x0D7F6C-0x0D7F78 */
        wr8(m, actor + 0x6Cu, 1u);                              /* 0x0D7F1A / 0x0D7F7A */
        wr8(m, actor + 0x6Bu, 10u);                             /* 0x0D7F20 / 0x0D7F80 */
    }
}

static void look_for_jump(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    if (rd8(m, actor + 0x64u) == 1u) {                          /* 0x0D7F8E-0x0D7F94 */
        uint16_t baseline = rd16(m, actor + 0x62u);               /* 0x0D7F96 */
        r->d[0] = set_word(r->d[0], baseline);
        if ((int16_t)baseline <= (int16_t)rd16(m, actor + 0xAu)) { /* 0x0D7F9A-0x0D7F9E */
            wr8(m, actor + 0x64u, 2u);                           /* 0x0D7FA0 */
            return;
        }
        wr8(m, actor + 0x64u, 0u);                               /* 0x0D7FA8 */
    }
    int left = rd8(m, actor + 0x66u) != 0u;                     /* 0x0D7FAC */
    if (rd8(m, actor + 1u) & (left ? 8u : 4u)) {                /* 0x0D7FB2-0x0D7FB8 / 0x0D800E-0x0D8014 */
        uint32_t x = rd32(m, actor + 6u);
        wr32(m, actor + 6u, left ? x + r->d[5] : x - r->d[5]);   /* 0x0D7FBA / 0x0D8016 */
        reverse_direction(m, actor);
        return;
    }

    uint16_t y = rd16(m, actor + 0xAu);
    if ((int16_t)y <= 0x38)                                      /* 0x0D7FCA-0x0D7FD0 / 0x0D8026-0x0D802C */
        return;
    uint16_t x = rd16(m, actor + 6u);
    uint16_t column = left ? (uint16_t)((uint16_t)(x - 16u) >> 3)
                           : (uint16_t)((x >> 3) - 2u);          /* 0x0D7FD2-0x0D7FD8 / 0x0D802E-0x0D8036 */
    r->d[1] = set_word(r->d[1], column);
    uint16_t count = 4u;                                         /* 0x0D7FDA / 0x0D8038 */
    do {
        r->d[2] = set_word(r->d[2], count);
        uint16_t row = (uint16_t)((rd16(m, actor + 0xAu) >> 3) - count - 2u); /* 0x0D7FE0-0x0D7FE8 / 0x0D803E-0x0D8046 */
        if (probe_map_cell(m, r, column, row, left ? 0x0D8058u : 0x0D7FFAu) == 0u) { /* 0x0D8002-0x0D8004 / 0x0D8060-0x0D8062 */
            wr8(m, actor + 0x64u, 1u);                           /* 0x0D806A */
            return;
        }
    } while (count-- != 0u);                                     /* 0x0D8008 / 0x0D8064 */
    r->d[2] = set_word(r->d[2], count);
}

int Bb_0D7EB6(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[6] + 0x67u) != 0u)                           /* 0x0D7EB6-0x0D7EBA */
        look_for_jump(m, r);
    else
        walk_and_probe(m, r);
    /* RTS at 0x0D7ED8, 0x0D7F18, 0x0D7F26, 0x0D7F3A, 0x0D7F78, 0x0D7F86,
     * 0x0D7F8C, 0x0D7FA6, 0x0D7FC8, 0x0D800C, 0x0D8024, 0x0D8068 or 0x0D8070. */
    r->a[7] += 4u;
    return 0;
}
