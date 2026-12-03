/* ROM 0x0AD4A2: tick the results countdown, then award the round bonuses
 * and transition the results object once the standings are ready. */
#include "bb_auto.h"

/* ROM 0x005FE6: add the player's bonus to the score and update the record. */
static void add_bonus(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];

    if (rd8(m, a5 - 0x326Bu) == 2u) {                 /* 0x005FE6-0x005FF0 */
        int32_t player = (int16_t)rd16(m, sp + 8u);    /* 0x005FF2 */
        uint32_t score_addr = a5 + 0x230u + player * 4;
        uint32_t round_addr = a5 + 0x242u + player * 2;
        uint32_t score = rd32(m, score_addr) + rd32(m, sp + 4u); /* 0x005FF6-0x005FFC */
        uint32_t diff;

        if (((score - 0x05F5E0FFu) & 0x80000000u) == 0u) /* 0x006000-0x006008 */
            score = 0x05F5E0FFu;
        wr32(m, score_addr, score);                   /* 0x00600E */
        diff = score - rd32(m, a5 + 0x220u);           /* 0x006014-0x00601A */
        if ((diff & 0x80000000u) == 0u) {
            uint16_t round = rd16(m, round_addr);

            if (diff == 0u) {                        /* 0x00601C-0x006026 */
                r->d[2] = set_word(r->d[2], round);
                if ((uint16_t)(round - rd16(m, a5 + 0x240u)) & 0x8000u)
                    goto out;
            }
            wr32(m, a5 + 0x220u, score);               /* 0x006028 */
            wr16(m, a5 + 0x240u, round);               /* 0x00602C */
        }
    }
out:
    r->a[7] += 4u;                                    /* 0x006034-0x006038 */
}

/* ROM 0x0B045E: reset the round marker for each active player. */
static void reset_markers(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    for (int player = 1; player >= 0; --player) {      /* 0x0B045E, 0x0B047C */
        r->d[0] = set_word(r->d[0], (uint16_t)player);
        if (rd8(m, a5 - 0x3280u + (uint32_t)player) == 2u) {    /* 0x0B0462-0x0B046A */
            r->d[1] = set_word(r->d[1], (uint16_t)player);      /* 0x0B0470 */
            r->d[1] <<= 7;                            /* 0x0B0472 */
            r->a[1] = a5 - 0x36B8u + (int16_t)r->d[1]; /* 0x0B046C, 0x0B0474 */
            wr16(m, r->a[1] + 0x6Cu, 0xFFFFu);        /* 0x0B0476 */
        }
    }
    r->d[0] = set_word(r->d[0], 0xFFFFu);                       /* 0x0B047C exhausted DBRA */
    r->a[7] += 4u;                                    /* 0x0B0480 */
}

static int sparkle(const f3mem_t *m, f3regs_t *r, uint16_t y, uint16_t x,
                   uint32_t ret)
{
    push_word(m, r, 0xEDu);                           /* 0x0AD55A / 0x0AD580 / 0x0AD5BA */
    push_word(m, r, x);                               /* 0x0AD55E / 0x0AD584 / 0x0AD5BE */
    push_word(m, r, y);                               /* 0x0AD564 / 0x0AD58A / 0x0AD5C4 */
    push_long(m, r, ret);                             /* 0x0AD568 / 0x0AD58E / 0x0AD5C8 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                    /* 0x0AD56E / 0x0AD594 / 0x0AD5CE */
    return (r->sr & 1u) == 0u;
}

