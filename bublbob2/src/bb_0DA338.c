/* ROM 0x0DA338: turn at walls or scan map tiles for a jump. */
#include "bb_auto.h"

/* ROM 0x002160: read the indexed tile into the caller's result word. */
static int h_002160(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    wr32(m, sp - 8u, r->d[0]);                  /* 0x002160 movem.l */
    wr32(m, sp - 4u, r->a[0]);
    uint32_t map = rd32(m, sp + 4u);            /* 0x002164 */
    uint16_t index = (uint16_t)(rd16(m, sp + 10u) * 36u +
                                rd16(m, sp + 12u)); /* 0x002168-0x002170 */
    wr16(m, sp + 8u, rd8(m, map + (uint32_t)(int32_t)(int16_t)index)); /* 0x002174-0x00217C */
    r->a[7] = sp + 4u;                         /* 0x002180-0x002184 */
    return 0;
}

/* Push the caller's tile coordinates and retrieve the word returned on the stack. */
static uint16_t map_tile(const f3mem_t *m, f3regs_t *r, uint16_t col, uint16_t row, uint32_t ret)
{
    push_word(m, r, col);                       /* 0x0DA36C / 0x0DA3CC / 0x0DA460 / 0x0DA4BC / 0x0DA5F4 */
    push_word(m, r, row);                       /* 0x0DA376 / 0x0DA3D6 / 0x0DA46C / 0x0DA4C8 / 0x0DA5F6 */
    push_word(m, r, 0u);                        /* 0x0DA378 / 0x0DA3D8 / 0x0DA46E / 0x0DA4CA / 0x0DA5F8 */
    push_long(m, r, r->a[5] - 0xAD8u);         /* 0x0DA37C / 0x0DA3DC / 0x0DA472 / 0x0DA4CE / 0x0DA5FC */
    push_long(m, r, ret);                       /* 0x0DA380 / 0x0DA3E0 / 0x0DA476 / 0x0DA4D2 / 0x0DA600 */
    h_002160(m, r);
    uint16_t tile = rd16(m, r->a[7] + 4u);     /* 0x0DA386 / 0x0DA3E6 / 0x0DA47C / 0x0DA4D8 / 0x0DA606 */
    r->a[7] += 10u;                             /* 0x0DA38A / 0x0DA3EA / 0x0DA480 / 0x0DA4DC / 0x0DA60A */
    return tile;
}

/* 0x0DA340: alternate entry for the wall and tile checks. */
static int h_0DA340(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    int left = rd8(m, obj + 0x68u) != 0u;       /* 0x0DA340-0x0DA344 */
    uint8_t wall = left ? 8u : 4u;

    if (rd8(m, obj + 1u) & wall) {              /* 0x0DA348-0x0DA34E / 0x0DA3AA-0x0DA3B0 */
        wr8(m, obj + 0x68u, rd8(m, obj + 0x68u) ^ 1u); /* 0x0DA350 / 0x0DA3B2 */
        wr8(m, obj + 0x6Cu, (uint8_t)(rd8(m, obj + 0x6Cu) + 1u)); /* 0x0DA356 / 0x0DA3B8 */
    } else if (rd8(m, obj + 0x6Eu) != 0u) {    /* 0x0DA35C-0x0DA360 / 0x0DA3BE-0x0DA3C2 */
        wr8(m, obj + 0x6Eu, (uint8_t)(rd8(m, obj + 0x6Eu) - 1u)); /* 0x0DA40A */
    } else {
        uint16_t col = (uint16_t)((rd16(m, obj + 6u) >> 3) - 2u); /* 0x0DA364-0x0DA36A / 0x0DA3C4-0x0DA3CA */
        uint16_t row = (uint16_t)((rd16(m, obj + 0xAu) >> 3) - 1u); /* 0x0DA36E-0x0DA374 / 0x0DA3CE-0x0DA3D4 */
        r->d[0] = set_word(r->d[0], row);
        uint16_t tile = map_tile(m, r, col, row, left ? 0x000DA3E6u : 0x000DA386u);
        r->d[0] = set_word(r->d[0], tile);
        if (tile != 0u || !(rd8(m, obj + 2u) & 2u)) { /* 0x0DA38E-0x0DA398 / 0x0DA3EE-0x0DA3F8 */
            wr8(m, obj + 0x6Du, rd8(m, obj + 0x6Du) | 4u); /* 0x0DA39C / 0x0DA3FC */
            wr8(m, obj + 0x6Eu, 10u);          /* 0x0DA3A2 / 0x0DA402 */
        }
    }
    r->a[7] += 4u;                             /* 0x0DA35A / 0x0DA39A / 0x0DA3A8 / 0x0DA3BC / 0x0DA3FA / 0x0DA408 / 0x0DA40E */
    return 0;
}

