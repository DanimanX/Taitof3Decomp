/* ROM 0x0D5BD2: steer the enemy relative to its target, advance motion,
 * and run the jump and ranged attack logic. */
#include "bb_auto.h"

/* ROM 0x01C1A6: start the enemy's jump in the requested direction. */
static int start_jump(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t enemy = rd32(m, sp + 10u);        /* 0x01C1AA */
    uint32_t saved_d0 = r->d[0], saved_a6 = r->a[6];

    push_movem(m, r, 0x4001u);                /* 0x01C1A6 */
    r->a[6] = enemy;
    wr8(m, enemy + 1u, (uint8_t)(rd8(m, enemy + 1u) | 0x20u)); /* 0x01C1AE */
    wr32(m, enemy + 0x40u, rd32(m, sp + 4u)); /* 0x01C1B4 */
    push_long(m, r, enemy);                     /* 0x01C1BA */
    push_word(m, r, 2u);                       /* 0x01C1BC */
    push_long(m, r, 0x01C1C4u);                /* 0x01C1C0 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x01C1C4 */
    wr16(m, enemy + 0x48u, rd16(m, enemy + 0xAu)); /* 0x01C1C8 */
    uint8_t direction = (uint8_t)rd16(m, sp + 8u); /* 0x01C1CE */
    wr8(m, enemy + 0x52u, direction);          /* 0x01C1D2 */
    wr8(m, enemy + 0x53u, direction);          /* 0x01C1D6 */
    wr16(m, enemy + 0x56u, 0u);                /* 0x01C1DA */
    r->d[0] = saved_d0;                        /* 0x01C1E0 */
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                         /* 0x01C1E4 */
    return 0;
}

/* ROM 0x01C16C: select the vertical velocity and set the enemy's jump mode. */
static int jump_direction(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1], saved_a6 = r->a[6];

    push_movem(m, r, 0x4003u);                  /* 0x01C16C */
    uint32_t enemy = rd32(m, sp + 6u);         /* 0x01C170 */
    uint16_t direction = rd16(m, sp + 4u);    /* 0x01C174 */
    int32_t speed = (int16_t)rd16(m, enemy + 0x4Cu); /* 0x01C178 */
    r->a[6] = enemy;
    r->d[0] = set_word(r->d[0], direction);
    r->d[1] = rd32(m, 0x01BDACu + (uint32_t)(speed * 4)); /* 0x01C17C */
    push_long(m, r, enemy);                     /* 0x01C184 */
    push_word(m, r, direction);                 /* 0x01C186 */
    push_long(m, r, r->d[1]);                   /* 0x01C188 */
    push_long(m, r, 0x01C18Eu);                 /* 0x01C18A */
    if (start_jump(m, r) < 0)
        return -1;
    r->a[7] += 10u;                            /* 0x01C18E */
    push_long(m, r, enemy);                     /* 0x01C192 */
    push_word(m, r, 2u);                       /* 0x01C194 */
    push_long(m, r, 0x01C19Cu);                 /* 0x01C198 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x01C19C */
    r->d[0] = saved_d0;                        /* 0x01C1A0 */
    r->d[1] = saved_d1;
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                         /* 0x01C1A4 */
    return 0;
}

/* ROM 0x0D5FC2: perform a pending jump using the enemy's facing direction. */
static int jump_if_pending(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 0x70u) != 0u) {         /* 0x0D5FC2-0x0D5FC6 */
        push_long(m, r, enemy);                  /* 0x0D5FC8 */
        push_word(m, r, rd8(m, enemy + 0x68u) != 0u ? 0xFFFFu : 1u); /* 0x0D5FCA-0x0D5FD6 */
        push_long(m, r, 0x0D5FE0u);             /* 0x0D5FDA */
        if (jump_direction(m, r) < 0)
            return -1;
        r->a[7] += 6u;                         /* 0x0D5FE0 */
        wr8(m, enemy + 0x70u, 0u);             /* 0x0D5FE4 */
    }
    r->a[7] += 4u;                             /* 0x0D5FE8 */
    return 0;
}

