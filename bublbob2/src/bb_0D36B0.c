/* ROM 0x0D36B0: tick the enemy state, apply movement and choose the next handler.
 * Fix: check_clear_space writes its movem.l d0-d5/a0-a1 frame, restores it, and leaves D0 = row at each 0x2160 probe.
 * Fixed (stack compare): check_clear_space wrote no movem.l d0-d5/a0-a1 frame, never restored it, and left stale D0 at the 0x2160 probes
 */
#include "bb_auto.h"

/* ROM 0x002160: read a tile from the supplied 36-column map. */
static void read_map_tile(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0101u);                           /* 0x002160 */
    uint32_t map = rd32(m, sp + 4u);                     /* 0x002164 */
    uint16_t row = rd16(m, sp + 10u);                    /* 0x002168 */
    int16_t index = (int16_t)(36u * row + rd16(m, sp + 12u)); /* 0x00216C-0x002170 */
    wr16(m, sp + 8u, rd8(m, map + index));               /* 0x002174-0x00217C */
    r->a[7] = sp + 4u;                                   /* 0x002180-0x002184 */
}

/* Build the frame for a tile probe at the specified call site. */
static uint16_t probe_tile(const f3mem_t *m, f3regs_t *r,
                           uint16_t row, uint16_t col, uint32_t ret)
{
    push_word(m, r, col);
    push_word(m, r, row);
    push_word(m, r, 0u);
    push_long(m, r, r->a[5] - 0xAD8u);
    push_long(m, r, ret);
    read_map_tile(m, r);
    uint16_t tile = rd16(m, r->a[7] + 4u);
    r->a[7] += 10u;
    return tile;
}

/* ROM 0x0D3B96: after a state reset, check how much clear space surrounds the enemy. */
static void check_clear_space(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    push_movem(m, r, 0x033Fu);                           /* 0x0D3B96 */
    uint8_t flags = rd8(m, a6 + 0x6Eu);                  /* 0x0D3B9A */
    if (flags & 8u) {
        wr8(m, a6 + 0x6Eu, flags & ~8u);                 /* 0x0D3BA4 */
        uint16_t clear = 0u;                             /* 0x0D3BAA */
        uint16_t col = (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u); /* 0x0D3BAC-0x0D3BB2 */
        uint16_t row = (uint16_t)((rd16(m, a6 + 0xAu) >> 3) - 1u); /* 0x0D3BB6-0x0D3BBC */
        r->d[0] = set_word(r->d[0], row);                /* 0x0D3BBE move.w d0,-(a7): the callee saves D0 */

        while (probe_tile(m, r, row, col, 0x0D3BCEu) == 0u) { /* 0x0D3BB4-0x0D3BD8 */
            ++clear;                                     /* 0x0D3BDC */
            if ((int16_t)++col > 0x24)                   /* 0x0D3BDA, 0x0D3BDE-0x0D3BE4 */
                break;
        }
        col = (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u);  /* 0x0D3BE6-0x0D3BEC */
        row = (uint16_t)((rd16(m, a6 + 0xAu) >> 3) - 1u); /* 0x0D3BF0-0x0D3BF6 */
        r->d[0] = set_word(r->d[0], row);                /* 0x0D3BF8 move.w d0,-(a7): the callee saves D0 */
        while (probe_tile(m, r, row, col, 0x0D3C08u) == 0u) { /* 0x0D3BEE-0x0D3C12 */
            ++clear;                                     /* 0x0D3C16 */
            if ((int16_t)--col < 0)                      /* 0x0D3C14, 0x0D3C18-0x0D3C1C */
                break;
        }
        if ((int16_t)clear < 5)                          /* 0x0D3C1E-0x0D3C22 */
            wr8(m, a6 + 0x63u, 2u);                     /* 0x0D3C24 */
    }
    /* 0x0D3C2A movem.l (a7)+,d0-d5/a0-a1: restore the saved registers. */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[1] = rd32(m, r->a[7] + 28u);
    r->a[7] += 36u;                                     /* 0x0D3C2A-0x0D3C2E */
}

