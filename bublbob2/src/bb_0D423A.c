/* ROM 0x0D423A: turn at walls, request a short jump near a ledge, or
 * search up to five rows for a passage in the alternate movement mode. */
#include "bb_auto.h"

/* ROM 0x002160: look up a cell in the 36-column map. The callee
 * restores D0/A0 and returns the byte as a word in its stack arguments. */
static uint16_t map_cell(const f3mem_t *m, uint32_t map, uint16_t row, uint16_t column)
{
    int16_t offset = (int16_t)(uint16_t)(row * 0x24u + column); /* 0x002168-0x002170 */

    return rd8(m, map + (uint32_t)(int32_t)offset);             /* 0x002174-0x00217C */
}

int Bb_0D423A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint32_t map = r->a[5] - 0x0AD8u;
    uint8_t direction = rd8(m, enemy + 0x66u);
    uint8_t wall = direction == 0u ? 4u : 8u;
    uint16_t mode = rd8(m, enemy + 0x67u);                    /* 0x0D423A-0x0D423E */
    uint16_t x, y, column;

    if (mode != 0u && rd8(m, enemy + 0x64u) == 1u) {        /* 0x0D4312-0x0D4318 */
        uint16_t height = rd16(m, enemy + 0x62u);             /* 0x0D431A */

        r->d[0] = (r->d[0] & 0xFFFF0000u) | height;
        if ((int16_t)height <= (int16_t)rd16(m, enemy + 0x0Au)) { /* 0x0D431E-0x0D4322 */
            uint16_t timer = rd16(m, enemy + 0x7Au) >> 1;     /* 0x0D432A-0x0D432E */

            wr8(m, enemy + 0x64u, 2u);                      /* 0x0D4324 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | timer;
            wr16(m, enemy + 0x6Eu, timer);                  /* 0x0D4330 */
            goto done;
        }
        wr8(m, enemy + 0x64u, 0u);                          /* 0x0D4336 */
    }

    if (rd8(m, enemy + 1u) & wall) {                        /* 0x0D4242-0x0D4250 / 0x0D42AC / 0x0D433A-0x0D4346 / 0x0D43A8 */
        if (mode != 0u) {                                   /* 0x0D4348 / 0x0D43B0 */
            uint32_t position = rd32(m, enemy + 6u);

            wr32(m, enemy + 6u, direction == 0u ? position - r->d[5] : position + r->d[5]);
        }
        wr8(m, enemy + 0x66u, direction ^ 1u);               /* 0x0D4252 / 0x0D42B4 / 0x0D434C / 0x0D43B4 */
        wr8(m, enemy + 0x6Au, (uint8_t)(rd8(m, enemy + 0x6Au) + 1u)); /* 0x0D4258 / 0x0D42BA / 0x0D4352 / 0x0D43BA */
        goto done;
    }

    if (mode == 0u) {
        uint8_t cooldown = rd8(m, enemy + 0x6Bu);            /* 0x0D425E / 0x0D42C0 */
        uint16_t cell;

        if (cooldown != 0u) {
            wr8(m, enemy + 0x6Bu, (uint8_t)(cooldown - 1u)); /* 0x0D430C */
            goto done;
        }
        x = rd16(m, enemy + 6u);                            /* 0x0D4266 / 0x0D42C6 */
        y = rd16(m, enemy + 0x0Au);                         /* 0x0D4270 / 0x0D42D0 */
        cell = map_cell(m, map, (uint16_t)((y >> 3) - 1u),
                        (uint16_t)((x >> 3) - 2u));         /* 0x0D426A-0x0D4290 / 0x0D42CA-0x0D42F0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | cell;
        if (cell != 0u || !(rd8(m, enemy + 2u) & 2u)) {      /* 0x0D4292-0x0D429A / 0x0D42F2-0x0D42FA */
            wr8(m, enemy + 0x6Cu, 1u);                      /* 0x0D429E / 0x0D42FE */
            wr8(m, enemy + 0x6Bu, 0x0Au);                   /* 0x0D42A4 / 0x0D4304 */
        }
        goto done;
    }

    uint16_t timer = rd16(m, enemy + 0x6Eu);                  /* 0x0D4358 / 0x0D43C0 */
    if (!(timer & 0x8000u)) {
        wr16(m, enemy + 0x6Eu, (uint16_t)(timer - 1u));       /* 0x0D435E / 0x0D43C6 */
        goto done;
    }
    y = rd16(m, enemy + 0x0Au);
    if ((int16_t)y <= 0x38)                                 /* 0x0D4364-0x0D436A / 0x0D43CC-0x0D43D2 */
        goto done;
    x = rd16(m, enemy + 6u);
    column = direction == 0u ? (uint16_t)((x >> 3) - 2u) :
                              (uint16_t)((uint16_t)(x - 0x10u) >> 3); /* 0x0D436C-0x0D4372 / 0x0D43D4-0x0D43DC */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | column;
    for (int16_t row_offset = 4; row_offset >= 0; row_offset--) { /* 0x0D4374 / 0x0D43DE */
        uint16_t row = (uint16_t)((y >> 3) - row_offset - 2u);
        uint16_t cell = map_cell(m, map, row, column);      /* 0x0D4378-0x0D439C / 0x0D43E2-0x0D4406 */

        r->d[0] = (r->d[0] & 0xFFFF0000u) | cell;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)row_offset;
        if (cell == 0u) {                                   /* 0x0D439E / 0x0D4408 */
            wr8(m, enemy + 0x64u, 1u);                      /* 0x0D4410 */
            goto done;
        }
    }
    r->d[2] |= 0xFFFFu;                                      /* 0x0D43A2 / 0x0D440A */
done:
    r->a[7] += 4u;                                           /* rts */
    return 0;
}