/* ROM 0x0D5F32: reload the shot timer and start firing if the target is in range. */
static void prepare_shot(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], target = r->a[0];

    if (rd8(m, enemy + 0x6Du) == 0u) {          /* 0x0D5F32-0x0D5F36 */
        uint16_t time = (uint16_t)(rd16(m, enemy + 0x62u) - 1u); /* 0x0D5F38 */
        wr16(m, enemy + 0x62u, time);
        if (time & 0x8000u) {                  /* 0x0D5F3C */
            uint16_t base = rd16(m, enemy + 0x78u); /* 0x0D5F3E-0x0D5F42 */
            uint16_t reload = (uint16_t)((base << 1) + (base >> 1)); /* 0x0D5F44-0x0D5F48 */
            wr16(m, enemy + 0x62u, reload);    /* 0x0D5F4A */
            uint16_t dy = (uint16_t)(rd16(m, enemy + 0xAu) - rd16(m, target + 0xAu)); /* 0x0D5F4E-0x0D5F52 */
            if (dy & 0x8000u) dy = (uint16_t)(0u - dy); /* 0x0D5F56-0x0D5F58 */
            uint16_t dx = (uint16_t)(rd16(m, enemy + 6u) - rd16(m, target + 6u)); /* 0x0D5F5A-0x0D5F5E */
            if (dx & 0x8000u) dx = (uint16_t)(0u - dx); /* 0x0D5F62-0x0D5F64 */
            r->d[0] = set_word(r->d[0], dy);
            r->d[1] = set_word(r->d[1], dx);
            if ((int16_t)dy <= 0x80 && (dy != 0u || (int16_t)dx >= 0x40) && /* 0x0D5F66-0x0D5F74 */
                !(rd8(m, enemy + 2u) & 0x80u)) { /* 0x0D5F76-0x0D5F7C */
                wr8(m, enemy + 0x6Du, 1u);     /* 0x0D5F7E */
                wr32(m, enemy + 0x2Au, 0x0D59C8u); /* 0x0D5F84 */
                wr16(m, enemy + 0x2Eu, 0u);    /* 0x0D5F8C */
            }
        }
    }
    r->a[7] += 4u;                             /* 0x0D5F90 */
}

/* ROM 0x042694: dispatch the shot's effect (ID 0x45, zero extra arguments). */
static int spawn_shot_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t id = rd16(m, sp + 4u);            /* 0x04269C */
    uint32_t table = 0x0426DEu + (uint32_t)id * 8u; /* 0x0426A0 */
    uint32_t parent = rd32(m, sp + 6u);        /* 0x042698 */

    push_movem(m, r, 0x471Fu);                 /* 0x042694 */
    uint32_t saved = r->a[7];
    r->a[6] = parent;
    r->d[0] = set_word(r->d[0], id);
    r->a[1] = rd32(m, table);                 /* 0x0426A4 */
    r->a[0] = table + 4u;
    r->d[1] = rd32(m, sp + 0xEu);             /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 0xAu);             /* 0x0426AA */
    r->a[2] = sp + 0x14u;                     /* 0x0426AE, 0x0426B6 */
    r->d[4] = set_word(r->d[4], 0x12u);       /* 0x0426B2 */
    r->d[3] = set_word(r->d[3], 0xFFFFu);     /* 0x0426B6-0x0426BA: zero extra args */
    push_long(m, r, parent);                    /* 0x0426C8 */
    push_long(m, r, r->a[1]);                  /* 0x0426CA */
    push_long(m, r, r->d[1]);                  /* 0x0426CC */
    push_long(m, r, r->d[2]);                  /* 0x0426CE */
    push_word(m, r, id);                       /* 0x0426D0 */
    push_long(m, r, 0x0426D6u);                /* 0x0426D2 */
    if (Bb_0C684A(m, r) < 0)
        return -1;
    r->a[7] += 0x12u;                         /* 0x0426D6 */
    for (unsigned i = 0; i < 5u; i++)
        r->d[i] = rd32(m, saved + i * 4u);     /* 0x0426D8 */
    r->a[0] = rd32(m, saved + 20u);
    r->a[1] = rd32(m, saved + 24u);
    r->a[2] = rd32(m, saved + 28u);
    r->a[6] = rd32(m, saved + 32u);
    r->a[7] = sp + 4u;                         /* 0x0426DC */
    return 0;
}