static void turn_at_wall(const f3mem_t *m, f3regs_t *r,
                         uint32_t right_ret, uint32_t left_ret)
{
    uint32_t a6 = r->a[6];
    int left = rd8(m, a6 + 0x62u) != 0u;                /* 0x0D3734 / 0x0D3962 */

    if (!(rd8(m, a6 + 1u) & (left ? 8u : 4u))) {        /* 0x0D373A / 0x0D3780 / 0x0D3968 / 0x0D39AE */
        uint16_t row = (uint16_t)((rd16(m, a6 + 0xAu) >> 3) - 1u);
        r->d[3] = set_word(r->d[3], row);               /* 0x0D3742-0x0D3748 / 0x0D3788-0x0D378E / 0x0D3970-0x0D3976 / 0x0D39B6-0x0D39BC */
        r->d[2] = 1u;                                  /* 0x0D374A / 0x0D3790 / 0x0D3978 / 0x0D39BE */
        do {
            uint16_t col = (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u);
            if (left)
                col -= (uint16_t)r->d[2];
            else
                col += (uint16_t)r->d[2];               /* 0x0D374C-0x0D3754 / 0x0D3792-0x0D379A / 0x0D397A-0x0D3982 / 0x0D39C0-0x0D39C8 */
            uint16_t tile = probe_tile(m, r, row, col, left ? left_ret : right_ret);
            r->d[1] = set_word(r->d[1], tile);          /* 0x0D3756-0x0D3770 / 0x0D379C-0x0D37B6 / 0x0D3984-0x0D399E / 0x0D39CA-0x0D39E4 */
            if (tile == 0u)                             /* 0x0D3772 / 0x0D37B8 / 0x0D39A0 / 0x0D39E6 */
                return;
            r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));
        } while ((uint16_t)r->d[2] != 0xFFFFu);          /* 0x0D3774 / 0x0D37BA / 0x0D39A2 / 0x0D39E8 */
    }
    wr8(m, a6 + 0x62u, (uint8_t)!left);                  /* 0x0D3778 / 0x0D37BE / 0x0D39A6 / 0x0D39EC */
}

/* ROM 0x0D3702: load movement speed and copy the direction to the sprite flags. */
static int load_speed(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t speed_index = rd16(m, a6 + 0x4Cu);           /* 0x0D3702 */
    r->d[0] = set_word(r->d[0], speed_index);
    r->d[5] = rd32(m, 0x01BCE0u + (int16_t)speed_index * 4); /* 0x0D3706 */
    uint8_t flags = rd8(m, a6 + 3u) & ~1u;
    if (rd8(m, a6 + 0x62u) != 0u)                      /* 0x0D370E-0x0D3712 */
        flags |= 1u;
    wr8(m, a6 + 3u, flags);                              /* 0x0D3714 / 0x0D371C */
    r->a[7] += 4u;                                      /* 0x0D3722 */
    return 0;
}

/* ROM 0x0D3724: handle state 0 by checking the path and turning at walls. */
static int patrol(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    push_long(m, r, 0x0D3728u);                          /* 0x0D3724 */
    check_clear_space(m, r);
    wr8(m, a6 + 0x6Eu, (rd8(m, a6 + 0x6Eu) & ~1u) | 2u); /* 0x0D3728-0x0D372E */
    turn_at_wall(m, r, 0x0D3768u, 0x0D37AEu);            /* 0x0D3734-0x0D37BE */
    r->a[7] += 4u;                                      /* 0x0D37C2 */
    return 0;
}

