/* ROM 0x0D6F7C: update the enemy's pursuit, steering and fall state.
 * Fixed (stack compare): read_tile now pushes 0x002160's three args + base + return pc (left/right variants) + movem.l d0/a0 frame
 */
/* Stack fix: read_tile now pushes the 0x002160 args, return address and movem.l d0/a0 frame. */
#include "bb_auto.h"

static int set_mode(const f3mem_t *m, f3regs_t *r, uint16_t mode, uint32_t ret)
{
    push_long(m, r, r->a[6]);
    r->a[7] -= 2u; wr16(m, r->a[7], mode);
    push_long(m, r, ret);
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;
    return 0;
}

/* ROM 0x01C1A6: set jump velocity and animation, then enter mode 2. */
static int start_jump(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t saved_d0 = r->d[0], saved_a6 = r->a[6];
    uint32_t object = rd32(m, sp + 10u);

    wr32(m, sp - 8u, saved_d0);                  /* 0x01C1A6 */
    wr32(m, sp - 4u, saved_a6);
    r->a[7] = sp - 8u;
    r->a[6] = object;                            /* 0x01C1AA */
    wr8(m, object + 1u, rd8(m, object + 1u) | 0x20u); /* 0x01C1AE */
    wr32(m, object + 0x40u, rd32(m, sp + 4u));    /* 0x01C1B4 */
    push_long(m, r, object);                     /* 0x01C1BA */
    r->a[7] -= 2u; wr16(m, r->a[7], 2u);         /* 0x01C1BC */
    push_long(m, r, 0x01C1C4u);                  /* 0x01C1C0 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                               /* 0x01C1C4 */
    wr16(m, object + 0x48u, rd16(m, object + 0x0Au)); /* 0x01C1C8 */
    uint8_t frame = (uint8_t)rd16(m, sp + 8u);   /* 0x01C1CE */
    wr8(m, object + 0x52u, frame);               /* 0x01C1D2 */
    wr8(m, object + 0x53u, frame);               /* 0x01C1D6 */
    wr16(m, object + 0x56u, 0u);                 /* 0x01C1DA */
    r->d[0] = saved_d0;                          /* 0x01C1E0 */
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                           /* 0x01C1E4 */
    return 0;
}

/* ROM 0x01C16C: launch with the falling speed for the enemy's speed class. */
static int start_fall(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_d0 = r->d[0], saved_d1 = r->d[1], saved_a6 = r->a[6];
    uint16_t facing = rd16(m, sp + 4u);           /* 0x01C174 */
    uint32_t object = rd32(m, sp + 6u);          /* 0x01C170 */
    int16_t speed_class = (int16_t)rd16(m, object + 0x4Cu); /* 0x01C178 */
    uint32_t velocity = rd32(m, 0x01BDACu + (uint32_t)((int32_t)speed_class * 4)); /* 0x01C17C */

    wr32(m, sp - 12u, saved_d0);                 /* 0x01C16C */
    wr32(m, sp - 8u, saved_d1);
    wr32(m, sp - 4u, saved_a6);
    r->a[7] = sp - 12u;
    r->d[0] = (saved_d0 & 0xFFFF0000u) | facing;
    r->d[1] = velocity;
    r->a[6] = object;
    push_long(m, r, object);                     /* 0x01C184 */
    r->a[7] -= 2u; wr16(m, r->a[7], facing);      /* 0x01C186 */
    push_long(m, r, velocity);                   /* 0x01C188 */
    push_long(m, r, 0x01C18Eu);                  /* 0x01C18A */
    if (start_jump(m, r) < 0)
        return -1;
    r->a[7] += 10u;                              /* 0x01C18E */
    if (set_mode(m, r, 2u, 0x01C19Cu) < 0)       /* 0x01C192–0x01C19C */
        return -1;
    r->d[0] = saved_d0;                          /* 0x01C1A0 */
    r->d[1] = saved_d1;
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                           /* 0x01C1A4 */
    return 0;
}

