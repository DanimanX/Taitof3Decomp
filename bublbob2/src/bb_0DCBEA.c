/* ROM 0x0DCBEA: set up the boss tick, dispatch its phase and update the meter. */
#include "bb_auto.h"

/* ROM 0x0DCCB6: load the current round's diagonal speed. */
static void round_speed(const f3mem_t *m, f3regs_t *r)
{
    uint16_t round = rd16(m, r->a[5] + 0x1C8u);   /* 0x0DCCB6 */
    r->d[0] = set_word(r->d[0], round);
    r->d[5] = rd32(m, 0x01BCE0u + (uint32_t)(int16_t)round * 4u); /* 0x0DCCBA */
    r->a[7] += 4u;                                /* 0x0DCCC2: RTS */
}

/* ROM 0x0DDF0A: report whether there is an active player in the forward range. */
static void player_range(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    push_movem(m, r, 0x033Eu);                    /* 0x0DDF0A */
    r->d[0] = UINT32_MAX;                         /* 0x0DDF62 on a miss */
    for (unsigned i = 0; i < 4; i++) {            /* 0x0DDF0E-0x0DDF1C, 0x0DDF56-0x0DDF5E */
        if (rd8(m, a5 - 0x3280u + i) != 2u)
            continue;
        uint32_t player = a5 - 0x36B8u + 0x80u * i;
        uint16_t dx = (uint16_t)(rd16(m, player + 6u) - rd16(m, a6 + 6u));
        if (rd8(m, a6) & 2u)                     /* 0x0DDF1E-0x0DDF32 */
            dx = (uint16_t)-dx;
        if (dx >= 0x78u)                         /* 0x0DDF36-0x0DDF3E */
            continue;
        uint16_t dy = (uint16_t)(rd16(m, a6 + 0xAu) - rd16(m, player + 0xAu)); /* 0x0DDF40-0x0DDF44 */
        if (dy & 0x8000u)                       /* 0x0DDF48-0x0DDF4A */
            dy = (uint16_t)-dy;
        if ((int16_t)dy < 0x78) {                /* 0x0DDF4C-0x0DDF50 */
            r->d[0] = 0;                         /* 0x0DDF52-0x0DDF54 */
            break;
        }
    }
    r->a[7] += 32u;                               /* 0x0DDF64-0x0DDF68 */
}

/* ROM 0x0DCE74: check player range and update the attack timer. */
static int attack_timer(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    push_long(m, r, 0x0DCE78u);                  /* 0x0DCE74 */
    player_range(m, r);
    if ((uint16_t)r->d[0] != 0u) {                /* 0x0DCE78-0x0DCE7A */
        uint16_t timer = (uint16_t)(rd16(m, a6 + 0x64u) - 1u);
        wr16(m, a6 + 0x64u, timer);               /* 0x0DCE7C-0x0DCE80 */
        if (timer & 0x8000u) {
            wr16(m, a6 + 0x64u, rd16(m, a6 + 0x78u)); /* 0x0DCE82 */
            wr8(m, a5 + 0x6F2Cu, 0x1Eu);         /* 0x0DCE88 */
            wr8(m, a5 + 0x6EF6u, 0xAu);          /* 0x0DCE8E */
            wr8(m, a6 + 0x76u, rd8(m, a6 + 0x76u) | 8u); /* 0x0DCE94 */
            /* 0x0DCE9A-0x0DCEB2: uncaptured effect creation via 0x042694. */
            return -1;
        }
    }
    r->a[7] += 4u;                              /* 0x0DCEB6 */
    return 0;
}