/* 0x0D3814 and 0x0D385A: turn and count wall hits, or check above the enemy. */
static void check_turn_delay(const f3mem_t *m, f3regs_t *r, int below_target)
{
    uint32_t a6 = r->a[6];
    int left = rd8(m, a6 + 0x62u) != 0u;                /* 0x0D3814 / 0x0D385A */
    if (rd8(m, a6 + 1u) & (left ? 8u : 4u)) {           /* 0x0D381A / 0x0D382E / 0x0D3860 / 0x0D3874 */
        wr8(m, a6 + 0x62u, (uint8_t)!left);              /* 0x0D3826 / 0x0D383A / 0x0D3868 / 0x0D387C */
        wr8(m, a6 + 0x65u, rd8(m, a6 + 0x65u) + 1u);    /* 0x0D3822 / 0x0D3836 / 0x0D386E / 0x0D3880 */
    } else if (below_target) {
        if ((int16_t)rd16(m, a6 + 0xAu) <= 0x38)        /* 0x0D3886-0x0D388C */
            goto done;
        uint16_t col = (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u); /* 0x0D3890-0x0D3896 */
        r->d[1] = set_word(r->d[1], col);
        r->d[2] = set_word(r->d[2], 4u);                /* 0x0D3898 */
        for (;;) {
            uint16_t row = (uint16_t)((rd16(m, a6 + 0xAu) >> 3) - (uint16_t)r->d[2] - 2u);
            uint16_t tile = probe_tile(m, r, row, col, 0x0D38B8u); /* 0x0D389C-0x0D38BC */
            r->d[0] = set_word(r->d[0], tile);
            if (tile == 0u)                             /* 0x0D38C0-0x0D38C2 */
                break;
            r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));
            if ((uint16_t)r->d[2] == 0xFFFFu)           /* 0x0D38C4-0x0D38C8 */
                goto done;
        }
        uint8_t timer = (uint8_t)(rd8(m, a6 + 0x6Fu) - 1u); /* 0x0D38CC */
        wr8(m, a6 + 0x6Fu, timer);
        if (timer & 0x80u) {                            /* 0x0D38D0-0x0D38D8 */
            wr8(m, a6 + 0x6Eu, rd8(m, a6 + 0x6Eu) | 4u);
            wr8(m, a6 + 0x6Fu, 0x7Fu);
        }
    }

    if ((int8_t)rd8(m, a6 + 0x65u) > 5) {              /* 0x0D383E / 0x0D38DE */
        if (!below_target)
            wr8(m, a6 + 0x6Fu, rd8(m, a6 + 0x6Fu) - 1u); /* 0x0D3846 */
        if (below_target || (rd8(m, a6 + 0x6Fu) & 0x80u)) { /* 0x0D384A / 0x0D38E4 */
            wr8(m, a6 + 0x6Eu, rd8(m, a6 + 0x6Eu) | 4u); /* 0x0D384C / 0x0D38E6 */
            wr8(m, a6 + 0x6Fu, 0x7Fu);                 /* 0x0D3852 / 0x0D38EC */
        }
    }
done:
    r->a[7] += 4u;                                      /* 0x0D3858 / 0x0D38F2 */
}

/* 0x0D37C4: timed state 2, with turn behavior based on the target's height. */
static void follow_target(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    wr8(m, a6 + 0x6Eu, (rd8(m, a6 + 0x6Eu) | 2u) & ~1u); /* 0x0D37C4-0x0D37CA */
    uint16_t timer = (uint16_t)(rd16(m, a6 + 0x60u) - 1u);
    wr16(m, a6 + 0x60u, timer);                          /* 0x0D37D0 */
    if (timer & 0x8000u) {                               /* 0x0D37D4 */
        wr16(m, a6 + 0x60u, 0xF0u);                     /* 0x0D37D6 */
        wr8(m, a6 + 0x63u, 0u);                         /* 0x0D37DC */
        wr8(m, a6 + 0x6Eu, rd8(m, a6 + 0x6Eu) | 8u);    /* 0x0D37E2 */
    } else {
        push_long(m, r, 0x0D37EEu);                     /* 0x0D37EA */
        uint16_t y = rd16(m, a6 + 0xAu);
        if (rd16(m, a6 + 0x66u) != y)                   /* 0x0D37F0-0x0D37F8 */
            wr8(m, a6 + 0x65u, 0u);                    /* 0x0D37FA */
        r->d[1] = set_word(r->d[1], y);                  /* 0x0D37FE */
        int below_target = y > rd16(m, r->a[0] + 0xAu); /* 0x0D3802-0x0D3806 */
        push_long(m, r, below_target ? 0x0D3812u : 0x0D380Cu); /* 0x0D3808 / 0x0D380E */
        check_turn_delay(m, r, below_target);
        r->a[7] += 4u;                                  /* 0x0D380C / 0x0D3812 */
    }
    r->a[7] += 4u;                                      /* 0x0D37E8 / 0x0D37EE */
}