/* ROM 0x0D5F92: spawn the shot once its animation signals completion. */
static int finish_shot(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 0x6Du) != 0u &&         /* 0x0D5F92-0x0D5F96 */
        (rd8(m, enemy + 2u) & 0x80u)) {        /* 0x0D5F98-0x0D5F9E */
        wr8(m, enemy + 0x6Du, 0u);             /* 0x0D5FA0 */
        push_word(m, r, 0u);                   /* 0x0D5FA4 */
        push_long(m, r, rd32(m, enemy + 6u));  /* 0x0D5FA8 */
        push_long(m, r, rd32(m, enemy + 0xAu)); /* 0x0D5FAC */
        push_long(m, r, enemy);                  /* 0x0D5FB0 */
        push_word(m, r, 0x45u);                  /* 0x0D5FB2 */
        push_long(m, r, 0x0D5FBCu);              /* 0x0D5FB6 */
        if (spawn_shot_effect(m, r) < 0)
            return -1;
        r->a[7] += 0x10u;                      /* 0x0D5FBC */
    }
    r->a[7] += 4u;                             /* 0x0D5FC0 */
    return 0;
}

/* ROM 0x0D5C0C: process a pending jump, then the shot timer and animation. */
static int process_movement_tail(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0D5C10u);                /* 0x0D5C0C */
    if (jump_if_pending(m, r) < 0)
        return -1;
    push_long(m, r, 0x0D5C14u);                /* 0x0D5C10 */
    prepare_shot(m, r);
    push_long(m, r, 0x0D5C18u);                /* 0x0D5C14 */
    if (finish_shot(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0D5C18 */
    return 0;
}

/* ROM 0x0D5EAC: hold the current height while changing the enemy's handler. */
static int schedule_movement(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 0x66u) == 0u)           /* 0x0D5EAC-0x0D5EB0, 0x0D5EE6 */
        return process_movement_tail(m, r);
    wr16(m, enemy + 0x64u, rd16(m, enemy + 0xAu)); /* 0x0D5EB2-0x0D5EB8 */
    wr32(m, r->a[4], 0x0D5EF2u);               /* 0x0D5EEA */
    r->a[7] += 4u;                             /* 0x0D5EF0 */
    return 0;
}

/* ROM 0x0D5C52: classify the target's height and update the turn timer. */
static void update_target(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    r->a[0] = rd32(m, enemy + 0x7Cu);         /* 0x0D5C52 */
    uint16_t dy = (uint16_t)(rd16(m, r->a[0] + 0xAu) - rd16(m, enemy + 0xAu)); /* 0x0D5C56-0x0D5C5A */
    r->d[0] = set_word(r->d[0], dy);
    if (dy == 0u) {                          /* 0x0D5C5E */
        wr8(m, enemy + 0x6Cu, 0u);            /* 0x0D5C60 */
        wr8(m, enemy + 0x66u, 0u);            /* 0x0D5C64 */
        wr8(m, enemy + 0x6Fu, 2u);            /* 0x0D5C68-0x0D5C6E */
    } else if (dy & 0x8000u) {                /* 0x0D5C70-0x0D5C72 */
        wr8(m, enemy + 0x6Fu, 0u);            /* 0x0D5C74-0x0D5C78 */
    } else {
        wr8(m, enemy + 0x66u, 0u);            /* 0x0D5C7A */
        wr8(m, enemy + 0x6Fu, 1u);            /* 0x0D5C7E */
    }
    uint16_t time = (uint16_t)(rd16(m, enemy + 0x60u) - 1u); /* 0x0D5C84 */
    wr16(m, enemy + 0x60u, time);
    if (time & 0x8000u) {                     /* 0x0D5C88 */
        time = rd16(m, enemy + 0x7Au);        /* 0x0D5C8A */
        r->d[1] = set_word(r->d[1], time);
        wr16(m, enemy + 0x60u, time);         /* 0x0D5C8E */
        wr8(m, enemy + 0x66u, 0u);            /* 0x0D5C92 */
        wr8(m, enemy + 0x69u, (uint8_t)(rd8(m, enemy + 0x69u) ^ 1u)); /* 0x0D5C96 */
    }
    r->a[7] += 4u;                            /* 0x0D5C9C */
}

