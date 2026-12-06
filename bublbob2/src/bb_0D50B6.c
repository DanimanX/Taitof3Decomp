/* ROM 0x0D50B6: update enemy movement, wall checks and turning state.
 * Fix: the missing bsr return-address pushes (0x0D50DE dispatcher, 0x0D50EE after 0x0D5448 and 0x0D50F2 before 0x0D5466).
 * Fixed (stack compare): missing bsr return addresses 0x0D50DE (dispatch), 0x0D50EE (0x0D5448) and 0x0D50F2 (0x0D5466)
 */
#include "bb_auto.h"

static int set_airborne(const f3mem_t *m, f3regs_t *r, uint32_t enemy, uint32_t return_pc)
{
    r->a[7] -= 6u;                                       /* 0x01C1BA–0x01C1BC / 0x01C192–0x01C194 */
    wr16(m, r->a[7], 2u);
    wr32(m, r->a[7] + 2u, enemy);
    push_long(m, r, return_pc);                         /* 0x01C1C0 / 0x01C198 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                       /* 0x01C1C4 / 0x01C19C */
    return 0;
}

/* ROM 0x01C1A6: begin airborne motion with the supplied speed and direction. */
static int begin_fall(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_d0 = r->d[0], saved_a6 = r->a[6];

    r->a[7] -= 8u;                                       /* 0x01C1A6 */
    wr32(m, sp - 8u, saved_d0);
    wr32(m, sp - 4u, saved_a6);
    uint32_t enemy = rd32(m, sp + 10u);                   /* 0x01C1AA */
    r->a[6] = enemy;
    wr8(m, enemy + 1u, rd8(m, enemy + 1u) | 0x20u);       /* 0x01C1AE */
    wr32(m, enemy + 0x40u, rd32(m, sp + 4u));             /* 0x01C1B4 */
    if (set_airborne(m, r, enemy, 0x01C1C4u) < 0)
        return -1;
    wr16(m, enemy + 0x48u, rd16(m, enemy + 0x0Au));       /* 0x01C1C8 */
    uint8_t direction = (uint8_t)rd16(m, sp + 8u);        /* 0x01C1CE */
    wr8(m, enemy + 0x52u, direction);                     /* 0x01C1D2 */
    wr8(m, enemy + 0x53u, direction);                     /* 0x01C1D6 */
    wr16(m, enemy + 0x56u, 0u);                           /* 0x01C1DA */
    r->d[0] = saved_d0;                                   /* 0x01C1E0 */
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                                    /* 0x01C1E4 */
    return 0;
}

/* ROM 0x01C16C: select the falling speed by the enemy's speed class. */
static int start_fall(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_d0 = r->d[0], saved_d1 = r->d[1], saved_a6 = r->a[6];

    r->a[7] -= 12u;                                      /* 0x01C16C */
    wr32(m, sp - 12u, saved_d0);
    wr32(m, sp - 8u, saved_d1);
    wr32(m, sp - 4u, saved_a6);
    uint32_t enemy = rd32(m, sp + 6u);                   /* 0x01C170 */
    r->a[6] = enemy;
    uint16_t direction = rd16(m, sp + 4u);               /* 0x01C174 */
    r->d[0] = (saved_d0 & 0xFFFF0000u) | direction;
    int16_t speed_class = (int16_t)rd16(m, enemy + 0x4Cu); /* 0x01C178 */
    r->d[1] = rd32(m, 0x01BDACu + (uint32_t)(int32_t)speed_class * 4u); /* 0x01C17C */
    r->a[7] -= 10u;                                      /* 0x01C184–0x01C188 */
    wr32(m, r->a[7], r->d[1]);
    wr16(m, r->a[7] + 4u, direction);
    wr32(m, r->a[7] + 6u, enemy);
    push_long(m, r, 0x01C18Eu);                          /* 0x01C18A */
    if (begin_fall(m, r) < 0)
        return -1;
    r->a[7] += 10u;                                      /* 0x01C18E */
    if (set_airborne(m, r, enemy, 0x01C19Cu) < 0)
        return -1;
    r->d[0] = saved_d0;                                  /* 0x01C1A0 */
    r->d[1] = saved_d1;
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                                   /* 0x01C1A4 */
    return 0;
}