/* 0x0D3934: state 1 starts the faster animation and turns at walls. */
static int fast_patrol(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (!(rd8(m, a6 + 0x6Eu) & 0x10u)) {                /* 0x0D3934-0x0D393A */
        push_long(m, r, a6);                            /* 0x0D393C */
        push_word(m, r, 4u);                             /* 0x0D393E */
        push_long(m, r, 0x0D3948u);                     /* 0x0D3942 */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                  /* 0x0D3948 */
        wr32(m, a6 + 0x2Au, 0x0D3518u);                 /* 0x0D394C */
        wr16(m, a6 + 0x2Eu, 0u);                        /* 0x0D3954 */
        wr8(m, a6 + 0x6Eu, rd8(m, a6 + 0x6Eu) | 0x10u); /* 0x0D3958 */
    }
    push_long(m, r, 0x0D3962u);                         /* 0x0D395E */
    if (rd8(m, a6 + 2u) & 0x80u)                        /* 0x0D3AFA-0x0D3B00 */
        wr8(m, a6 + 0x6Eu, (rd8(m, a6 + 0x6Eu) | 1u) & ~0x10u); /* 0x0D3B02-0x0D3B08 */
    r->a[7] += 4u;                                      /* 0x0D3B0E */
    turn_at_wall(m, r, 0x0D3996u, 0x0D39DCu);            /* 0x0D3962-0x0D39EC */
    if (rd8(m, a6 + 0x6Eu) & 1u) {                      /* 0x0D39F0-0x0D39F6 */
        push_long(m, r, a6);                            /* 0x0D39F8 */
        push_word(m, r, 1u);                             /* 0x0D39FA */
        push_long(m, r, 0x0D3A04u);                     /* 0x0D39FE */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                  /* 0x0D3A04 */
        wr8(m, a6 + 0x63u, 0u);                         /* 0x0D3A08 */
        wr8(m, a6 + 0x6Eu, rd8(m, a6 + 0x6Eu) | 8u);    /* 0x0D3A0E */
    }
    r->a[7] += 4u;                                      /* 0x0D3A14 */
    return 0;
}

/* ROM 0x042694: dispatch the group 0x44 projectile request with zero extra words. */
static int spawn_projectiles(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x471Fu);                           /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                          /* 0x042698 */
    uint16_t group = rd16(m, sp + 4u);                   /* 0x04269C */
    r->d[0] = set_word(r->d[0], group);
    r->a[0] = 0x0426DEu + (int16_t)group * 8;           /* 0x0426A0 */
    r->a[1] = rd32(m, r->a[0]);                         /* 0x0426A4 */
    r->a[0] += 4u;
    r->d[1] = rd32(m, sp + 14u);                         /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);                         /* 0x0426AA */
    r->a[2] = sp + 20u;                                  /* 0x0426AE, 0x0426B6 */
    r->d[4] = set_word(r->d[4], 0x12u);                  /* 0x0426B2 */
    r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, sp + 18u) - 1u)); /* 0x0426B6-0x0426BA */
    if (group != 0x44u || rd16(m, sp + 18u) != 0u)
        return -1;
    push_long(m, r, r->a[6]);                            /* 0x0426C8 */
    push_long(m, r, r->a[1]);                            /* 0x0426CA */
    push_long(m, r, r->d[1]);                            /* 0x0426CC */
    push_long(m, r, r->d[2]);                            /* 0x0426CE */
    push_word(m, r, group);                              /* 0x0426D0 */
    push_long(m, r, 0x0426D6u);                          /* 0x0426D2 */
    if (Bb_0C66C0(m, r) < 0)
        return -1;
    r->a[7] += 0x12u;                                   /* 0x0426D6 */
    for (unsigned i = 0; i < 5; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);            /* 0x0426D8 */
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = rd32(m, r->a[7] + 20u + 4u * i);
    r->a[6] = rd32(m, r->a[7] + 32u);
    r->a[7] = sp + 4u;                                   /* 0x0426DC */
    return 0;
}