/* ROM 0x0D72C4: consume the pending fall and choose its direction. */
static int pending_fall(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];

    if (rd8(m, object + 0x6Cu) != 0u) {          /* 0x0D72C4–0x0D72C8 */
        push_long(m, r, object);                 /* 0x0D72CA */
        uint16_t facing = rd8(m, object + 0x66u) ? 0xFFFFu : 1u; /* 0x0D72CC–0x0D72D8 */

        r->a[7] -= 2u; wr16(m, r->a[7], facing);
        push_long(m, r, 0x0D72E2u);              /* 0x0D72DC */
        if (start_fall(m, r) < 0)
            return -1;
        r->a[7] += 6u;                           /* 0x0D72E2 */
        wr8(m, object + 0x6Cu, 0u);              /* 0x0D72E6 */
    }
    r->a[7] += 4u;                               /* 0x0D72EA */
    return 0;
}

/* ROM 0x0D730A: periodically switch to mode 4 if the target is just above. */
static int check_close_target(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    uint16_t count = (uint16_t)(rd16(m, object + 0x70u) - 1u); /* 0x0D730E */

    r->a[0] = rd32(m, object + 0x7Cu);            /* 0x0D730A */
    wr16(m, object + 0x70u, count);
    if (count & 0x8000u) {                       /* 0x0D7312 */
        uint16_t dy;

        wr16(m, object + 0x70u, rd16(m, object + 0x78u)); /* 0x0D7314 */
        dy = (uint16_t)(rd16(m, object + 0x0Au) - rd16(m, r->a[0] + 0x0Au)); /* 0x0D731A–0x0D731E */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | dy;
        if ((int16_t)dy > 0 && dy <= 0x40u &&    /* 0x0D7322–0x0D732A */
            set_mode(m, r, 4u, 0x0D7338u) < 0)   /* 0x0D732C–0x0D7338 */
            return -1;
    }
    r->a[7] += 4u;                               /* 0x0D733C */
    return 0;
}

/* ROM 0x0D6FFA: compare the target's height and tick the decision timer. */
static void choose_movement(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    uint16_t dy, count;

    r->a[0] = rd32(m, object + 0x7Cu);            /* 0x0D6FFA */
    dy = (uint16_t)(rd16(m, r->a[0] + 0x0Au) - rd16(m, object + 0x0Au)); /* 0x0D6FFE–0x0D7002 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | dy;
    if (dy == 0u) {                              /* 0x0D7006 */
        wr8(m, object + 0x6Au, 0u);              /* 0x0D7008 */
        wr8(m, object + 0x64u, 0u);              /* 0x0D700C */
        wr8(m, object + 0x6Du, 2u);              /* 0x0D7010–0x0D7016 */
    } else if (dy & 0x8000u) {                   /* 0x0D7018–0x0D701A */
        wr8(m, object + 0x6Du, 0u);              /* 0x0D701C–0x0D7020 */
    } else {
        wr8(m, object + 0x64u, 0u);              /* 0x0D7022 */
        wr8(m, object + 0x6Du, 1u);              /* 0x0D7026 */
    }
    count = (uint16_t)(rd16(m, object + 0x60u) - 1u);
    wr16(m, object + 0x60u, count);              /* 0x0D702C */
    if (count & 0x8000u) {                       /* 0x0D7030 */
        count = rd16(m, object + 0x7Au);         /* 0x0D7032 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | count;
        wr16(m, object + 0x60u, count);          /* 0x0D7036 */
        wr8(m, object + 0x64u, 0u);              /* 0x0D703A */
        wr8(m, object + 0x67u, rd8(m, object + 0x67u) ^ 1u); /* 0x0D703E */
    }
    r->a[7] += 4u;                               /* 0x0D7044 */
}

/* ROM 0x0D6FCE: fetch the horizontal speed for the enemy's speed class. */
static void read_speed(const f3mem_t *m, f3regs_t *r)
{
    uint16_t speed_class = rd16(m, r->a[6] + 0x4Cu); /* 0x0D6FCE */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | speed_class;
    r->d[5] = rd32(m, 0x01BCE0u + (uint32_t)((int32_t)(int16_t)speed_class * 4)); /* 0x0D6FD2 */
    r->a[7] += 4u;                               /* 0x0D6FDA */
}