/* ROM 0x0D5C26: load horizontal speed from the enemy's movement index. */
static void load_speed(const f3mem_t *m, f3regs_t *r)
{
    uint16_t speed = rd16(m, r->a[6] + 0x4Cu); /* 0x0D5C26 */
    r->d[0] = set_word(r->d[0], speed);
    r->d[5] = rd32(m, 0x01BCE0u + (uint32_t)((int16_t)speed * 4)); /* 0x0D5C2A */
    r->a[7] += 4u;                            /* 0x0D5C32 */
}

/* ROM 0x0D5C34: move horizontally and reflect the facing bit in the sprite. */
static void walk(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint32_t x = rd32(m, enemy + 6u);

    if (rd8(m, enemy + 0x68u) == 0u) {         /* 0x0D5C34-0x0D5C38 */
        wr32(m, enemy + 6u, x + r->d[5]);      /* 0x0D5C3A */
        wr8(m, enemy + 3u, (uint8_t)(rd8(m, enemy + 3u) & ~1u)); /* 0x0D5C3E-0x0D5C44 */
    } else {
        wr32(m, enemy + 6u, x - r->d[5]);      /* 0x0D5C46 */
        wr8(m, enemy + 3u, (uint8_t)(rd8(m, enemy + 3u) | 1u)); /* 0x0D5C4A-0x0D5C50 */
    }
    r->a[7] += 4u;
}

/* ROM 0x002160: return the cell at the supplied row and column. */
static void tile_at(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], map = rd32(m, sp + 4u); /* 0x002160-0x002164 */
    uint16_t row = rd16(m, sp + 0xAu), col = rd16(m, sp + 0xCu); /* 0x002168-0x002170 */
    int32_t offset = (int16_t)(uint16_t)(row * 36u + col);
    uint8_t tile = rd8(m, map + (uint32_t)offset); /* 0x002174-0x002178 */

    push_movem(m, r, 0x0101u);                 /* 0x002160 movem.l d0/a0,-(a7) */
    wr16(m, sp + 8u, tile);                    /* 0x00217C */
    r->a[7] = sp + 4u;                         /* 0x002180-0x002184 */
}

static uint16_t sample_tile(const f3mem_t *m, f3regs_t *r, uint16_t row, uint16_t col, uint32_t ret)
{
    push_word(m, r, col);                      /* 0x0D5D02, 0x0D5D62, 0x0D5E0E, 0x0D5E76 */
    r->d[0] = set_word(r->d[0], row);          /* 0x0D5D04-0x0D5D0A, 0x0D5D64-0x0D5D6A, 0x0D5E10-0x0D5E18, 0x0D5E78-0x0D5E80 */
    push_word(m, r, row);                      /* 0x0D5D0C, 0x0D5D6C, 0x0D5E1A, 0x0D5E82 */
    push_word(m, r, 0u);                       /* 0x0D5D0E, 0x0D5D6E, 0x0D5E1C, 0x0D5E84 */
    push_long(m, r, r->a[5] - 0xAD8u);        /* 0x0D5D12, 0x0D5D72, 0x0D5E20, 0x0D5E88 */
    push_long(m, r, ret);                     /* 0x0D5D16, 0x0D5D76, 0x0D5E24, 0x0D5E8C */
    tile_at(m, r);
    uint16_t tile = rd16(m, r->a[7] + 4u);    /* 0x0D5D1C, 0x0D5D7C, 0x0D5E2A, 0x0D5E92 */
    r->d[0] = set_word(r->d[0], tile);
    r->a[7] += 10u;                            /* 0x0D5D20, 0x0D5D80, 0x0D5E2E, 0x0D5E96 */
    return tile;
}

static void turn_at_wall(const f3mem_t *m, uint32_t enemy)
{
    wr8(m, enemy + 0x68u, (uint8_t)(rd8(m, enemy + 0x68u) ^ 1u)); /* 0x0D5CAA, 0x0D5CC2, 0x0D5CE6, 0x0D5D48, 0x0D5DE0, 0x0D5E4A */
    wr8(m, enemy + 0x6Cu, (uint8_t)(rd8(m, enemy + 0x6Cu) + 1u)); /* 0x0D5CB0, 0x0D5CC8, 0x0D5CEC, 0x0D5D4E, 0x0D5DE6, 0x0D5E50 */
}