/* 0x0D3A16: state 3 launches two projectiles and waits for the animation flag. */
static int fire(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t flags = rd8(m, a6 + 0x6Eu);                  /* 0x0D3A16 */
    if (!(flags & 0x10u)) {                             /* 0x0D3A1C */
        wr8(m, a6 + 0x6Eu, flags | 0x10u);              /* 0x0D3A1E */
        wr32(m, a6 + 0x2Au, 0x0D3518u);                 /* 0x0D3A24 */
        wr16(m, a6 + 0x2Eu, 0u);                        /* 0x0D3A2C */
        push_word(m, r, 0u);                            /* 0x0D3A30 */
        push_long(m, r, rd32(m, a6 + 6u));              /* 0x0D3A34 */
        push_long(m, r, rd32(m, a6 + 0xAu));            /* 0x0D3A38 */
        push_long(m, r, a6);                            /* 0x0D3A3C */
        push_word(m, r, 0x44u);                         /* 0x0D3A3E */
        push_long(m, r, 0x0D3A48u);                     /* 0x0D3A42 */
        if (spawn_projectiles(m, r) < 0)
            return -1;
        r->a[7] += 16u;                                 /* 0x0D3A48 */
    } else {
        push_long(m, r, 0x0D3A52u);                     /* 0x0D3A4E */
        if (rd8(m, a6 + 2u) & 0x80u) {                  /* 0x0D3ADE-0x0D3AE4 */
            wr8(m, a6 + 0x63u, 0u);                     /* 0x0D3AE6 */
            wr8(m, a6 + 0x6Eu, (flags | 8u) & ~0x10u);  /* 0x0D3AEC-0x0D3AF2 */
        }
        r->a[7] += 4u;                                  /* 0x0D3AF8 */
    }
    r->a[7] += 4u;                                      /* 0x0D3A52 */
    return 0;
}

/* ROM 0x0D38F4: move in the current direction, doubling speed in state 1. */
static int move_horizontal(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t state = rd8(m, a6 + 0x63u);                  /* 0x0D38F4-0x0D3902 */

    if (state == 1u)                                    /* 0x0D3916-0x0D391C */
        r->d[5] <<= 1;                                  /* 0x0D391E */
    if (state <= 2u) {
        uint32_t x = rd32(m, a6 + 6u);
        if (rd8(m, a6 + 0x62u) == 0u)                   /* 0x0D3904 / 0x0D3920 */
            x += r->d[5];                               /* 0x0D390A / 0x0D3926 */
        else
            x -= r->d[5];                               /* 0x0D3910 / 0x0D392C */
        wr32(m, a6 + 6u, x);
    }
    r->a[7] += 4u;                                      /* 0x0D390E / 0x0D3914 / 0x0D392A / 0x0D3930 / 0x0D3932 */
    return 0;
}

/* ROM 0x0D3B10: consume the proximity-check flag and follow a nearby target. */
static int check_target_height(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], target = r->a[0];
    uint8_t flags = rd8(m, a6 + 0x6Eu);                  /* 0x0D3B10 */
    if (flags & 2u) {                                    /* 0x0D3B16 */
        wr8(m, a6 + 0x6Eu, flags & ~2u);                /* 0x0D3B18 */
        uint16_t dy = (uint16_t)(rd16(m, a6 + 0xAu) - rd16(m, target + 0xAu)); /* 0x0D3B1E-0x0D3B22 */
        if (dy & 0x8000u)
            dy = (uint16_t)(0u - dy);                    /* 0x0D3B26-0x0D3B28 */
        r->d[1] = set_word(r->d[1], dy);
        uint16_t dx = (uint16_t)(rd16(m, a6 + 6u) - rd16(m, target + 6u)); /* 0x0D3B2A-0x0D3B2E */
        if (dx & 0x8000u)
            dx = (uint16_t)(0u - dx);                    /* 0x0D3B32-0x0D3B34 */
        r->d[2] = set_word(r->d[2], dx);
        if (dy != 0u && dy <= 0x40u)                    /* 0x0D3B36-0x0D3B3E */
            wr8(m, a6 + 0x63u, 2u);                     /* 0x0D3B40 */
    }
    r->a[7] += 4u;                                      /* 0x0D3B46 / 0x0D3B48 */
    return 0;
}

