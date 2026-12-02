/* ROM 0x0BF4EC: turn at walls and probe the map for movement transitions. */
#include "bb_auto.h"

#include <stdbool.h>

/* ROM 0x002160: return map[row * 36 + col] in the caller's stack word. */
static uint8_t map_cell(const f3mem_t *m, f3regs_t *r, uint16_t col,
                        uint16_t row, uint32_t ret)
{
    uint32_t sp = r->a[7], map = r->a[5] - 0xAD8u;
    push_word(m, r, col);
    push_word(m, r, row);
    push_word(m, r, 0u);
    push_long(m, r, map);
    push_long(m, r, ret);
    push_long(m, r, r->a[0]);                                       /* 0x002160 */
    push_long(m, r, r->d[0]);
    uint16_t offset = (uint16_t)(rd16(m, r->a[7] + 0x12u) * 36u +
                                 rd16(m, r->a[7] + 0x14u));          /* 0x002168–0x002170 */
    uint8_t cell = rd8(m, rd32(m, r->a[7] + 0x0Cu) +
                           (uint32_t)(int32_t)(int16_t)offset);      /* 0x002164, 0x002174–0x002178 */
    wr16(m, r->a[7] + 0x10u, cell);                                 /* 0x00217C */
    r->a[7] = sp;                                                   /* 0x002180–0x002184 and argument cleanup */
    return cell;
}

int Bb_0BF4EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    bool airborne = rd8(m, a6 + 0x69u) != 0u;                        /* 0x0BF4EC–0x0BF4F0 */
    if (airborne && rd8(m, a6 + 0x66u) == 1u) {                     /* 0x0BF5C4–0x0BF5CA */
        uint16_t target_y = rd16(m, a6 + 0x64u);                     /* 0x0BF5CC */
        r->d[0] = set_word(r->d[0], target_y);
        if ((int16_t)target_y <= (int16_t)rd16(m, a6 + 10u)) {       /* 0x0BF5D0–0x0BF5D4 */
            wr8(m, a6 + 0x66u, 2u);                                   /* 0x0BF5D6 */
            uint16_t delay = rd16(m, a6 + 0x7Au) >> 1;              /* 0x0BF5DC–0x0BF5E0 */
            r->d[0] = set_word(r->d[0], delay);
            wr16(m, a6 + 0x72u, delay);                               /* 0x0BF5E2–0x0BF5E6 */
            goto out;
        }
        wr8(m, a6 + 0x66u, 0u);                                     /* 0x0BF5E8 */
    }

    uint8_t direction = rd8(m, a6 + 0x68u);                          /* 0x0BF4F4–0x0BF4F8, 0x0BF5EC–0x0BF5F0 */
    bool left = direction != 0u;
    uint8_t wall = left ? 8u : 4u;
    if (rd8(m, a6 + 1u) & wall) {                                   /* 0x0BF4FC–0x0BF502, 0x0BF55E–0x0BF564, 0x0BF5F2–0x0BF5F8, 0x0BF65A–0x0BF660 */
        if (airborne) {
            uint32_t correction = left ? r->d[5] : 0u - r->d[5];   /* 0x0BF5FA, 0x0BF662 */
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) + correction);
        }
        wr8(m, a6 + 0x68u, direction ^ 1u);                         /* 0x0BF504, 0x0BF566, 0x0BF5FE, 0x0BF666 */
        wr8(m, a6 + 0x6Cu, (uint8_t)(rd8(m, a6 + 0x6Cu) + 1u));    /* 0x0BF50A, 0x0BF56C, 0x0BF604, 0x0BF66C */
        goto out;                                                   /* 0x0BF50E, 0x0BF570, 0x0BF608, 0x0BF670 */
    }

    if (!airborne) {
        uint8_t delay = rd8(m, a6 + 0x6Eu);
        if (delay) {                                                /* 0x0BF510–0x0BF514, 0x0BF572–0x0BF576 */
            wr8(m, a6 + 0x6Eu, (uint8_t)(delay - 1u));              /* 0x0BF5BE–0x0BF5C2 */
            goto out;
        }
        uint16_t col = (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u);
        uint16_t row = (uint16_t)((rd16(m, a6 + 10u) >> 3) - 1u);
        r->d[0] = set_word(r->d[0], row);                            /* 0x0BF518–0x0BF52A, 0x0BF578–0x0BF58A */
        uint8_t tile = map_cell(m, r, col, row, left ? 0x0BF59Au : 0x0BF53Au); /* 0x0BF52C–0x0BF53E, 0x0BF58C–0x0BF59E */
        r->d[0] = set_word(r->d[0], tile);
        if (tile || !(rd8(m, a6 + 2u) & 2u)) {                       /* 0x0BF542–0x0BF54E, 0x0BF5A2–0x0BF5AE */
            wr8(m, a6 + 0x70u, 1u);                                   /* 0x0BF550, 0x0BF5B0 */
            wr8(m, a6 + 0x6Eu, 10u);                                  /* 0x0BF556, 0x0BF5B6 */
        }
        goto out;                                                   /* 0x0BF55C, 0x0BF5BC */
    }

    uint16_t delay = rd16(m, a6 + 0x72u);
    if (!(delay & 0x8000u)) {                                       /* 0x0BF60A–0x0BF614, 0x0BF672–0x0BF67C */
        wr16(m, a6 + 0x72u, (uint16_t)(delay - 1u));
        goto out;
    }
    uint16_t y = rd16(m, a6 + 10u);
    if ((int16_t)y <= 0x38)                                         /* 0x0BF616–0x0BF61C, 0x0BF67E–0x0BF684 */
        goto out;
    uint16_t col = (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u);
    r->d[1] = set_word(r->d[1], col);                               /* 0x0BF61E–0x0BF624, 0x0BF686–0x0BF68C */
    r->d[2] = set_word(r->d[2], 4u);                                /* 0x0BF626, 0x0BF68E */
    for (int i = 4; i >= 0; --i) {
        uint16_t row = (uint16_t)((y >> 3) - 2u - i);
        r->d[0] = set_word(r->d[0], row);                            /* 0x0BF62A–0x0BF636, 0x0BF692–0x0BF69E */
        uint8_t tile = map_cell(m, r, col, row, left ? 0x0BF6AEu : 0x0BF646u); /* 0x0BF638–0x0BF64A, 0x0BF6A0–0x0BF6B2 */
        r->d[0] = set_word(r->d[0], tile);
        if (!tile) {                                                /* 0x0BF64E–0x0BF650, 0x0BF6B6–0x0BF6B8 */
            wr8(m, a6 + 0x66u, 1u);                                   /* 0x0BF6C0–0x0BF6C6 */
            goto out;
        }
        r->d[2] = set_word(r->d[2], (uint16_t)(i - 1));              /* 0x0BF654, 0x0BF6BA */
    }
out:
    r->a[7] += 4u;                                                  /* 0x0BF658, 0x0BF6BE and early RTS */
    return 0;
}