/* 0x0D5C9E: handle horizontal obstacles when the target is below. */
static void react_below(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint8_t flags = rd8(m, enemy + 1u);
    uint32_t x = rd32(m, enemy + 6u);

    if (flags & 4u) {                        /* 0x0D5C9E-0x0D5CA4 */
        wr32(m, enemy + 6u, x - r->d[5]);    /* 0x0D5CA6 */
        turn_at_wall(m, enemy);               /* 0x0D5CAA-0x0D5CB4 */
    } else if (flags & 8u) {                 /* 0x0D5CB6-0x0D5CBC */
        wr32(m, enemy + 6u, x + r->d[5]);    /* 0x0D5CBE */
        turn_at_wall(m, enemy);               /* 0x0D5CC2-0x0D5CCC */
    }
}

/* ROM 0x0D5CCE: turn at walls and decide whether to jump toward the target.
 * The same-height table entry at 0x0D5CD6 enters after the search-mode test. */
static void react_to_obstacle(const f3mem_t *m, f3regs_t *r, int same_height)
{
    uint32_t enemy = r->a[6];
    int left = rd8(m, enemy + 0x68u) != 0u;
    int wall = (rd8(m, enemy + 1u) & (left ? 8u : 4u)) != 0u;
    uint16_t y = rd16(m, enemy + 0xAu);
    uint16_t x = rd16(m, enemy + 6u);

    if (same_height || rd8(m, enemy + 0x69u) == 0u) { /* 0x0D5CCE-0x0D5CDA */
        if (wall) {                          /* 0x0D5CDE-0x0D5CE4, 0x0D5D40-0x0D5D46 */
            turn_at_wall(m, enemy);           /* 0x0D5CE6-0x0D5CF0, 0x0D5D48-0x0D5D52 */
            return;
        }
        uint8_t delay = rd8(m, enemy + 0x6Eu); /* 0x0D5CF2-0x0D5CF6, 0x0D5D54-0x0D5D58 */
        if (delay != 0u) {
            wr8(m, enemy + 0x6Eu, (uint8_t)(delay - 1u)); /* 0x0D5DA0-0x0D5DA4 */
            return;
        }
        uint16_t col = (uint16_t)((x >> 3) - 2u); /* 0x0D5CFA-0x0D5D00, 0x0D5D5A-0x0D5D60 */
        uint16_t row = (uint16_t)((y >> 3) - 1u); /* 0x0D5D04-0x0D5D0A, 0x0D5D64-0x0D5D6A */
        uint16_t tile = sample_tile(m, r, row, col, left ? 0x0D5D7Cu : 0x0D5D1Cu);
        if (tile != 0u || !(rd8(m, enemy + 2u) & 2u)) { /* 0x0D5D24-0x0D5D30, 0x0D5D84-0x0D5D90 */
            wr8(m, enemy + 0x70u, 1u);        /* 0x0D5D32, 0x0D5D92 */
            wr8(m, enemy + 0x6Eu, 0xAu);      /* 0x0D5D38-0x0D5D3E, 0x0D5D98-0x0D5D9E */
        }
        return;
    }

    if (rd8(m, enemy + 0x66u) == 1u) {         /* 0x0D5DA6-0x0D5DAC */
        uint16_t saved_y = rd16(m, enemy + 0x64u); /* 0x0D5DAE */
        r->d[0] = set_word(r->d[0], saved_y);
        if ((int16_t)saved_y <= (int16_t)y) { /* 0x0D5DB2-0x0D5DB6 */
            uint16_t time = rd16(m, enemy + 0x7Au) >> 1; /* 0x0D5DBE-0x0D5DC2 */
            wr8(m, enemy + 0x66u, 2u);         /* 0x0D5DB8 */
            r->d[0] = set_word(r->d[0], time);
            wr16(m, enemy + 0x74u, time);      /* 0x0D5DC4-0x0D5DC8 */
            return;
        }
        wr8(m, enemy + 0x66u, 0u);            /* 0x0D5DCA */
    }
    if (wall) {                              /* 0x0D5DCE-0x0D5DDA, 0x0D5E3E-0x0D5E44 */
        uint32_t pos = rd32(m, enemy + 6u);
        wr32(m, enemy + 6u, left ? pos + r->d[5] : pos - r->d[5]); /* 0x0D5DDC, 0x0D5E46 */
        turn_at_wall(m, enemy);               /* 0x0D5DE0-0x0D5DEA, 0x0D5E4A-0x0D5E54 */
        return;
    }
    uint16_t delay = rd16(m, enemy + 0x74u);   /* 0x0D5DEC-0x0D5DF0, 0x0D5E56-0x0D5E5A */
    if (!(delay & 0x8000u)) {
        wr16(m, enemy + 0x74u, (uint16_t)(delay - 1u)); /* 0x0D5DF2-0x0D5DF6, 0x0D5E5C-0x0D5E60 */
        return;
    }
    if ((int16_t)y <= 0x38)                  /* 0x0D5DF8-0x0D5DFE, 0x0D5E62-0x0D5E68 */
        return;

    uint16_t col = left ? (uint16_t)((x >> 3) - 2u) : (uint16_t)((uint16_t)(x - 0x10u) >> 3); /* 0x0D5E00-0x0D5E08, 0x0D5E6A-0x0D5E70 */
    r->d[1] = set_word(r->d[1], col);
    for (int delta = 4; delta >= 0; --delta) { /* 0x0D5E0A, 0x0D5E38, 0x0D5E72, 0x0D5E9E */
        uint16_t row = (uint16_t)((y >> 3) - delta - 2u); /* 0x0D5E10-0x0D5E18, 0x0D5E78-0x0D5E80 */
        r->d[2] = set_word(r->d[2], (uint16_t)delta);
        if (sample_tile(m, r, row, col, left ? 0x0D5E92u : 0x0D5E2Au) == 0u) { /* 0x0D5E32-0x0D5E34, 0x0D5E9A-0x0D5E9C */
            wr8(m, enemy + 0x66u, 1u);         /* 0x0D5EA4-0x0D5EAA */
            return;
        }
    }
    r->d[2] = set_word(r->d[2], 0xFFFFu);     /* 0x0D5E3C, 0x0D5EA2 */
}