/* ROM 0x0DCEB8: handle damage, blinking and phase completion. */
static int damage_tick(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    wr8(m, a6 + 0xEu, 0u);                      /* 0x0DCEB8 */
    if (rd8(m, a6 + 0x72u)) {                    /* 0x0DCEBC-0x0DCEC0 */
        wr8(m, a6 + 0x72u, rd8(m, a6 + 0x72u) - 1u); /* 0x0DCEC2 */
        wr8(m, a6, rd8(m, a6) ^ 4u);            /* 0x0DCEC6-0x0DCECA */
    } else {
        wr8(m, a6, rd8(m, a6) | 4u);            /* 0x0DCECC */
    }
    if (rd8(m, a6 + 3u) & 0x10u) {              /* 0x0DCED0-0x0DCED6 */
        if (!(rd8(m, a6 + 0x76u) & 2u)) {       /* 0x0DCED8-0x0DCEDE */
            wr16(m, a6 + 0x60u, rd16(m, a6 + 0x60u) - 1u); /* 0x0DCEE0 */
            wr16(m, a5 + 0x6F0Cu, rd16(m, a5 + 0x6F0Cu) - 1u); /* 0x0DCEE4 */
        }
        wr8(m, a6 + 3u, rd8(m, a6 + 3u) & ~0x10u); /* 0x0DCEE8 */
        if (!rd8(m, a6 + 0x72u))                /* 0x0DCEEE-0x0DCEF2 */
            wr8(m, a6 + 0xEu, 0x78u);           /* 0x0DCEF4 */
        wr8(m, a6 + 0x72u, 4u);                 /* 0x0DCEFA */
    }
    if ((int16_t)rd16(m, a6 + 0x60u) <= 0) {    /* 0x0DCF00-0x0DCF06 */
        /* 0x0DCF08-0x0DCF50: uncaptured transition with effect creation via 0x042694. */
        return -1;
    }
    r->a[7] += 4u;                              /* 0x0DCF54 */
    return 0;
}

/* ROM 0x0DCD2E: resolve the collision flags when moving up and right. */
static void turn_up_right(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    unsigned right = rd8(m, a6 + 1u) & 4u;   /* 0x0DCD2E-0x0DCD34 */
    unsigned top = rd8(m, a6 + 2u) & 1u;     /* 0x0DCD36-0x0DCD3C, 0x0DCD46-0x0DCD4C */
    if (right && top)
        wr8(m, a6 + 0x62u, 2u);              /* 0x0DCD3E */
    else if (top)
        wr8(m, a6 + 0x62u, 3u);              /* 0x0DCD4E */
    else if (right)
        wr8(m, a6 + 0x62u, 1u);              /* 0x0DCD56 */
    else
        r->d[2] = (r->d[2] & ~0xFFu) | (uint8_t)(r->d[2] + 1u); /* 0x0DCD5E */
    r->a[7] += 4u;                           /* 0x0DCD44/0x0DCD54/0x0DCD5C/0x0DCD60 */
}

/* ROM 0x0DCDFE: advance along the selected diagonal and update facing. */
static int move_diagonal(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], speed = r->d[5];
    push_long(m, r, speed);                        /* 0x0DCDFE */
    r->d[0] = rd8(m, a6 + 0x62u);                  /* 0x0DCE02-0x0DCE04 */
    push_long(m, r, 0x0DCE0Eu);                   /* 0x0DCE08 */
    uint32_t x = rd32(m, a6 + 6u);
    uint32_t y = rd32(m, a6 + 0xAu);
    switch (rd32(m, 0x0DCE34u + 4u * r->d[0])) {
    case 0x0DCE4Cu:                              /* 0x0DCE4C (no capture reaches it yet, not counted) */
        wr32(m, a6 + 6u, x + speed);              /* 0x0DCE4C */
        wr32(m, a6 + 0xAu, y - speed);             /* 0x0DCE50 */
        break;                                   /* 0x0DCE54 */
    case 0x0DCE56u:                              /* 0x0DCE56 (no capture reaches it yet, not counted) */
        wr32(m, a6 + 6u, x - speed);              /* 0x0DCE56 */
        wr32(m, a6 + 0xAu, y - speed);             /* 0x0DCE5A */
        break;                                   /* 0x0DCE5E */
    case 0x0DCE60u:                              /* ROM 0x0DCE60: apply diagonal velocity. */
        wr32(m, a6 + 6u, x - speed);              /* 0x0DCE60 */
        wr32(m, a6 + 0xAu, y + speed);             /* 0x0DCE64 */
        break;                                   /* 0x0DCE68 */
    case 0x0DCE6Au:                              /* 0x0DCE6A (no capture reaches it yet, not counted) */
        wr32(m, a6 + 6u, x + speed);              /* 0x0DCE6A */
        wr32(m, a6 + 0xAu, y + speed);             /* 0x0DCE6E */
        break;                                   /* 0x0DCE72 */
    default:
        return -1;
    }
    r->a[7] += 4u;                                /* 0x0DCE54/0x0DCE5E/0x0DCE68/0x0DCE72 */
    r->d[0] = rd8(m, a6 + 0x62u);                  /* 0x0DCE10-0x0DCE12 */
    uint8_t flags = rd8(m, a6 + 3u);
    if (rd16(m, 0x0DCE44u + 2u * r->d[0]))         /* 0x0DCE16-0x0DCE1E */
        wr8(m, a6 + 3u, flags | 1u);              /* 0x0DCE28 */
    else
        wr8(m, a6 + 3u, flags & ~1u);             /* 0x0DCE20-0x0DCE26 */
    r->d[5] = rd32(m, r->a[7]);                    /* 0x0DCE2E */
    r->a[7] += 8u;                                /* 0x0DCE2E/0x0DCE32 */
    return 0;
}

