/* ROM 0x0C2A76: update the enemy's movement state, attack and next handler. */
#include "bb_auto.h"

/* ROM 0x0C2B08: select the height-relative movement state and refresh its timer. */
static int select_height_state(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    if (rd8(m, enemy + 0x6Cu) != 3u) {                   /* 0x0C2B08-0x0C2B0E */
        r->a[0] = rd32(m, enemy + 0x7Cu);                /* 0x0C2B10 */
        uint16_t dy = rd16(m, r->a[0] + 0xAu) - rd16(m, enemy + 0xAu); /* 0x0C2B14-0x0C2B18 */
        r->d[0] = set_word(r->d[0], dy);
        if (dy == 0u) {                                  /* 0x0C2B1C */
            wr8(m, enemy + 0x6Au, 0u);                   /* 0x0C2B1E */
            wr8(m, enemy + 0x64u, 0u);                   /* 0x0C2B22 */
            wr8(m, enemy + 0x6Cu, 2u);                   /* 0x0C2B26-0x0C2B2C */
        } else if (dy & 0x8000u) {                       /* 0x0C2B2E-0x0C2B30 */
            wr8(m, enemy + 0x6Cu, 0u);                   /* 0x0C2B32-0x0C2B36 */
        } else {
            wr8(m, enemy + 0x64u, 0u);                   /* 0x0C2B38 */
            wr8(m, enemy + 0x6Cu, 1u);                   /* 0x0C2B3C */
        }
    }

    uint16_t timer = rd16(m, enemy + 0x60u) - 1u;         /* 0x0C2B42 */
    wr16(m, enemy + 0x60u, timer);
    if (timer & 0x8000u) {                                /* 0x0C2B46 */
        timer = rd16(m, enemy + 0x7Au);                   /* 0x0C2B48 */
        r->d[1] = set_word(r->d[1], timer);
        wr16(m, enemy + 0x60u, timer);                    /* 0x0C2B4C */
        wr8(m, enemy + 0x64u, 0u);                       /* 0x0C2B50 */
        wr8(m, enemy + 0x67u, rd8(m, enemy + 0x67u) ^ 1u); /* 0x0C2B54 */
    }
    r->a[7] += 4u;                                       /* 0x0C2B5A */
    return 0;
}

/* ROM 0x0C2B5C: periodically enter the attack state when the target is nearby. */
static int check_attack_range(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    if (rd8(m, enemy + 0x6Cu) == 3u)                     /* 0x0C2B5C-0x0C2B62 */
        goto out;
    uint16_t timer = rd16(m, enemy + 0x72u) - 1u;         /* 0x0C2B64 */
    wr16(m, enemy + 0x72u, timer);
    if (!(timer & 0x8000u))                              /* 0x0C2B68 */
        goto out;

    timer = rd16(m, enemy + 0x7Au) >> 1;                  /* 0x0C2B6A-0x0C2B6E */
    r->d[0] = set_word(r->d[0], timer);
    wr16(m, enemy + 0x72u, timer);                        /* 0x0C2B70 */
    uint32_t target = rd32(m, enemy + 0x7Cu);             /* 0x0C2B74 */
    r->a[0] = target;
    uint16_t dy = rd16(m, enemy + 0xAu) - rd16(m, target + 0xAu); /* 0x0C2B78-0x0C2B7C */
    if (dy & 0x8000u) dy = 0u - dy;                      /* 0x0C2B80-0x0C2B82 */
    r->d[0] = set_word(r->d[0], dy);
    if ((int16_t)dy >= 0x30)                             /* 0x0C2B84-0x0C2B88 */
        goto out;

    uint16_t dx = rd16(m, enemy + 6u) - rd16(m, target + 6u); /* 0x0C2B8A-0x0C2B8E */
    uint16_t distance = dx & 0x8000u ? 0u - dx : dx;       /* 0x0C2B92-0x0C2B94 */
    r->d[0] = set_word(r->d[0], distance);
    if ((int16_t)distance > 0x50)                        /* 0x0C2B96-0x0C2B9A */
        goto out;
    wr8(m, enemy + 0x6Cu, 3u);                           /* 0x0C2B9C */
    wr8(m, enemy + 0x6Du, 0u);                           /* 0x0C2BA2 */
    r->d[0] = set_word(r->d[0], dx);                      /* 0x0C2BA6-0x0C2BAA */
    wr8(m, enemy + 0x66u, dx >> 15);                     /* 0x0C2BAE-0x0C2BB8 */

out:
    r->a[7] += 4u;                                       /* 0x0C2BBC */
    return 0;
}