/* ROM 0x0D5420: start a pending fall in the current horizontal direction. */
static int process_fall(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 0x6Cu) != 0u) {                   /* 0x0D5420–0x0D5424 */
        r->a[7] -= 6u;                                   /* 0x0D5426–0x0D5434 */
        wr32(m, r->a[7] + 2u, enemy);
        wr16(m, r->a[7], rd8(m, enemy + 0x66u) ? 0xFFFFu : 1u);
        push_long(m, r, 0x0D543Eu);                      /* 0x0D5438 */
        if (start_fall(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                   /* 0x0D543E */
        wr8(m, enemy + 0x6Cu, 0u);                        /* 0x0D5442 */
    }
    r->a[7] += 4u;                                       /* 0x0D5446 */
    return 0;
}

/* ROM 0x0D50F6: process the pending fall and return to the caller. */
static int finish_movement(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0D50FAu);                          /* 0x0D50F6 */
    if (process_fall(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                       /* 0x0D50FA */
    return 0;
}

/* ROM 0x0D538C: process a pending fall or schedule the stationary turn. */
static int schedule_turn(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 0x64u) == 0u)                     /* 0x0D538C–0x0D5390 */
        return finish_movement(m, r);                   /* 0x0D53D2 */
    wr16(m, enemy + 0x62u, rd16(m, enemy + 0x0Au));       /* 0x0D5392 */
    wr32(m, r->a[4], 0x0D53DEu);                         /* 0x0D5398 / 0x0D53D6 */
    r->a[7] += 4u;                                       /* 0x0D53DC */
    return 0;
}

/* ROM 0x002160: read a cell from the 36-column collision map. */
static uint8_t map_cell(const f3mem_t *m, const f3regs_t *r, uint16_t row, uint16_t column)
{
    uint16_t index = (uint16_t)(row * 36u + column);       /* 0x002160–0x002170 */
    return rd8(m, r->a[5] - 0xAD8u + (uint32_t)(int32_t)(int16_t)index); /* 0x002174–0x002184 */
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
    uint8_t tile = map_cell(m, r, row, column);          /* 0x0D51F0–0x0D5202 / 0x0D5250–0x0D5262 */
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
        uint8_t tile = map_cell(m, r, row, column);      /* 0x0D52FC–0x0D530E / 0x0D5364–0x0D5376 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | tile;
        if (tile == 0u) {                                /* 0x0D5312–0x0D5314 / 0x0D537A–0x0D537C */
            wr8(m, enemy + 0x64u, 1u);                   /* 0x0D5384–0x0D538A */
            return;
        }
    }
    r->d[2] |= 0xFFFFu;                                  /* 0x0D5318–0x0D531C / 0x0D537E–0x0D5382 */
}

/* ROM 0x0D51B0: turn at walls and scan the collision map above or below. */
static int pursue_target(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 0x67u) != 0u)                    /* 0x0D51B0–0x0D51B4 */
        check_overhead(m, r, enemy);
    else
        follow_ledge(m, r, enemy);
    r->a[7] += 4u;                                       /* branch RTS */
    return 0;
}

/* ROM 0x0D5108: read the horizontal movement speed by speed class. */
static int fetch_speed(const f3mem_t *m, f3regs_t *r)
{
    uint16_t speed_class = rd16(m, r->a[6] + 0x4Cu);      /* 0x0D5108 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | speed_class;
    r->d[5] = rd32(m, 0x01BCE0u + (uint32_t)(int32_t)(int16_t)speed_class * 4u); /* 0x0D510C */
    r->a[7] += 4u;                                       /* 0x0D5114 */
    return 0;
}

/* ROM 0x0D5116: move horizontally by D5 and update the facing bit. */
static int move_horizontally(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], x = rd32(m, enemy + 6u);
    uint8_t facing = rd8(m, enemy + 3u);

    if (rd8(m, enemy + 0x66u) == 0u) {                   /* 0x0D5116–0x0D511A */
        wr32(m, enemy + 6u, x + r->d[5]);                /* 0x0D511C */
        wr8(m, enemy + 3u, facing & 0xFEu);              /* 0x0D5120 */
    } else {
        wr32(m, enemy + 6u, x - r->d[5]);                /* 0x0D5128 */
        wr8(m, enemy + 3u, facing | 1u);                  /* 0x0D512C */
    }
    r->a[7] += 4u;                                       /* 0x0D5126 / 0x0D5132 */
    return 0;
}