/* ROM 0x0D3B4A: periodically check whether the target is low enough to fire at. */
static void check_fire_timer(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t timer = (uint16_t)(rd16(m, a6 + 0x6Cu) - 1u);
    wr16(m, a6 + 0x6Cu, timer);                          /* 0x0D3B4A */
    if (timer & 0x8000u) {                               /* 0x0D3B4E */
        timer = (uint16_t)(rd16(m, a6 + 0x78u) << 2);     /* 0x0D3B50-0x0D3B54 */
        wr16(m, a6 + 0x6Cu, timer);                      /* 0x0D3B56 */
        uint32_t target = r->a[0] = rd32(m, a6 + 0x7Cu); /* 0x0D3B5A */
        uint16_t dy = (uint16_t)(rd16(m, a6 + 0xAu) - rd16(m, target + 0xAu)); /* 0x0D3B5E-0x0D3B62 */
        r->d[0] = set_word(r->d[0], dy);
        if (dy == 0u) {                                 /* 0x0D3B66 */
            uint16_t dx = (uint16_t)(rd16(m, a6 + 6u) - rd16(m, target + 6u)); /* 0x0D3B68-0x0D3B6C */
            if (dx & 0x8000u)
                dx = (uint16_t)(0u - dx);                /* 0x0D3B70-0x0D3B72 */
            r->d[1] = set_word(r->d[1], dx);
            if ((int16_t)dx < 0x50)                     /* 0x0D3B74-0x0D3B78 */
                goto done;
        }
        if (dy & 0x8000u)
            dy = (uint16_t)(0u - dy);                    /* 0x0D3B7A-0x0D3B7E */
        r->d[0] = set_word(r->d[0], dy);
        if ((int16_t)dy <= 0x10 && !(rd8(m, a6 + 2u) & 0x80u)) /* 0x0D3B80-0x0D3B8C */
            wr8(m, a6 + 0x63u, 3u);                     /* 0x0D3B8E */
    }
done:
    r->a[7] += 4u;                                      /* 0x0D3B94 */
}

/* ROM 0x0D36EA: save the current integer Y for the next update. */
static int save_y(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    wr16(m, a6 + 0x66u, rd16(m, a6 + 0xAu));             /* 0x0D36EA */
    r->a[7] += 4u;                                      /* 0x0D36F0 */
    return 0;
}

/* ROM 0x0D3A54: enter the turn handler when requested, otherwise save Y. */
static int finish_tick(const f3mem_t *m, f3regs_t *r)
{
    if (!(rd8(m, r->a[6] + 0x6Eu) & 4u))               /* 0x0D3A54-0x0D3A5A */
        return save_y(m, r);                            /* 0x0D3A7A */
    wr32(m, r->a[4], 0x0D3A86u);                         /* 0x0D3A5C, 0x0D3A7E */
    r->a[7] += 4u;                                      /* 0x0D3A84 */
    return 0;
}

int Bb_0D36B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr8(m, a6 + 2u, rd8(m, a6 + 2u) & ~0x18u);           /* 0x0D36B0-0x0D36B6 */
    r->a[0] = rd32(m, a6 + 0x7Cu);                      /* 0x0D36BC */
    push_long(m, r, 0x0D36C4u);                          /* 0x0D36C0 */
    load_speed(m, r);
    r->d[1] = rd8(m, a6 + 0x63u);                       /* 0x0D36C4-0x0D36C6 */
    push_long(m, r, 0x0D36D0u);                         /* 0x0D36CA */
    switch (rd32(m, 0x0D36F2u + 4u * r->d[1])) {
    case 0x0D3724u:
        patrol(m, r);
        break;
    case 0x0D3934u:
        if (fast_patrol(m, r) < 0)
            return -1;
        break;
    case 0x0D37C4u:
        follow_target(m, r);
        break;
    case 0x0D3A16u:
        if (fire(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    push_long(m, r, 0x0D36D6u);                         /* 0x0D36D2 */
    move_horizontal(m, r);
    push_long(m, r, 0x0D36DAu);                         /* 0x0D36D6 */
    check_target_height(m, r);
    push_long(m, r, 0x0D36DEu);                         /* 0x0D36DA */
    check_fire_timer(m, r);
    wr32(m, r->a[4], 0x0D36B0u);                         /* 0x0D36DE */
    return finish_tick(m, r);                           /* 0x0D36E4 */
}