/* ROM 0x0D5FEA: enter state 3 after the enemy reaches 30 turns. */
static void check_turn_count(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 0x66u) == 0u &&        /* 0x0D5FEA-0x0D5FEE */
        rd8(m, enemy + 0x6Cu) == 0x1Eu) {    /* 0x0D5FF0-0x0D5FF6 */
        wr8(m, enemy + 0x6Cu, 0u);            /* 0x0D5FF8 */
        wr8(m, enemy + 0x66u, 3u);            /* 0x0D5FFC */
    }
    r->a[7] += 4u;                            /* 0x0D6002 */
}

int Bb_0D5BD2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    wr8(m, enemy + 2u, (uint8_t)(rd8(m, enemy + 2u) & ~0x18u)); /* 0x0D5BD2-0x0D5BD8 */
    if (rd8(m, enemy + 0x6Du) != 0u) {        /* 0x0D5BDE-0x0D5BE2 */
        push_long(m, r, 0x0D5C14u);           /* 0x0D5C10 */
        prepare_shot(m, r);
        push_long(m, r, 0x0D5C18u);           /* 0x0D5C14 */
        if (finish_shot(m, r) < 0)
            return -1;
        r->a[7] += 4u;                        /* 0x0D5C18 */
        return 0;
    }

    push_long(m, r, 0x0D5BE8u);                /* 0x0D5BE4 */
    update_target(m, r);
    push_long(m, r, 0x0D5BECu);                /* 0x0D5BE8 */
    load_speed(m, r);
    r->d[0] = rd8(m, enemy + 0x6Fu);           /* 0x0D5BEC-0x0D5BEE */
    uint32_t target = rd32(m, 0x0D5C1Au + r->d[0] * 4u); /* 0x0D5BF2 */
    push_long(m, r, 0x0D5BF8u);
    switch (target) {
    case 0x0D5C9Eu:
        react_below(m, r);
        break;
    case 0x0D5CCEu:
    case 0x0D5CD6u:
        react_to_obstacle(m, r, target == 0x0D5CD6u);
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                             /* 0x0D5CCC or return from 0x0D5CCE */
    push_long(m, r, 0x0D5BFEu);                /* 0x0D5BFA */
    walk(m, r);
    wr32(m, r->a[4], 0x0D5BD2u);               /* 0x0D5BFE */
    push_long(m, r, 0x0D5C08u);                /* 0x0D5C04 */
    check_turn_count(m, r);
    return schedule_movement(m, r);           /* 0x0D5C08 */
}