/* ROM 0x0DCCF8: update diagonal movement, the attack timer and damage. */
static int movement_tick(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    if (!rd8(m, a6 + 0x74u)) {                   /* 0x0DCCF8-0x0DCCFC */
        r->d[0] = rd8(m, a6 + 0x62u);            /* 0x0DCCFE-0x0DCD00 */
        push_long(m, r, 0x0DCD0Au);              /* 0x0DCD04 */
        if (rd32(m, 0x0DCD1Eu + 4u * r->d[0]) != 0x0DCD2Eu)
            return -1;
        turn_up_right(m, r);
        push_long(m, r, 0x0DCD10u);              /* 0x0DCD0C */
        if (move_diagonal(m, r) < 0)
            return -1;
        push_long(m, r, 0x0DCD14u);              /* 0x0DCD10 */
        r->a[7] += 4u;                          /* ROM 0x0DDF08: RTS */
    }
    push_long(m, r, 0x0DCD18u);                  /* 0x0DCD14 */
    if (attack_timer(m, r) < 0)
        return -1;
    push_long(m, r, 0x0DCD1Cu);                  /* 0x0DCD18 */
    if (damage_tick(m, r) < 0)
        return -1;
    r->a[7] += 4u;                              /* 0x0DCD1C */
    return 0;
}

/* ROM 0x0DCF72: advance the fall or set up the landing. */
static void fall_tick(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    if ((int16_t)rd16(m, a6 + 0xAu) > 0xD8 || (rd8(m, a6 + 2u) & 2u)) { /* 0x0DCF72-0x0DCF80 */
        wr8(m, a6 + 0x73u, rd8(m, a6 + 0x73u) + 1u); /* 0x0DCF82 */
        wr32(m, a6 + 0x26u, 0x0DC5E4u);         /* 0x0DCF86 */
        wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u)); /* 0x0DCF8E */
        wr16(m, a6 + 0x2Eu, 0u);                 /* 0x0DCF94 */
        wr8(m, a6 + 0xEu, 0xAAu);               /* 0x0DCF98 */
        wr16(m, a6 + 0x68u, 0x10u);              /* 0x0DCF9E */
        wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x80u); /* 0x0DCFA4-0x0DCFAA */
    } else {
        wr32(m, a6 + 0x6Cu, rd32(m, a6 + 0x6Cu) + 0x800u); /* 0x0DCFAC */
        r->d[0] = rd32(m, a6 + 0x6Cu);           /* 0x0DCFB4 */
        wr32(m, a6 + 0xAu, rd32(m, a6 + 0xAu) + r->d[0]); /* 0x0DCFB8 */
    }
    r->a[7] += 4u;                              /* 0x0DCFBC */
}

/* ROM 0x0DCF56: dispatch the falling phase by its substate. */
static int falling_phase(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[6] + 0x73u);           /* 0x0DCF56-0x0DCF58 */
    if (rd32(m, 0x0DCF66u + 4u * r->d[0]) != 0x0DCF72u) /* 0x0DCF5C */
        return -1;
    push_long(m, r, 0x0DCF62u);                  /* 0x0DCF5C */
    fall_tick(m, r);
    r->a[7] += 4u;                              /* 0x0DCF64 */
    return 0;
}