/* 0x0D7046: back away from a horizontal wall before reversing. */
static void react_to_wall(const f3mem_t *m, f3regs_t *r, int left)
{
    uint32_t object = r->a[6];
    uint32_t x = rd32(m, object + 6u);

    wr32(m, object + 6u, left ? x + r->d[5] : x - r->d[5]); /* 0x0D704E / 0x0D7066 / 0x0D717A / 0x0D71D6 */
    wr8(m, object + 0x66u, rd8(m, object + 0x66u) ^ 1u); /* 0x0D7052 / 0x0D706A / 0x0D717E / 0x0D71DA */
    wr8(m, object + 0x6Au, (uint8_t)(rd8(m, object + 0x6Au) + 1u)); /* 0x0D7058 / 0x0D7070 / 0x0D7184 / 0x0D71E0 */
}

/* ROM 0x002160: look up a tile in the 36-column collision map. */
static uint8_t read_tile(const f3mem_t *m, f3regs_t *r, uint16_t col, uint16_t row, uint32_t ret)
{
    push_word(m, r, col);                        /* 0x0D70AA / 0x0D711A / 0x0D719E / 0x0D71EE */
    r->d[0] = set_word(r->d[0], row);            /* 0x0D70B2 / 0x0D7112 / 0x0D71A6 / 0x0D71F6 */
    push_word(m, r, row);                        /* 0x0D70B4 / 0x0D711A / 0x0D71AA / 0x0D71FA */
    push_word(m, r, 0u);                         /* 0x0D70B6 / 0x0D7116 / 0x0D71AC / 0x0D71FC */
    push_long(m, r, r->a[5] - 0xAD8u);           /* 0x0D70BA / 0x0D711A / 0x0D71B0 / 0x0D7200 */
    push_long(m, r, ret);                        /* 0x0D70BE / 0x0D711E / 0x0D71B4 / 0x0D7210 */
    push_movem(m, r, 0x0101u);                   /* 0x002160 movem.l d0/a0,-(a7) */
    uint32_t sp = r->a[7];
    uint16_t index = (uint16_t)(row * 0x24u + col); /* 0x002164–0x002170 */
    uint8_t tile = rd8(m, rd32(m, sp + 0xCu) + (uint32_t)(int32_t)(int16_t)index); /* 0x002174–0x002178 */

    wr16(m, sp + 0x10u, tile);                   /* 0x00217C */
    r->d[0] = rd32(m, sp);                       /* 0x002180 movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, sp + 4u);
    r->a[7] = sp + 12u;                          /* 0x002184 rts */
    r->a[7] += 10u;                              /* lea $a(a7),a7 */
    r->d[0] = set_word(r->d[0], tile);           /* move.w $4(a7),d0 */
    return tile;
}