int Bb_0DA338(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    if (rd8(m, obj + 0x69u) == 0u)              /* 0x0DA338-0x0DA33C */
        return h_0DA340(m, r);

    uint16_t y = rd16(m, obj + 0xAu);
    if (rd8(m, obj + 0x66u) == 1u) {           /* 0x0DA410-0x0DA416 */
        uint16_t saved_y = rd16(m, obj + 0x64u); /* 0x0DA418 */
        r->d[0] = set_word(r->d[0], saved_y);
        if ((int16_t)saved_y <= (int16_t)y) {   /* 0x0DA41C-0x0DA420 */
            wr8(m, obj + 0x66u, 2u);            /* 0x0DA422 */
            goto done;                         /* 0x0DA428 */
        }
        wr8(m, obj + 0x66u, 0u);                /* 0x0DA42A */
    }

    int left = rd8(m, obj + 0x68u) != 0u;       /* 0x0DA42E-0x0DA432 */
    uint8_t wall = left ? 8u : 4u;
    if (rd8(m, obj + 1u) & wall) {              /* 0x0DA434-0x0DA43A / 0x0DA490-0x0DA496 */
        uint32_t x = rd32(m, obj + 6u);
        wr32(m, obj + 6u, left ? x + r->d[5] : x - r->d[5]); /* 0x0DA43C / 0x0DA498 */
        wr8(m, obj + 0x68u, rd8(m, obj + 0x68u) ^ 1u); /* 0x0DA440 / 0x0DA49C */
        wr8(m, obj + 0x6Cu, (uint8_t)(rd8(m, obj + 0x6Cu) + 1u)); /* 0x0DA446 / 0x0DA4A2 */
    } else if ((int16_t)y > 0x38) {             /* 0x0DA44C-0x0DA452 / 0x0DA4A8-0x0DA4AE */
        uint16_t col = (uint16_t)((rd16(m, obj + 6u) >> 3) - 2u); /* 0x0DA454-0x0DA45A / 0x0DA4B0-0x0DA4B6 */
        r->d[1] = set_word(r->d[1], col);
        for (int offset = 4; offset >= 0; --offset) { /* 0x0DA45C, 0x0DA48A / 0x0DA4B8, 0x0DA4E4 */
            r->d[2] = set_word(r->d[2], (uint16_t)offset);
            uint16_t row = (uint16_t)((rd16(m, obj + 0xAu) >> 3) - offset - 2);
            r->d[0] = set_word(r->d[0], row);   /* 0x0DA462-0x0DA46A / 0x0DA4BE-0x0DA4C6 */
            uint16_t tile = map_tile(m, r, col, row, left ? 0x000DA4D8u : 0x000DA47Cu);
            r->d[0] = set_word(r->d[0], tile);
            if (tile == 0u) {                   /* 0x0DA484-0x0DA486 / 0x0DA4E0-0x0DA4E2 */
                wr8(m, obj + 0x66u, 1u);       /* 0x0DA4EA */
                goto done;                    /* 0x0DA4F0 */
            }
        }
        r->d[2] = set_word(r->d[2], 0xFFFFu);  /* 0x0DA48A / 0x0DA4E4 */
    }

done:
    r->a[7] += 4u;                             /* 0x0DA44A / 0x0DA48E / 0x0DA4A6 / 0x0DA4E8 / 0x0DA4F0 */
    return 0;
}