static int show_results(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    for (int player = 1; player >= 0; --player) {      /* 0x0AD50C, 0x0AD5DC */
        uint8_t state = rd8(m, a5 - 0x3280u + player); /* 0x0AD512 */
        uint16_t x, color, color_index;
        int spawned;

        r->d[6] = set_word(r->d[6], (uint16_t)player);
        r->d[0] = set_word(r->d[0], state);                    /* 0x0AD510-0x0AD512 */
        if (state != 2u)                              /* 0x0AD518-0x0AD51C */
            continue;
        r->a[1] = a5 - 0x36B8u + (uint32_t)player * 0x80u; /* 0x0AD520-0x0AD528 */
        color_index = (uint16_t)(rd16(m, r->a[1] + 0x6Eu) + rd16(m, r->a[1] + 0x66u)); /* 0x0AD52A-0x0AD52E */
        r->d[1] = set_word(r->d[1], color_index);
        color = rd8(m, 0x0AD4F0u + (int16_t)color_index); /* 0x0AD532-0x0AD534 */
        r->d[3] = set_word(r->d[3], color);
        x = rd16(m, 0x0AD604u + (uint32_t)player * 2u); /* 0x0AD55E / 0x0AD584 / 0x0AD5BE */
        if ((uint16_t)r->d[5] != 0u) {                /* 0x0AD538-0x0AD53A */
            uint16_t winner = (uint16_t)((r->d[5] >> player) & 1u);

            r->d[0] = set_word(r->d[0], winner);               /* 0x0AD53E-0x0AD544 */
            push_word(m, r, (uint16_t)player);         /* 0x0AD548 */
            push_long(m, r, rd32(m, 0x0AD60Cu + winner * 4u)); /* 0x0AD54A */
            push_long(m, r, 0x0AD556u);               /* 0x0AD550 */
            add_bonus(m, r);
            r->a[7] += 6u;                            /* 0x0AD556 */
            spawned = sparkle(m, r, 0x118u, x, 0x0AD56Eu);
            if (spawned < 0)
                return -1;
            if (spawned) {                            /* 0x0AD572 */
                wr16(m, r->a[3] + 4u, rd16(m, 0x0AD5F4u + winner * 2u)); /* 0x0AD574 */
                wr8(m, r->a[3] + 0xEu, (uint8_t)color); /* 0x0AD57C */
                spawned = sparkle(m, r, 0x110u, x, 0x0AD594u);
                if (spawned < 0)
                    return -1;
                if (spawned)                          /* 0x0AD598 */
                    wr16(m, r->a[3] + 4u, 0x039Eu);   /* 0x0AD59A */
            }
        }

        r->a[1] = a5 + 0x6A52u;                      /* 0x0AD5A0 */
        push_word(m, r, rd16(m, r->a[1] + (uint32_t)player * 2u)); /* 0x0AD5A4 */
        push_word(m, r, color);                       /* 0x0AD5A8 */
        r->d[1] = set_word(r->d[1], (uint16_t)(5 + player));    /* 0x0AD5AA-0x0AD5AC */
        push_word(m, r, (uint16_t)r->d[1]);           /* 0x0AD5AE */
        push_long(m, r, 0x0AD5B6u);                   /* 0x0AD5B0 */
        if (Bb_00606A(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                /* 0x0AD5B6 */
        spawned = sparkle(m, r, 0xFAu, x, 0x0AD5CEu);
        if (spawned < 0)
            return -1;
        if (spawned)                                  /* 0x0AD5D2 */
            wr16(m, r->a[3] + 4u, rd16(m, 0x0AD5FCu + (uint32_t)player * 2u)); /* 0x0AD5D4 */
    }
    r->d[6] = set_word(r->d[6], 0xFFFFu);                      /* 0x0AD5DC exhausted DBRA */
    push_long(m, r, 0x0AD5E6u);                       /* 0x0AD5E0 */
    reset_markers(m, r);
    wr16(m, a5 + 0x6A5Cu, 0x012Cu);                   /* 0x0AD5E6 */
    wr8(m, r->a[4] + 0x24u, 0x23u);                   /* 0x0AD5EC */
    r->a[7] += 4u;                                    /* 0x0AD5F2 */
    return 0;
}


/* ROM 0x0AD500: choose the winner mask after comparing the results. */
static void set_winner(f3regs_t *r, int player_two_wins)
{
    r->d[5] = set_word(r->d[5], player_two_wins ? 2u : 1u); /* 0x0AD500-0x0AD508 */
}

int Bb_0AD4A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t tick = rd8(m, a5 + 0x6A5Du);
    uint16_t stage;

    wr8(m, a5 + 0x6A5Du, (uint8_t)(tick - 1u));       /* 0x0AD4A2-0x0AD4A6 */
    if (tick == 0u) {
        uint8_t seconds = rd8(m, a5 + 0x6A5Cu);

        wr8(m, a5 + 0x6A5Du, 0x3Bu);                 /* 0x0AD4A8 */
        wr8(m, a5 + 0x6A5Cu, (uint8_t)(seconds - 1u)); /* 0x0AD4AE-0x0AD4B2 */
        if (seconds == 0u)
            goto results;
        r->d[0] = set_word(r->d[0], (uint16_t)(seconds - 1u)); /* 0x0AD4B4-0x0AD4B6 */
        push_word(m, r, (uint16_t)r->d[0]);           /* 0x0AD4BA */
        push_word(m, r, 8u);                          /* 0x0AD4BC */
        push_long(m, r, 0x0AD4C6u);                   /* 0x0AD4C0 */
        if (Bb_00606A(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                /* 0x0AD4C6 */
    }
    if ((int16_t)rd16(m, a5 + 0x6A5Au) >= 1) {       /* 0x0AD4CA-0x0AD4D0 */
        r->a[7] += 4u;                                /* 0x0AD5F2 */
        return 0;
    }

results:
    stage = rd16(m, a5 + 0x6A5Au);                    /* 0x0AD4D4-0x0AD4D8 */
    if (stage == 0u) {
        uint16_t p2 = rd16(m, a5 + 0x6A54u);         /* 0x0AD4DC */
        uint16_t p1 = rd16(m, a5 + 0x6A52u);         /* 0x0AD4E0 */

        if (p2 == p1)                                /* 0x0AD4E4 */
            r->d[5] = set_word(r->d[5], 3u);          /* 0x0AD4E6-0x0AD4EA */
        else
            set_winner(r, p2 > p1);                   /* 0x0AD500-0x0AD508 */
    } else {
        r->d[5] = set_word(r->d[5], 0u);              /* 0x0AD4EC-0x0AD4EE */
    }
    return show_results(m, r);                       /* 0x0AD50C */
}