/* ROM 0x0D5134: classify the target's relative height and tick the movement timer. */
static int classify_height(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    r->a[0] = rd32(m, enemy + 0x7Cu);                    /* 0x0D5134 */
    uint16_t height = (uint16_t)(rd16(m, r->a[0] + 0x0Au) - rd16(m, enemy + 0x0Au)); /* 0x0D5138–0x0D513C */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | height;
    if (height == 0u) {                                  /* 0x0D5140 */
        wr8(m, enemy + 0x6Au, 0u);                       /* 0x0D5142 */
        wr8(m, enemy + 0x64u, 0u);                       /* 0x0D5146 */
        wr8(m, enemy + 0x6Du, 2u);                       /* 0x0D514A / 0x0D5150 */
    } else if (height & 0x8000u) {                       /* 0x0D5152–0x0D5154 */
        wr8(m, enemy + 0x6Du, 0u);                       /* 0x0D5156 / 0x0D515A */
    } else {
        wr8(m, enemy + 0x64u, 0u);                       /* 0x0D515C */
        wr8(m, enemy + 0x6Du, 1u);                       /* 0x0D5160 */
    }

    uint16_t timer = (uint16_t)(rd16(m, enemy + 0x60u) - 1u);
    wr16(m, enemy + 0x60u, timer);                       /* 0x0D5166 */
    if (timer & 0x8000u) {                                /* 0x0D516A */
        timer = rd16(m, enemy + 0x7Au);                   /* 0x0D516C */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | timer;
        wr16(m, enemy + 0x60u, timer);                   /* 0x0D5170 */
        wr8(m, enemy + 0x64u, 0u);                       /* 0x0D5174 */
        wr8(m, enemy + 0x67u, rd8(m, enemy + 0x67u) ^ 1u); /* 0x0D5178 */
    }
    r->a[7] += 4u;                                       /* 0x0D517E */
    return 0;
}

static void turn_at_wall(const f3mem_t *m, f3regs_t *r, uint32_t enemy)
{
    uint8_t walls = rd8(m, enemy + 1u);
    uint32_t x = rd32(m, enemy + 6u);
    if (walls & 4u)                                      /* 0x0D5180–0x0D5186 */
        wr32(m, enemy + 6u, x - r->d[5]);                /* 0x0D5188 */
    else if (walls & 8u)                                 /* 0x0D5198–0x0D519E */
        wr32(m, enemy + 6u, x + r->d[5]);                /* 0x0D51A0 */
    else
        return;                                          /* 0x0D51AE */
    wr8(m, enemy + 0x66u, rd8(m, enemy + 0x66u) ^ 1u);  /* 0x0D518C / 0x0D51A4 */
    wr8(m, enemy + 0x6Au, (uint8_t)(rd8(m, enemy + 0x6Au) + 1u)); /* 0x0D5192 / 0x0D51AA */
}                                                        /* 0x0D5196 / 0x0D51AE */

/* ROM 0x0D5448: start a turn after the thirtieth reversal if no turn is pending. */
static void check_reversal_count(const f3mem_t *m, uint32_t enemy)
{
    if (rd8(m, enemy + 0x64u) == 0u && rd8(m, enemy + 0x6Au) == 0x1Eu) { /* 0x0D5448–0x0D5454 */
        wr8(m, enemy + 0x6Au, 0u);                       /* 0x0D5456 */
        wr8(m, enemy + 0x64u, 3u);                       /* 0x0D545A */
    }                                                     /* 0x0D5460 */
}