/* ROM 0x0C2BE6: turn at walls and probe the map for a vertical move. */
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

static int patrol(const f3mem_t *m, f3regs_t *r, int check_mode)
{
    uint32_t enemy = r->a[6];
    int alternate = check_mode && rd8(m, enemy + 0x67u) != 0u;          /* 0x0C2BE6-0x0C2BEA */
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

/* ROM 0x0C2AD2: advance the enemy horizontally when its state and tile allow. */
static int move_horizontal(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    if (rd8(m, enemy + 0x6Cu) != 3u &&                     /* 0x0C2AD2-0x0C2AD8 */
        rd16(m, enemy + 4u) != 0x265u &&                   /* 0x0C2ADA-0x0C2AE0 */
        rd16(m, enemy + 4u) != 0x266u) {                   /* 0x0C2AE2-0x0C2AE8 */
        uint32_t x = rd32(m, enemy + 6u);
        uint8_t flags = rd8(m, enemy + 3u);
        if (rd8(m, enemy + 0x66u) == 0u) {                /* 0x0C2AEA-0x0C2AEE */
            wr32(m, enemy + 6u, x + r->d[5]);             /* 0x0C2AF0 */
            wr8(m, enemy + 3u, flags & ~1u);              /* 0x0C2AF4-0x0C2AFA */
        } else {
            wr32(m, enemy + 6u, x - r->d[5]);             /* 0x0C2AFC */
            wr8(m, enemy + 3u, flags | 1u);               /* 0x0C2B00 */
        }
    }
    r->a[7] += 4u;                                        /* 0x0C2B06 */
    return 0;
}

/* ROM 0x0C2E26: consume a pending short jump in the enemy's facing direction. */
/* ROM 0x01C1A6: initialize the vertical movement state. */
static int set_vertical_motion(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_a6 = r->a[6], saved_d0 = r->d[0];
    push_movem(m, r, 0x4001u);                              /* 0x01C1A6 */
    uint32_t enemy = rd32(m, sp + 10u);                      /* 0x01C1AA */
    r->a[6] = enemy;
    wr8(m, enemy + 1u, rd8(m, enemy + 1u) | 0x20u);        /* 0x01C1AE */
    wr32(m, enemy + 0x40u, rd32(m, sp + 4u));               /* 0x01C1B4 */
    push_long(m, r, enemy);                                 /* 0x01C1BA */
    push_word(m, r, 2u);                                    /* 0x01C1BC */
    push_long(m, r, 0x01C1C4u);                             /* 0x01C1C0 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                          /* 0x01C1C4 */
    wr16(m, enemy + 0x48u, rd16(m, enemy + 0xAu));          /* 0x01C1C8 */
    uint16_t direction = rd16(m, sp + 8u);                  /* 0x01C1CE */
    wr8(m, enemy + 0x52u, direction);                       /* 0x01C1D2 */
    wr8(m, enemy + 0x53u, direction);                       /* 0x01C1D6 */
    wr16(m, enemy + 0x56u, 0u);                             /* 0x01C1DA */
    r->d[0] = saved_d0;                                     /* 0x01C1E0 */
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                                      /* 0x01C1E4 */
    return 0;
}

/* ROM 0x01C16C: start the jump using the enemy's speed index. */
static int start_jump(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_a6 = r->a[6];
    uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1];
    push_movem(m, r, 0x4003u);                              /* 0x01C16C */
    uint32_t enemy = rd32(m, sp + 6u);                       /* 0x01C170 */
    uint16_t direction = rd16(m, sp + 4u);                  /* 0x01C174 */
    int16_t index = (int16_t)rd16(m, enemy + 0x4Cu);        /* 0x01C178 */
    uint32_t velocity = rd32(m, 0x01BDACu + (uint32_t)(index * 4)); /* 0x01C17C */
    r->a[6] = enemy;
    r->d[0] = set_word(saved_d0, direction);
    r->d[1] = velocity;
    push_long(m, r, enemy);                                 /* 0x01C184 */
    push_word(m, r, direction);                             /* 0x01C186 */
    push_long(m, r, velocity);                              /* 0x01C188 */
    push_long(m, r, 0x01C18Eu);                             /* 0x01C18A */
    if (set_vertical_motion(m, r) < 0)
        return -1;
    r->a[7] += 10u;                                         /* 0x01C18E */
    push_long(m, r, enemy);                                 /* 0x01C192 */
    push_word(m, r, 2u);                                    /* 0x01C194 */
    push_long(m, r, 0x01C19Cu);                             /* 0x01C198 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                          /* 0x01C19C */
    r->d[0] = saved_d0;                                     /* 0x01C1A0 */
    r->d[1] = saved_d1;
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                                      /* 0x01C1A4 */
    return 0;
}

