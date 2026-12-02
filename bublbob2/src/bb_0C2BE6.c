/* ROM 0x0C2BE6: turn at walls and probe the map for a vertical move. */
#include "bb_auto.h"

/* ROM 0x002160: read a byte from the map into the caller's result word. */
static uint16_t map_cell(const f3mem_t *m, f3regs_t *r,
                         uint16_t column, uint16_t row, uint32_t ret)
{
    uint32_t sp = r->a[7];
    wr16(m, sp - 2u, column);
    wr16(m, sp - 4u, row);
    wr16(m, sp - 6u, 0u);
    wr32(m, sp - 10u, r->a[5] - 0xAD8u);
    wr32(m, sp - 14u, ret);
    wr32(m, sp - 22u, r->d[0]);                               /* 0x002160 */
    wr32(m, sp - 18u, r->a[0]);
    uint32_t map = rd32(m, sp - 10u);                         /* 0x002164 */
    uint16_t index = rd16(m, sp - 4u) * 0x24u;                /* 0x002168-0x00216C */
    index += rd16(m, sp - 2u);                                /* 0x002170 */
    uint16_t value = rd8(m, map + (uint32_t)(int32_t)(int16_t)index); /* 0x002174-0x002178 */
    wr16(m, sp - 6u, value);                                  /* 0x00217C-0x002184 */
    return value;
}

int Bb_0C2BE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    int alternate = rd8(m, enemy + 0x67u) != 0u;          /* 0x0C2BE6-0x0C2BEA */
    if (alternate && rd8(m, enemy + 0x64u) == 1u) {      /* 0x0C2CAE-0x0C2CB4 */
        uint16_t y = rd16(m, enemy + 0x62u);             /* 0x0C2CB6 */
        r->d[0] = set_word(r->d[0], y);
        if ((int16_t)y <= (int16_t)rd16(m, enemy + 0xAu)) {    /* 0x0C2CBA-0x0C2CBE */
            wr8(m, enemy + 0x64u, 2u);                   /* 0x0C2CC0 */
            goto out;
        }
        wr8(m, enemy + 0x64u, 0u);                       /* 0x0C2CC8 */
    }

    uint8_t facing = rd8(m, enemy + 0x66u);            /* 0x0C2BEE-0x0C2BF2, 0x0C2CCC-0x0C2CD0 */
    if (rd8(m, enemy + 1u) & (facing ? 8u : 4u)) {           /* 0x0C2BF6-0x0C2BFC, 0x0C2C50-0x0C2C56, 0x0C2CD2-0x0C2CD8, 0x0C2D2E-0x0C2D34 */
        if (alternate) {
            uint32_t dx = facing ? r->d[5] : 0u - r->d[5];   /* 0x0C2CDA, 0x0C2D36 */
            wr32(m, enemy + 6u, rd32(m, enemy + 6u) + dx);
        }
        wr8(m, enemy + 0x66u, facing ^ 1u);             /* 0x0C2BFE, 0x0C2C58, 0x0C2CDE, 0x0C2D3A */
        wr8(m, enemy + 0x6Au, rd8(m, enemy + 0x6Au) + 1u); /* 0x0C2C04-0x0C2C08, 0x0C2C5E-0x0C2C62, 0x0C2CE4-0x0C2CE8, 0x0C2D40-0x0C2D44 */
        goto out;
    }

    if (!alternate) {
        uint8_t cooldown = rd8(m, enemy + 0x6Bu);          /* 0x0C2C0A-0x0C2C0E, 0x0C2C64-0x0C2C68 */
        if (cooldown != 0u) {
            wr8(m, enemy + 0x6Bu, cooldown - 1u);          /* 0x0C2CA8-0x0C2CAC */
        } else {
            uint16_t column = (rd16(m, enemy + 6u) >> 3) - 2u; /* 0x0C2C12-0x0C2C1A, 0x0C2C6A-0x0C2C72 */
            uint16_t row = (rd16(m, enemy + 0xAu) >> 3) - 1u; /* 0x0C2C1C-0x0C2C24, 0x0C2C74-0x0C2C7C */
            r->d[0] = set_word(r->d[0], row);
            uint16_t cell = map_cell(m, r, column, row, facing ? 0x0C2C8Cu : 0x0C2C34u); /* 0x0C2C26-0x0C2C3C, 0x0C2C7E-0x0C2C94 */
            r->d[0] = set_word(r->d[0], cell);
            if (cell != 0u) { /* 0x0C2C3E-0x0C2C40, 0x0C2C96-0x0C2C98 */
                wr8(m, enemy + 0x6Eu, rd8(m, enemy + 0x6Eu) | 1u); /* 0x0C2C42, 0x0C2C9A */
                wr8(m, enemy + 0x6Bu, 10u);                /* 0x0C2C48-0x0C2C4E, 0x0C2CA0-0x0C2CA6 */
            }
        }
        goto out;
    }

    if ((int16_t)rd16(m, enemy + 0xAu) > 0x38) {            /* 0x0C2CEA-0x0C2CF0, 0x0C2D46-0x0C2D4C */
        uint16_t x = rd16(m, enemy + 6u);                     /* 0x0C2CF2, 0x0C2D4E */
        uint16_t column = facing ? ((uint16_t)(x - 16u) >> 3) : (x >> 3) - 2u; /* 0x0C2CF6-0x0C2CF8, 0x0C2D52-0x0C2D56 */
        uint16_t count = 4u;                                 /* 0x0C2CFA, 0x0C2D58 */
        r->d[1] = set_word(r->d[1], column);
        do {
            uint16_t row = (rd16(m, enemy + 0xAu) >> 3) - count - 2u; /* 0x0C2CFE-0x0C2D0A, 0x0C2D5C-0x0C2D68 */
            r->d[0] = set_word(r->d[0], row);
            r->d[2] = set_word(r->d[2], count);
            uint16_t cell = map_cell(m, r, column, row, facing ? 0x0C2D78u : 0x0C2D1Au); /* 0x0C2D0C-0x0C2D22, 0x0C2D6A-0x0C2D80 */
            r->d[0] = set_word(r->d[0], cell);
            if (cell == 0u) {                                /* 0x0C2D24, 0x0C2D82 */
                wr8(m, enemy + 0x64u, 1u);                /* 0x0C2D8A */
                goto out;
            }
        } while (count-- != 0u);                             /* 0x0C2D28, 0x0C2D84 */
        r->d[2] = set_word(r->d[2], count);
    }

out:
    r->a[7] += 4u;                                            /* 0x0C2D2C, 0x0C2D88, 0x0C2D90 */
    return 0;
}