/* ROM 0x0D5466: track repeated turns and pause horizontal movement when required. */
static void update_turn_pause(const f3mem_t *m, f3regs_t *r, uint32_t enemy)
{
    uint8_t pause = rd8(m, enemy + 0x6Fu);
    if (pause & 2u) {                                    /* 0x0D5466–0x0D546C */
        uint16_t timer = (uint16_t)(rd16(m, enemy + 0x70u) - 1u);
        wr16(m, enemy + 0x70u, timer);                   /* 0x0D54CE */
        if (!(rd8(m, enemy + 2u) & 0x80u))               /* 0x0D54D4–0x0D54DA / 0x0D54EA–0x0D54F0 */
            return;
        if (timer & 0x8000u) {                            /* 0x0D54D2 */
            wr8(m, enemy + 0x64u, 3u);                   /* 0x0D54F2 */
            wr8(m, enemy + 0x6Fu, pause & 0xFCu);        /* 0x0D54F8–0x0D54FE */
        } else {
            wr32(m, enemy + 0x2Au, 0x0D4EE8u);           /* 0x0D54DC */
            wr16(m, enemy + 0x2Eu, 0u);                  /* 0x0D54E4–0x0D54E8 */
        }
        return;                                          /* 0x0D5504 */
    }

    if (pause & 1u) {                                    /* 0x0D546E–0x0D5474 */
        uint16_t timer = (uint16_t)(rd16(m, enemy + 0x70u) - 1u);
        wr16(m, enemy + 0x70u, timer);                   /* 0x0D5496 */
        if (timer & 0x8000u) {                            /* 0x0D549A */
            wr16(m, enemy + 0x70u, 0x1Eu);               /* 0x0D549C */
            wr8(m, enemy + 0x6Fu, pause & 0xFEu);        /* 0x0D54A2–0x0D54A8 */
            return;
        }
    }

    uint8_t direction = rd8(m, enemy + 0x66u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | direction;       /* 0x0D5476 / 0x0D54AA */
    if (direction != rd8(m, enemy + 0x6Eu)) {            /* 0x0D547A–0x0D547E / 0x0D54AE–0x0D54B2 */
        wr8(m, enemy + 0x6Eu, direction);                /* 0x0D5488 / 0x0D54C0 */
        if (pause & 1u) {
            wr8(m, enemy + 0x6Fu, (pause & 0xFEu) | 2u); /* 0x0D54B4–0x0D54BA */
            wr16(m, enemy + 0x70u, 0xB4u);               /* 0x0D54C6–0x0D54CC */
        } else {
            wr16(m, enemy + 0x70u, 0x1Eu);               /* 0x0D5482 */
            wr8(m, enemy + 0x6Fu, pause | 1u);           /* 0x0D548E–0x0D5494 */
        }
    }                                                     /* 0x0D5504 */
}

int Bb_0D50B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    wr8(m, enemy + 2u, rd8(m, enemy + 2u) & 0xE7u);     /* 0x0D50B6–0x0D50BC */
    if (!(rd8(m, enemy + 0x6Fu) & 2u)) {                /* 0x0D50C2–0x0D50C8 */
        push_long(m, r, 0x0D50CEu);                     /* 0x0D50CA */
        classify_height(m, r);
        push_long(m, r, 0x0D50D2u);                     /* 0x0D50CE */
        fetch_speed(m, r);
        r->d[0] = rd8(m, enemy + 0x6Du);                /* 0x0D50D2–0x0D50D4 */
        switch (rd32(m, 0x0D50FCu + r->d[0] * 4u)) {    /* 0x0D50D8–0x0D50DE */
        case 0x0D51B0u:
            push_long(m, r, 0x0D50DEu);
            pursue_target(m, r);
            break;
        case 0x0D5180u:
            push_long(m, r, 0x0D50DEu);                 /* 0x0D50D8 jsr dispatcher */
            turn_at_wall(m, r, enemy);
            r->a[7] += 4u;                              /* target rts */
            break;
        case 0x0D51B8u:
            push_long(m, r, 0x0D50DEu);                 /* 0x0D50D8 jsr dispatcher */
            follow_ledge(m, r, enemy);
            r->a[7] += 4u;                              /* target rts */
            break;
        default:
            return -1;
        }
        push_long(m, r, 0x0D50E4u);                     /* 0x0D50E0 */
        move_horizontally(m, r);
        wr32(m, r->a[4], 0x0D50B6u);                    /* 0x0D50E4 */
        push_long(m, r, 0x0D50EEu);                     /* 0x0D50EA bsr.w $d5448 */
        check_reversal_count(m, enemy);
        r->a[7] += 4u;                                  /* rts */
    }
    push_long(m, r, 0x0D50F2u);                          /* 0x0D50EE bsr.w $d5466 */
    update_turn_pause(m, r, enemy);
    r->a[7] += 4u;                                       /* rts */
    return schedule_turn(m, r);                          /* 0x0D50F2 bra.w $d538c */
}