/* ROM 0x0D7076: steer by wall flags and the tiles above the enemy. */
static void steer(const f3mem_t *m, f3regs_t *r, int use_high_scan)
{
    uint32_t object = r->a[6];
    uint16_t y = rd16(m, object + 0x0Au);
    int left = rd8(m, object + 0x66u) != 0u;

    if (use_high_scan) {                         /* 0x0D7076–0x0D707A */
        if (rd8(m, object + 0x64u) == 1u) {      /* 0x0D714E–0x0D7154 */
            uint16_t start_y = rd16(m, object + 0x62u); /* 0x0D7156 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | start_y;
            if ((int16_t)start_y <= (int16_t)y) { /* 0x0D715A–0x0D715E */
                wr8(m, object + 0x64u, 2u);      /* 0x0D7160–0x0D7166 */
                goto out;
            }
            wr8(m, object + 0x64u, 0u);          /* 0x0D7168 */
        }
        if (rd8(m, object + 1u) & (left ? 8u : 4u)) { /* 0x0D716C–0x0D7178 / 0x0D71CE–0x0D71D4 */
            react_to_wall(m, r, left);
            goto out;
        }
        if ((int16_t)y > 0x38) {                 /* 0x0D718A–0x0D7190 / 0x0D71E6–0x0D71EC */
            uint16_t col = (uint16_t)((rd16(m, object + 6u) >> 3) - 2u);
            uint16_t count = 4u;

            r->d[1] = (r->d[1] & 0xFFFF0000u) | col; /* 0x0D7192–0x0D7198 / 0x0D71EE–0x0D71F4 */
            do {
                uint16_t row = (uint16_t)((y >> 3) - count - 2u); /* 0x0D719A–0x0D71B0 / 0x0D71F6–0x0D720C */
                uint8_t tile = read_tile(m, r, col, row, left ? 0x0D7216u : 0x0D71BAu); /* 0x0D71B4–0x0D71BE / 0x0D7210–0x0D721A */

                r->d[0] = (r->d[0] & 0xFFFF0000u) | tile;
                if (tile == 0u) {               /* 0x0D71C2–0x0D71C4 / 0x0D721E–0x0D7220 */
                    wr8(m, object + 0x64u, 1u);  /* 0x0D7228 */
                    break;
                }
            } while (count-- != 0u);            /* 0x0D71C8 / 0x0D7222 */
            r->d[2] = (r->d[2] & 0xFFFF0000u) | count;
        }
    } else if (rd8(m, object + 1u) & (left ? 8u : 4u)) { /* 0x0D707E–0x0D708C / 0x0D70E8–0x0D70EE */
        wr8(m, object + 0x66u, rd8(m, object + 0x66u) ^ 1u); /* 0x0D708E / 0x0D70F0 */
        wr8(m, object + 0x6Au, (uint8_t)(rd8(m, object + 0x6Au) + 1u)); /* 0x0D7094 / 0x0D70F6 */
    } else {
        uint8_t delay = rd8(m, object + 0x6Bu);   /* 0x0D709A / 0x0D70FC */

        if (delay != 0u) {                      /* 0x0D709E / 0x0D7100 */
            wr8(m, object + 0x6Bu, (uint8_t)(delay - 1u)); /* 0x0D7148 */
        } else {
            uint16_t col = (uint16_t)((rd16(m, object + 6u) >> 3) - 2u);
            uint16_t row = (uint16_t)((y >> 3) - 1u); /* 0x0D70A2–0x0D70BE / 0x0D7102–0x0D711E */
            uint8_t tile = read_tile(m, r, col, row, left ? 0x0D7124u : 0x0D70C4u);

            r->d[0] = (r->d[0] & 0xFFFF0000u) | tile; /* 0x0D70C4–0x0D70C8 / 0x0D7124–0x0D7128 */
            if (tile != 0u || !(rd8(m, object + 2u) & 2u)) { /* 0x0D70CC–0x0D70D6 / 0x0D712C–0x0D7136 */
                wr8(m, object + 0x6Cu, 1u);      /* 0x0D70DA / 0x0D713A */
                wr8(m, object + 0x6Bu, 0xAu);    /* 0x0D70E0 / 0x0D7140 */
            }
        }
    }
out:
    r->a[7] += 4u;                               /* 0x0D7098 / 0x0D70D8 / 0x0D70E6 / 0x0D70FA / 0x0D7138 / 0x0D7146 / 0x0D714C / 0x0D7166 / 0x0D7188 / 0x0D71CC / 0x0D71E4 / 0x0D7226 / 0x0D722E */
}

/* ROM 0x0D6FDC: move horizontally and update the sprite's facing bit. */
static void move_horizontally(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6], x = rd32(m, object + 6u);
    uint8_t facing = rd8(m, object + 3u);

    if (rd8(m, object + 0x66u) == 0u) {          /* 0x0D6FDC–0x0D6FE0 */
        wr32(m, object + 6u, x + r->d[5]);       /* 0x0D6FE2 */
        wr8(m, object + 3u, facing & 0xFEu);     /* 0x0D6FE6 */
    } else {
        wr32(m, object + 6u, x - r->d[5]);       /* 0x0D6FEE */
        wr8(m, object + 3u, facing | 1u);        /* 0x0D6FF2 */
    }
    r->a[7] += 4u;                               /* 0x0D6FEC / 0x0D6FF8 */
}

