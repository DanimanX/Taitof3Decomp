/* ROM 0x0C242E: turn at walls and probe the map for a vertical move. */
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

int Bb_0C242E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    int alternate = rd8(m, enemy + 0x69u) != 0u;          /* 0x0C242E-0x0C2432 */
    if (alternate && rd8(m, enemy + 0x66u) == 1u) {      /* 0x0C2506-0x0C250C */
        uint16_t y = rd16(m, enemy + 0x64u);             /* 0x0C250E */
        r->d[0] = set_word(r->d[0], y);
        if ((int16_t)y <= (int16_t)rd16(m, enemy + 0xAu)) {    /* 0x0C2512-0x0C2516 */
            wr8(m, enemy + 0x66u, 2u);                   /* 0x0C2518 */
            uint16_t timer = rd16(m, enemy + 0x7Au) >> 1;   /* 0x0C251E-0x0C2522 */
            r->d[0] = set_word(r->d[0], timer);
            wr16(m, enemy + 0x72u, timer);                    /* 0x0C2524-0x0C2528 */
            goto out;
        }
        wr8(m, enemy + 0x66u, 0u);                       /* 0x0C252A */
    }

    uint8_t facing = rd8(m, enemy + 0x68u);            /* 0x0C2436-0x0C243A, 0x0C252E-0x0C2532 */
    if (rd8(m, enemy + 1u) & (facing ? 8u : 4u)) {           /* 0x0C243E-0x0C2444, 0x0C24A0-0x0C24A6, 0x0C2534-0x0C253A, 0x0C259C-0x0C25A2 */
        if (alternate) {
            uint32_t dx = facing ? r->d[5] : 0u - r->d[5];   /* 0x0C253C, 0x0C25A4 */
            wr32(m, enemy + 6u, rd32(m, enemy + 6u) + dx);
        }
        wr8(m, enemy + 0x68u, facing ^ 1u);             /* 0x0C2446, 0x0C24A8, 0x0C2540, 0x0C25A8 */
        wr8(m, enemy + 0x6Cu, rd8(m, enemy + 0x6Cu) + 1u); /* 0x0C244C-0x0C2450, 0x0C24AE-0x0C24B2, 0x0C2546-0x0C254A, 0x0C25AE-0x0C25B2 */
        goto out;
    }

    if (!alternate) {
        uint8_t cooldown = rd8(m, enemy + 0x6Eu);          /* 0x0C2452-0x0C2456, 0x0C24B4-0x0C24B8 */
        if (cooldown != 0u) {
            wr8(m, enemy + 0x6Eu, cooldown - 1u);          /* 0x0C2500-0x0C2504 */
        } else {
            uint16_t column = (rd16(m, enemy + 6u) >> 3) - 2u; /* 0x0C245A-0x0C2462, 0x0C24BA-0x0C24C2 */
            uint16_t row = (rd16(m, enemy + 0xAu) >> 3) - 1u; /* 0x0C2464-0x0C246C, 0x0C24C4-0x0C24CC */
            r->d[0] = set_word(r->d[0], row);
            uint16_t cell = map_cell(m, r, column, row, facing ? 0x0C24DCu : 0x0C247Cu); /* 0x0C246E-0x0C2484, 0x0C24CE-0x0C24E4 */
            r->d[0] = set_word(r->d[0], cell);
            if (cell != 0u || !(rd8(m, enemy + 2u) & 2u)) { /* 0x0C2486-0x0C2490, 0x0C24E6-0x0C24F0 */
                wr8(m, enemy + 0x70u, 1u); /* 0x0C2492, 0x0C24F2 */
                wr8(m, enemy + 0x6Eu, 10u);                /* 0x0C2498-0x0C249E, 0x0C24F8-0x0C24FE */
            }
        }
        goto out;
    }

    uint16_t timer = rd16(m, enemy + 0x72u);                 /* 0x0C254C-0x0C2550, 0x0C25B4-0x0C25B8 */
    if (!(timer & 0x8000u)) {
        wr16(m, enemy + 0x72u, timer - 1u);                  /* 0x0C2552-0x0C2556, 0x0C25BA-0x0C25BE */
        goto out;
    }
    if ((int16_t)rd16(m, enemy + 0xAu) > 0x38) {            /* 0x0C2558-0x0C255E, 0x0C25C0-0x0C25C6 */
        uint16_t x = rd16(m, enemy + 6u);                     /* 0x0C2560, 0x0C25C8 */
        uint16_t column = (x >> 3) - 2u; /* 0x0C2564-0x0C2566, 0x0C25CC-0x0C25CE */
        uint16_t count = 4u;                                 /* 0x0C2568, 0x0C25D0 */
        r->d[1] = set_word(r->d[1], column);
        do {
            uint16_t row = (rd16(m, enemy + 0xAu) >> 3) - count - 2u; /* 0x0C256C-0x0C2578, 0x0C25D4-0x0C25E0 */
            r->d[0] = set_word(r->d[0], row);
            r->d[2] = set_word(r->d[2], count);
            uint16_t cell = map_cell(m, r, column, row, facing ? 0x0C25F0u : 0x0C2588u); /* 0x0C257A-0x0C2590, 0x0C25E2-0x0C25F8 */
            r->d[0] = set_word(r->d[0], cell);
            if (cell == 0u) {                                /* 0x0C2592, 0x0C25FA */
                wr8(m, enemy + 0x66u, 1u);                /* 0x0C2602 */
                goto out;
            }
        } while (count-- != 0u);                             /* 0x0C2596, 0x0C25FC */
        r->d[2] = set_word(r->d[2], count);
    }

out:
    r->a[7] += 4u;                                            /* 0x0C259A, 0x0C2600, 0x0C2608 */
    return 0;
}