static int consume_jump(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    if (rd8(m, enemy + 0x6Eu) & 1u) {                     /* 0x0C2E26-0x0C2E2C */
        push_long(m, r, enemy);                             /* 0x0C2E2E */
        uint16_t direction = rd8(m, enemy + 0x66u) ? 0xFFFFu : 1u; /* 0x0C2E30-0x0C2E3C */
        push_word(m, r, direction);
        push_long(m, r, 0x0C2E46u);                         /* 0x0C2E40 */
        if (start_jump(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                      /* 0x0C2E46 */
        wr8(m, enemy + 0x6Eu, rd8(m, enemy + 0x6Eu) & ~1u); /* 0x0C2E4A */
    }
    r->a[7] += 4u;                                          /* 0x0C2E50 */
    return 0;
}

/* ROM 0x0C2AC4: load the horizontal speed from the enemy speed table. */
static void load_speed(const f3mem_t *m, f3regs_t *r)
{
    uint16_t index = rd16(m, r->a[6] + 0x4Cu);              /* 0x0C2AC4 */
    r->d[0] = set_word(r->d[0], index);
    r->d[5] = rd32(m, 0x01BCE0u + (uint32_t)((int16_t)index * 4)); /* 0x0C2AC8 */
    r->a[7] += 4u;                                         /* 0x0C2AD0 */
}

static void turn_at_wall(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    if (rd8(m, enemy + 1u) & 0x0Cu) {                     /* 0x0C2BBE-0x0C2BC4, 0x0C2BD2-0x0C2BD8 */
        wr8(m, enemy + 0x66u, rd8(m, enemy + 0x66u) ^ 1u); /* 0x0C2BC6, 0x0C2BDA */
        wr8(m, enemy + 0x6Au, rd8(m, enemy + 0x6Au) + 1u); /* 0x0C2BCC, 0x0C2BE0 */
    }
    r->a[7] += 4u;                                         /* 0x0C2BD0, 0x0C2BE4 */
}

static void charge(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint16_t tile = rd16(m, enemy + 4u);
    if (tile != 0x265u && tile != 0x266u) {                  /* 0x0C2E88-0x0C2E96 */
        r->d[0] = r->d[5] << 1;                            /* 0x0C2E98-0x0C2E9A */
        uint32_t delta = rd8(m, enemy + 0x66u) ? 0u - r->d[0] : r->d[0]; /* 0x0C2E9C-0x0C2EA8 */
        wr32(m, enemy + 6u, rd32(m, enemy + 6u) + delta);
    }

    r->a[0] = rd32(m, enemy + 0x7Cu);                        /* 0x0C2EAC */
    uint16_t distance = rd16(m, enemy + 6u) - rd16(m, r->a[0] + 6u); /* 0x0C2EB0-0x0C2EB4 */
    if (distance & 0x8000u) distance = 0u - distance;        /* 0x0C2EB8-0x0C2EBA */
    r->d[0] = set_word(r->d[0], distance);
    if ((rd8(m, enemy + 1u) & 2u) || (int16_t)distance >= 0x50) { /* 0x0C2EBC-0x0C2EC8 */
        uint8_t facing = rd8(m, enemy + 0x66u) ^ 1u;        /* 0x0C2ECA */
        wr8(m, enemy + 0x66u, facing);
        uint8_t orientation = rd8(m, enemy + 3u) & ~1u;     /* 0x0C2ED0-0x0C2EDE */
        wr8(m, enemy + 3u, orientation | (facing != 0u));
        wr8(m, enemy + 0x6Du, rd8(m, enemy + 0x6Du) + 1u); /* 0x0C2EE4 */
        wr32(m, enemy + 0x26u, 0x0C2840u);                 /* 0x0C2EE8 */
        wr32(m, enemy + 0x2Au, 0x0C2840u);                 /* 0x0C2EF0 */
        wr16(m, enemy + 0x2Eu, 0u);                         /* 0x0C2EF6 */
    }
    r->a[7] += 4u;                                         /* 0x0C2EFA */
}

static int finish_charge(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    if (rd8(m, enemy + 2u) & 0x80u) {                      /* 0x0C2EFC-0x0C2F02 */
        push_long(m, r, enemy);                             /* 0x0C2F04 */
        push_word(m, r, 4u);                                /* 0x0C2F06 */
        push_long(m, r, 0x0C2F10u);                         /* 0x0C2F0A */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                      /* 0x0C2F10 */
        wr32(m, enemy + 0x26u, 0x0C2850u);                 /* 0x0C2F14 */
        wr32(m, enemy + 0x2Au, 0x0C2850u);                 /* 0x0C2F1C */
        wr16(m, enemy + 0x2Eu, 0u);                         /* 0x0C2F22 */
        wr8(m, enemy + 0x6Du, 0u);                          /* 0x0C2F26 */
    }
    r->a[7] += 4u;                                         /* 0x0C2F2A */
    return 0;
}

static int attack(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    wr8(m, enemy + 0x64u, 0u);                              /* 0x0C2E6C */
    r->d[0] = rd8(m, enemy + 0x6Du);                        /* 0x0C2E70-0x0C2E72 */
    uint32_t target = rd32(m, 0x0C2E80u + r->d[0] * 4u);   /* 0x0C2E76 */
    push_long(m, r, 0x0C2E7Cu);
    switch (target) {
    case 0x0C2E88u:
        charge(m, r);
        break;
    case 0x0C2EFCu:
        if (finish_charge(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                                         /* 0x0C2E7E */
    return 0;
}

/* ROM 0x0C2E52: schedule a movement reset after enough wall turns. */
static void check_turn_count(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    if (rd8(m, enemy + 0x64u) == 0u &&                     /* 0x0C2E52-0x0C2E56 */
        rd8(m, enemy + 0x6Au) == 0x1Eu) {                  /* 0x0C2E58-0x0C2E5E */
        wr8(m, enemy + 0x6Au, 0u);                          /* 0x0C2E60 */
        wr8(m, enemy + 0x64u, 3u);                          /* 0x0C2E64 */
    }
    r->a[7] += 4u;                                         /* 0x0C2E6A */
}

/* ROM 0x0C2AAE: run the pending jump and return to the caller. */
static int finish_update(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0C2AB2u);                             /* 0x0C2AAE */
    if (consume_jump(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                         /* 0x0C2AB2 */
    return 0;
}

/* ROM 0x0C2D92: save the current height and schedule the reset, or finish the update. */
static int select_next_handler(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    if (rd8(m, enemy + 0x64u) == 0u)                       /* 0x0C2D92-0x0C2D96 */
        return finish_update(m, r);                        /* 0x0C2DD8 */
    wr16(m, enemy + 0x62u, rd16(m, enemy + 0xAu));          /* 0x0C2D98-0x0C2D9E */
    wr32(m, r->a[4], 0x0C2DE4u);                            /* 0x0C2DDC */
    r->a[7] += 4u;                                         /* 0x0C2DE2 */
    return 0;
}

int Bb_0C2A76(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    wr32(m, r->a[4], 0x0C2A76u);                            /* 0x0C2A76 */
    wr8(m, enemy + 2u, rd8(m, enemy + 2u) & ~0x18u);        /* 0x0C2A7C-0x0C2A82 */
    push_long(m, r, 0x0C2A8Cu);                             /* 0x0C2A88 */
    select_height_state(m, r);
    push_long(m, r, 0x0C2A90u);                             /* 0x0C2A8C */
    check_attack_range(m, r);
    push_long(m, r, 0x0C2A94u);                             /* 0x0C2A90 */
    load_speed(m, r);
    r->d[0] = rd8(m, enemy + 0x6Cu);                        /* 0x0C2A94-0x0C2A96 */
    uint32_t handler = rd32(m, 0x0C2AB4u + r->d[0] * 4u);  /* 0x0C2A9A */
    push_long(m, r, 0x0C2AA0u);
    switch (handler) {
    case 0x0C2BE6u:
        patrol(m, r, 1);
        break;
    case 0x0C2BBEu:
        turn_at_wall(m, r);
        break;
    case 0x0C2BEEu:
        patrol(m, r, 0);
        break;
    case 0x0C2E6Cu:
        if (attack(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    push_long(m, r, 0x0C2AA6u);                             /* 0x0C2AA2 */
    move_horizontal(m, r);
    push_long(m, r, 0x0C2AAAu);                             /* 0x0C2AA6 */
    check_turn_count(m, r);
    return select_next_handler(m, r);                      /* 0x0C2AAA */
}