/* ROM 0x0D72EC: request a turn animation after 30 wall contacts. */
static void check_wall_count(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];

    if (rd8(m, object + 0x64u) == 0u &&          /* 0x0D72EC–0x0D72F0 */
        rd8(m, object + 0x6Au) == 0x1Eu) {       /* 0x0D72F2–0x0D72F8 */
        wr8(m, object + 0x6Au, 0u);              /* 0x0D72FA */
        wr8(m, object + 0x64u, 3u);              /* 0x0D72FE */
    }
    r->a[7] += 4u;                               /* 0x0D7304 */
}

/* ROM 0x0D6FBC: run the pending fall before returning. */
static int finish_pending_fall(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0D6FC0u);                  /* 0x0D6FBC */
    if (pending_fall(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x0D6FC0 */
    return 0;
}

/* ROM 0x0D7230: choose the next handler after steering. */
static int choose_handler(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];

    if (rd8(m, object + 0x64u) == 0u)            /* 0x0D7230–0x0D7234 */
        return finish_pending_fall(m, r);        /* 0x0D7276 */
    wr16(m, object + 0x62u, rd16(m, object + 0x0Au)); /* 0x0D7236–0x0D723C */
    wr32(m, r->a[4], 0x0D7282u);                 /* 0x0D727A */
    r->a[7] += 4u;                               /* 0x0D7280 */
    return 0;
}

int Bb_0D6F7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    uint32_t action;

    wr8(m, object + 2u, rd8(m, object + 2u) & 0xEFu); /* 0x0D6F7C */
    wr8(m, object + 2u, rd8(m, object + 2u) & 0xF7u); /* 0x0D6F82 */
    push_long(m, r, 0x0D6F8Cu);                  /* 0x0D6F88 */
    if (check_close_target(m, r) < 0)
        return -1;
    if (rd16(m, object + 0x3Eu) == 4u) {         /* 0x0D6F8C–0x0D6F92 */
        r->a[7] += 4u;                           /* 0x0D6FC0 */
        return 0;
    }
    push_long(m, r, 0x0D6F98u);                  /* 0x0D6F94 */
    choose_movement(m, r);
    push_long(m, r, 0x0D6F9Cu);                  /* 0x0D6F98 */
    read_speed(m, r);
    r->d[0] = rd8(m, object + 0x6Du);             /* 0x0D6F9C–0x0D6F9E */
    action = rd32(m, 0x0D6FC2u + r->d[0] * 4u);   /* 0x0D6FA2 */
    push_long(m, r, 0x0D6FA8u);
    switch (action) {
    case 0x0D7076u:
        steer(m, r, rd8(m, object + 0x67u) != 0u);
        break;
    case 0x0D707Eu:
        steer(m, r, 0);
        break;
    case 0x0D7046u:
        if (rd8(m, object + 1u) & 4u)            /* 0x0D7046–0x0D704C */
            react_to_wall(m, r, 0);
        else if (rd8(m, object + 1u) & 8u)       /* 0x0D705E–0x0D7064 */
            react_to_wall(m, r, 1);
        r->a[7] += 4u;                           /* 0x0D705C / 0x0D7074 */
        break;
    default:
        return -1;
    }
    /* 0x0D6FA8 nop */
    push_long(m, r, 0x0D6FAEu);                  /* 0x0D6FAA */
    move_horizontally(m, r);
    wr32(m, r->a[4], 0x0D6F7Cu);                 /* 0x0D6FAE */
    push_long(m, r, 0x0D6FB8u);                  /* 0x0D6FB4 */
    check_wall_count(m, r);
    return choose_handler(m, r);                 /* 0x0D6FB8 */
}