/* ROM 0x0DCCC4: save pre-update position and dispatch the current phase. */
static int phase_tick(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    wr32(m, a5 + 0x6E98u, rd32(m, a6 + 6u));     /* 0x0DCCC4 */
    wr32(m, a5 + 0x6E9Cu, rd32(m, a6 + 0xAu));   /* 0x0DCCCA */
    r->d[0] = rd8(m, a6 + 0x70u);                /* 0x0DCCD0-0x0DCCD2 */
    push_long(m, r, 0x0DCCDCu);                  /* 0x0DCCD6 */
    switch (rd32(m, 0x0DCCE0u + 4u * r->d[0])) {
    case 0x0DCCF8u:
        if (movement_tick(m, r) < 0)
            return -1;
        break;
    case 0x0DCF56u:
        if (falling_phase(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                              /* 0x0DCCDE */
    return 0;
}

/* ROM 0x0DDF6A: select the timer reload from the difficulty table. */
static void reload_timer(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd16(m, r->a[5] + 0x6D3Cu);       /* 0x0DDF6A-0x0DDF6C */
    wr16(m, r->a[6] + 0x78u, rd16(m, 0x0DDF7Cu + (uint32_t)(int16_t)r->d[0] * 2u)); /* 0x0DDF70 */
    r->a[7] += 4u;                              /* 0x0DDF7A */
}

/* ROM 0x0DDFBE: change phases when HP drops below the next threshold. */
static void check_threshold(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t hp = rd16(m, a6 + 0x60u);
    r->d[0] = set_word(r->d[0], hp);              /* 0x0DDFBE */
    uint16_t threshold = rd16(m, a5 + 0x6F3Au);
    uint8_t phase = rd8(m, a6 + 0x70u);
    if ((int16_t)hp < (int16_t)threshold && (int8_t)phase < 5) { /* 0x0DDFC2-0x0DDFCE */
        uint16_t step = rd16(m, a5 + 0x6EF2u);
        r->d[0] = set_word(r->d[0], step);        /* 0x0DDFD0 */
        wr16(m, a5 + 0x6F3Au, threshold - step); /* 0x0DDFD4 */
        wr8(m, a6 + 0x70u, phase + 1u);          /* 0x0DDFD8 */
        wr8(m, a6 + 0x73u, 0u);                  /* 0x0DDFDC */
        wr8(m, a6 + 0x74u, 0u);                  /* 0x0DDFE0 */
        wr8(m, a6 + 0x76u, rd8(m, a6 + 0x76u) & ~0x40u); /* 0x0DDFE4 */
        wr16(m, a6 + 0x64u, 0x40u);              /* 0x0DDFEA */
    }
    r->a[7] += 4u;                              /* 0x0DDFF0 */
}

/* ROM 0x0D1788: dispatch the meter update with the working registers saved. */
static int update_meter(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d4 = r->d[4], d5 = r->d[5];
    push_movem(m, r, 0x1F3Fu);                   /* 0x0D1788 */
    push_long(m, r, 0x0D1790u);                  /* 0x0D178C */
    Bb_0D17B0(m, r);
    r->d[0] = rd8(m, r->a[5] + 0x6F0Eu);        /* 0x0D1790-0x0D1792 */
    if (rd32(m, 0x0D17A4u + 4u * r->d[0]) != 0x0D18D6u) /* 0x0D1796 */
        return -1;
    push_long(m, r, 0x0D179Cu);                  /* 0x0D1796 */
    Bb_0D18D6(m, r);
    r->d[0] = d0; r->d[4] = d4; r->d[5] = d5;   /* 0x0D179E */
    r->a[7] += 48u;                             /* 0x0D179E-0x0D17A2 */
    return 0;
}

int Bb_0DCBEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    wr8(m, a6 + 2u, rd8(m, a6 + 2u) & ~0x58u); /* 0x0DCBEA-0x0DCBF6 */
    wr16(m, a6 + 0x16u, 6u);                     /* 0x0DCBFC */
    wr32(m, r->a[4], 0x0DCBEAu);                 /* 0x0DCC02 */
    push_long(m, r, 0x0DCC0Cu);                  /* 0x0DCC08 */
    reload_timer(m, r);
    push_long(m, r, 0x0DCC10u);                  /* 0x0DCC0C */
    round_speed(m, r);
    push_long(m, r, 0x0DCC14u);                  /* 0x0DCC10 */
    check_threshold(m, r);
    push_long(m, r, 0x0DCC18u);                  /* 0x0DCC14 */
    if (phase_tick(m, r) < 0)
        return -1;
    push_long(m, r, 0x0DCC1Cu);                  /* 0x0DCC18 */
    r->a[7] += 4u;                              /* ROM 0x0DE0B4: RTS */
    push_long(m, r, 0x0DCC22u);                  /* 0x0DCC1C */
    if (update_meter(m, r) < 0)
        return -1;
    r->a[7] += 4u;                              /* 0x0DCC22 */
    return 0;
}
