/* ROM 0x0DCCC4: save the boss position, then dispatch the active phase. */
#include "bb_auto.h"

static void turn_diagonal(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    unsigned direction = r->d[0];
    unsigned side_mask = (direction == 0u || direction == 3u) ? 4u : 8u;
    unsigned vertical_mask = (direction < 2u) ? 1u : 2u;
    /* ROM 0x0DCD2E: up-right (0x0DCD2E-0x0DCD60). */
    /* ROM 0x0DCD62: up-left (0x0DCD62-0x0DCD94). */
    /* ROM 0x0DCD96: down-left (0x0DCD96-0x0DCDC8). */
    /* ROM 0x0DCDCA: down-right (0x0DCDCA-0x0DCDFC). */
    unsigned side = (rd8(m, a6 + 1u) & side_mask) != 0u;
    unsigned vertical = (rd8(m, a6 + 2u) & vertical_mask) != 0u;
    if (side || vertical)
        wr8(m, a6 + 0x62u, direction ^ side ^ (vertical ? 3u : 0u));
    else
        r->d[2] = (r->d[2] & ~0xFFu) | (uint8_t)(r->d[2] + 1u);
    r->a[7] += 4u;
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
    case 0x0DCE4Cu:                              /* ROM 0x0DCE4C: apply diagonal velocity. */
        wr32(m, a6 + 6u, x + speed);              /* 0x0DCE4C */
        wr32(m, a6 + 0xAu, y - speed);             /* 0x0DCE50 */
        break;                                   /* 0x0DCE54 */
    case 0x0DCE56u:                              /* ROM 0x0DCE56: apply diagonal velocity. */
        wr32(m, a6 + 6u, x - speed);              /* 0x0DCE56 */
        wr32(m, a6 + 0xAu, y - speed);             /* 0x0DCE5A */
        break;                                   /* 0x0DCE5E */
    case 0x0DCE60u:                              /* ROM 0x0DCE60: apply diagonal velocity. */
        wr32(m, a6 + 6u, x - speed);              /* 0x0DCE60 */
        wr32(m, a6 + 0xAu, y + speed);             /* 0x0DCE64 */
        break;                                   /* 0x0DCE68 */
    case 0x0DCE6Au:                              /* ROM 0x0DCE6A: apply diagonal velocity. */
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

/* ROM 0x042694: dispatch the boss effects with the no-extra-arguments frame. */
static int spawn_effect(const f3mem_t *m, f3regs_t *r, uint16_t effect, uint32_t ret)
{
    uint32_t parent = r->a[6];
    push_word(m, r, 0u);
    push_long(m, r, rd32(m, parent + 6u));
    push_long(m, r, rd32(m, parent + 0xAu));
    push_long(m, r, parent);
    push_word(m, r, effect);
    push_long(m, r, ret);
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x471Fu);                   /* 0x042694 */
    uint32_t table = 0x0426DEu + (uint32_t)effect * 8u;
    r->a[6] = parent;                            /* 0x042698 */
    r->d[0] = set_word(r->d[0], effect);           /* 0x04269C */
    r->a[0] = table + 4u;                         /* 0x0426A0-0x0426A4 */
    r->a[1] = rd32(m, table);                     /* 0x0426A4 */
    r->d[1] = rd32(m, sp + 0xEu);                 /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 0xAu);                 /* 0x0426AA */
    r->a[2] = sp + 0x14u;                        /* 0x0426AE-0x0426B6 */
    r->d[4] = set_word(r->d[4], 0x12u);            /* 0x0426B2 */
    r->d[3] = set_word(r->d[3], 0xFFFFu);          /* 0x0426B6-0x0426BA */
    push_long(m, r, parent);                     /* 0x0426C8 */
    push_long(m, r, r->a[1]);                    /* 0x0426CA */
    push_long(m, r, r->d[1]);                    /* 0x0426CC */
    push_long(m, r, r->d[2]);                    /* 0x0426CE */
    push_word(m, r, effect);                    /* 0x0426D0 */
    push_long(m, r, 0x0426D6u);                  /* 0x0426D2 */
    int result;
    switch (rd32(m, table + 4u)) {
    case 0x0C3EFEu: result = Bb_0C3EFE(m, r); break;
    case 0x0C5018u: result = Bb_0C5018(m, r); break;
    case 0x0C831Eu: result = Bb_0C831E(m, r); break;
    default: return -1;
    }
    if (result < 0)
        return -1;
    r->a[7] += 0x12u;                            /* 0x0426D6 */
    for (unsigned i = 0; i < 5u; i++)             /* 0x0426D8 */
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    for (unsigned i = 0; i < 3u; i++)
        r->a[i] = rd32(m, r->a[7] + 20u + 4u * i);
    r->a[6] = rd32(m, r->a[7] + 32u);
    r->a[7] += 40u;                              /* 0x0426D8-0x0426DC */
    r->a[7] += 16u;                              /* caller discards arguments */
    return 0;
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
            if (spawn_effect(m, r, 0x17u, 0x0DCEB2u) < 0) /* 0x0DCE9A-0x0DCEB2 */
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
        wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x80u); /* 0x0DCF08 */
        wr8(m, a6 + 0x70u, rd8(m, a6 + 0x70u) + 1u); /* 0x0DCF0E */
        wr8(m, a6 + 0xEu, 0u);                   /* 0x0DCF12 */
        wr8(m, a6, rd8(m, a6) | 4u);             /* 0x0DCF16 */
        wr32(m, a6 + 0x26u, 0x0DC5B8u);         /* 0x0DCF1A */
        wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u)); /* 0x0DCF22 */
        wr16(m, a6 + 0x2Eu, 0u);                 /* 0x0DCF28 */
        if (spawn_effect(m, r, 0x5Eu, 0x0DCF44u) < 0) /* 0x0DCF2C-0x0DCF44 */
            return -1;
        wr32(m, a6 + 0x68u, 0u);                 /* 0x0DCF48 */
        wr32(m, a6 + 0x6Cu, 0u);                 /* 0x0DCF4C */
        wr8(m, a6 + 0x73u, 0u);                  /* 0x0DCF50 */
    }
    r->a[7] += 4u;                              /* 0x0DCF54 */
    return 0;
}

/* ROM 0x0DCCF8: update diagonal movement, the attack timer and damage. */
static int movement_tick(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    if (!rd8(m, a6 + 0x74u)) {                   /* 0x0DCCF8-0x0DCCFC */
        r->d[0] = rd8(m, a6 + 0x62u);            /* 0x0DCCFE-0x0DCD00 */
        push_long(m, r, 0x0DCD0Au);              /* 0x0DCD04 */
        if (r->d[0] >= 4u)
            return -1;
        turn_diagonal(m, r);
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

static void set_animation(const f3mem_t *m, uint32_t a6, uint32_t animation)
{
    wr32(m, a6 + 0x26u, animation);
    wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));
    wr16(m, a6 + 0x2Eu, 0u);
}

/* ROM 0x0DCF56: dispatch the fall, landing pause and bounce. */
static int fall_phase(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    r->d[0] = rd8(m, a6 + 0x73u);                   /* 0x0DCF56-0x0DCF58 */
    push_long(m, r, 0x0DCF62u);                     /* 0x0DCF5C */
    switch (rd32(m, 0x0DCF66u + 4u * r->d[0])) {
    case 0x0DCF72u:                                /* ROM 0x0DCF72: fall and land. */
        if ((int16_t)rd16(m, a6 + 0xAu) > 0xD8 || (rd8(m, a6 + 2u) & 2u)) { /* 0x0DCF72-0x0DCF80 */
            wr8(m, a6 + 0x73u, rd8(m, a6 + 0x73u) + 1u); /* 0x0DCF82 */
            set_animation(m, a6, 0x0DC5E4u);        /* 0x0DCF86-0x0DCF94 */
            wr8(m, a6 + 0xEu, 0xAAu);              /* 0x0DCF98 */
            wr16(m, a6 + 0x68u, 0x10u);             /* 0x0DCF9E */
            wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x80u); /* 0x0DCFA4-0x0DCFAA */
        } else {
            wr32(m, a6 + 0x6Cu, rd32(m, a6 + 0x6Cu) + 0x800u); /* 0x0DCFAC */
            r->d[0] = rd32(m, a6 + 0x6Cu);          /* 0x0DCFB4 */
            wr32(m, a6 + 0xAu, rd32(m, a6 + 0xAu) + r->d[0]); /* 0x0DCFB8 */
        }
        break;                                     /* 0x0DCFBC */
    case 0x0DCFBEu:                                /* landing pause */
        wr16(m, a6 + 0x68u, rd16(m, a6 + 0x68u) - 1u); /* 0x0DCFBE */
        if (rd16(m, a6 + 0x68u) & 0x8000u) {       /* 0x0DCFC2 */
            wr8(m, a6 + 0x73u, rd8(m, a6 + 0x73u) + 1u); /* 0x0DCFC4 */
            wr32(m, a6 + 0x68u, 0x10000u);         /* 0x0DCFC8 */
            if (rd8(m, a6 + 3u) & 1u)              /* 0x0DCFD0-0x0DCFD6 */
                wr32(m, a6 + 0x68u, 0u - rd32(m, a6 + 0x68u)); /* 0x0DCFD8 */
            wr32(m, a6 + 0x6Cu, 0xA0000u);         /* 0x0DCFDC */
        }
        break;                                     /* 0x0DCFE4 */
    case 0x0DCFE6u: {                              /* bounce */
        wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 0x40u); /* 0x0DCFE6 */
        wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x40u); /* 0x0DCFEC */
        if ((int16_t)rd16(m, a6 + 0xAu) >= 0x108) { /* 0x0DCFF2-0x0DCFF8 */
            wr8(m, a6 + 0x70u, rd8(m, a6 + 0x70u) + 1u); /* 0x0DCFFA */
            wr8(m, a6 + 0x73u, 0u);                /* 0x0DCFFE */
            wr32(m, a6 + 0x68u, 0u);               /* 0x0DD002 */
            wr32(m, a6 + 0x6Cu, 0u);               /* 0x0DD006-0x0DD00A */
        } else {
            uint32_t vx = rd32(m, a6 + 0x68u);
            unsigned wall = vx & 0x80000000u ? 8u : 4u; /* 0x0DD00C-0x0DD026 */
            if (rd8(m, a6 + 1u) & wall)
                wr32(m, a6 + 0x68u, 0u - vx);     /* 0x0DD01A/0x0DD028 */
            r->d[0] = rd32(m, a6 + 0x68u);         /* 0x0DD02C */
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[0]); /* 0x0DD030 */
            wr32(m, a6 + 0x6Cu, rd32(m, a6 + 0x6Cu) - 0x4000u); /* 0x0DD034 */
            r->d[0] = rd32(m, a6 + 0x6Cu);         /* 0x0DD03C */
            wr32(m, a6 + 0xAu, rd32(m, a6 + 0xAu) - r->d[0]); /* 0x0DD040 */
        }
        break;                                     /* 0x0DD044 */
    }
    default:
        return -1;
    }
    r->a[7] += 8u;                                 /* substate RTS and 0x0DCF64 */
    return 0;
}

/* ROM 0x0DD046: dispatch the crossing and re-entry movements. */
static int return_phase(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x80u);     /* 0x0DD046 */
    r->d[0] = rd8(m, a6 + 0x73u);                  /* 0x0DD04C-0x0DD04E */
    push_long(m, r, 0x0DD058u);                    /* 0x0DD052 */
    uint32_t target = rd32(m, 0x0DD05Cu + 4u * r->d[0]);
    if (target == 0x0DD06Cu) {
        /* 0x0DD06C (no capture reaches it yet, not counted): 0x0DD082 calls
         * 0x0DC7EE, which reaches Line-A at 0x0DC8E0. */
        return -1;
    }
    wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 0x40u);    /* 0x0DD0D4/0x0DD100/0x0DD132 */
    wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x40u);    /* 0x0DD0DA/0x0DD106/0x0DD138 */
    if (target == 0x0DD0D4u || target == 0x0DD100u) {
        /* ROM 0x0DD0D4: cross horizontally (0x0DD0E0-0x0DD0FE). */
        /* ROM 0x0DD100: cross vertically (0x0DD10C-0x0DD130). */
        uint32_t axis = a6 + (target == 0x0DD0D4u ? 6u : 0xAu);
        uint16_t coordinate = (uint16_t)(rd16(m, axis) + 8u);
        wr16(m, axis, coordinate);
        if ((int16_t)coordinate >= (target == 0x0DD0D4u ? 0x1A8 : 0x160)) {
            wr8(m, a6 + 0x73u, rd8(m, a6 + 0x73u) + 1u);
            wr16(m, a6 + 6u, 0xA0u);
            wr16(m, a6 + 0xAu, 0xFFF0u);
            if (target == 0x0DD100u)
                wr16(m, a6 + 0x5Au, 0xB0u);       /* 0x0DD12A */
        }
    } else if (target == 0x0DD132u) {              /* ROM 0x0DD132: descend to the target height. */
        wr32(m, a6 + 0xAu, rd32(m, a6 + 0xAu) + 0x8000u); /* 0x0DD13E */
        r->d[0] = rd16(m, a6 + 0x5Au);            /* 0x0DD146-0x0DD148 */
        if (r->d[0] == rd16(m, a6 + 0xAu)) {      /* 0x0DD14C-0x0DD150 */
            wr8(m, a6 + 0x73u, 0u);              /* 0x0DD152 */
            wr8(m, a6 + 0x70u, rd8(m, a6 + 0x70u) + 1u); /* 0x0DD156 */
            wr8(m, a6 + 1u, rd8(m, a6 + 1u) & ~0x80u); /* 0x0DD15A */
            wr8(m, a6 + 3u, rd8(m, a6 + 3u) & ~0x40u); /* 0x0DD160 */
            wr8(m, a6 + 2u, rd8(m, a6 + 2u) & ~0x40u); /* 0x0DD166 */
        }                                        /* 0x0DD16C */
    } else {
        return -1;
    }
    r->a[7] += 8u;                                /* substate RTS and 0x0DD05A */
    return 0;
}

/* ROM 0x0DDA26: blink on damage and initiate defeat after the last hit. */
static void late_damage(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t mode = rd8(m, a6 + 0x76u);
    wr8(m, a6 + 0xEu, mode & 1u ? 0xAEu : 0xAAu); /* 0x0DDA26-0x0DDA36 */
    if (rd8(m, a6 + 0x72u)) {                     /* 0x0DDA3C-0x0DDA40 */
        wr8(m, a6 + 0x72u, rd8(m, a6 + 0x72u) - 1u); /* 0x0DDA42 */
        wr8(m, a6, rd8(m, a6) ^ 4u);             /* 0x0DDA46-0x0DDA4A */
    } else {
        wr8(m, a6, rd8(m, a6) | 4u);             /* 0x0DDA4C */
    }
    if (rd8(m, a6 + 3u) & 0x10u) {               /* 0x0DDA50-0x0DDA56 */
        if (!(mode & 2u)) {                      /* 0x0DDA58-0x0DDA5E */
            wr16(m, a6 + 0x60u, rd16(m, a6 + 0x60u) - 1u); /* 0x0DDA60 */
            wr16(m, a5 + 0x6F0Cu, rd16(m, a5 + 0x6F0Cu) - 1u); /* 0x0DDA64 */
        }
        wr8(m, a6 + 3u, rd8(m, a6 + 3u) & ~0x10u); /* 0x0DDA68 */
        if (!rd8(m, a6 + 0x72u))                 /* 0x0DDA6E-0x0DDA72 */
            wr8(m, a6 + 0xEu, 0x78u);            /* 0x0DDA74 */
        wr8(m, a6 + 0x72u, 4u);                  /* 0x0DDA7A */
    }
    if ((int16_t)rd16(m, a6 + 0x60u) <= 0) {      /* 0x0DDA80-0x0DDA86 */
        wr32(m, r->a[4], 0x0DCC24u);            /* 0x0DDA88 */
        set_animation(m, a6, 0x0DC668u);         /* 0x0DDA8E-0x0DDA9E */
        wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x20u); /* 0x0DDAA2 */
        wr8(m, a6 + 0x70u, 0u);                  /* 0x0DDAA8 */
        wr8(m, a6 + 0x73u, 0u);                  /* 0x0DDAAC */
        wr8(m, a6 + 0xEu, 0xACu);                /* 0x0DDAB0 */
    }
    r->a[7] += 4u;                               /* 0x0DDAB6 */
}

static void save_position(const f3mem_t *m, const f3regs_t *r)
{
    wr32(m, r->a[5] + 0x6E98u, rd32(m, r->a[6] + 6u));
    wr32(m, r->a[5] + 0x6E9Cu, rd32(m, r->a[6] + 0xAu));
}

/* ROM 0x0DD16E: dispatch the recovery phase. */
/* ROM 0x0DD3AC: dispatch the next attack phase. */
/* ROM 0x0DD6D0: dispatch the final attack phase. */
static int late_phase(const f3mem_t *m, f3regs_t *r, unsigned phase)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    if (phase == 4u) {
        /* ROM 0x0DD5AC: select an attack parameter from difficulty. */
        push_long(m, r, 0x0DD3B0u);               /* 0x0DD3AC */
        r->d[0] = rd16(m, a5 + 0x6D3Cu);         /* 0x0DD5AC-0x0DD5AE */
        wr8(m, a5 + 0x6F3Du, rd8(m, 0x0DD5BAu + (uint32_t)(int16_t)r->d[0])); /* 0x0DD5B2 */
        r->a[7] += 4u;                           /* 0x0DD5B8 */
    }
    if (phase == 5u)
        wr8(m, a6 + 0x76u, rd8(m, a6 + 0x76u) | 1u); /* 0x0DD6D0 */

    if (rd8(m, a6 + 0x76u) & 0x40u) {            /* 0x0DD16E-0x0DD174/0x0DD3B0-0x0DD3B6/0x0DD6D6-0x0DD6DC */
        static const uint32_t dispatch_ret[] = {0x0DD17Au, 0x0DD3BCu, 0x0DD6E2u};
        static const uint32_t substate_ret[] = {0x0DD23Au, 0x0DD5E6u, 0x0DD75Eu};
        static const uint32_t table[] = {0x0DD23Eu, 0x0DD5EAu, 0x0DD762u};
        unsigned index = phase - 3u;
        push_long(m, r, dispatch_ret[index]);    /* 0x0DD176/0x0DD3B8/0x0DD6DE */
        /* ROM 0x0DD22E: dispatch recovery substate. */
        /* ROM 0x0DD5DA: dispatch attack substate. */
        /* ROM 0x0DD752: dispatch final attack substate. */
        r->d[0] = rd8(m, a6 + 0x74u);            /* 0x0DD22E-0x0DD230/0x0DD5DA-0x0DD5DC/0x0DD752-0x0DD754 */
        push_long(m, r, substate_ret[index]);    /* 0x0DD234/0x0DD5E0/0x0DD758 */
        uint32_t target = rd32(m, table[index] + 4u * r->d[0]);
        if (target != 0x0DD24Eu && target != 0x0DD5FAu && target != 0x0DD786u)
            return -1;
        /* ROM 0x0DD24E: start recovery animation. */
        /* ROM 0x0DD5FA: start attack animation and save position. */
        /* ROM 0x0DD786: start final attack animation. */
        set_animation(m, a6, 0x0DC674u);         /* 0x0DD24E-0x0DD25C/0x0DD5FA-0x0DD608/0x0DD786-0x0DD794 */
        if (target == 0x0DD5FAu)
            save_position(m, r);                /* 0x0DD60C-0x0DD612 */
        wr8(m, a6 + 0x74u, rd8(m, a6 + 0x74u) + 1u); /* 0x0DD260/0x0DD618/0x0DD798 */
        r->a[7] += 8u;                           /* 0x0DD264/0x0DD61C/0x0DD79C, 0x0DD23C/0x0DD5E8/0x0DD760 */
    } else {
        static const uint32_t substate_ret[] = {0x0DD188u, 0x0DD3CAu, 0x0DD6F0u};
        static const uint32_t table[] = {0x0DD190u, 0x0DD3D2u, 0x0DD704u};
        unsigned index = phase - 3u;
        r->d[0] = rd8(m, a6 + 0x73u);           /* 0x0DD17C-0x0DD17E/0x0DD3BE-0x0DD3C0/0x0DD6E4-0x0DD6E6 */
        push_long(m, r, substate_ret[index]);   /* 0x0DD182/0x0DD3C4/0x0DD6EA */
        uint32_t target = rd32(m, table[index] + 4u * r->d[0]);
        if (target == 0x0DD19Cu) {              /* ROM 0x0DD19C: rise to the recovery height. */
            uint16_t y = (uint16_t)(rd16(m, a6 + 0xAu) - 1u);
            wr16(m, a6 + 0xAu, y);              /* 0x0DD19C */
            if ((int16_t)y <= 0x98) {           /* 0x0DD1A0-0x0DD1A6 */
                wr8(m, a6 + 0x73u, rd8(m, a6 + 0x73u) + 1u); /* 0x0DD1A8 */
                wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x20u); /* 0x0DD1AC */
                wr16(m, a6 + 0x64u, rd16(m, a6 + 0x78u)); /* 0x0DD1B2 */
                set_animation(m, a6, 0x0DC6A4u); /* 0x0DD1B8-0x0DD1C6 */
            }                                   /* 0x0DD1CA */
        } else if (target == 0x0DD3E6u) {       /* ROM 0x0DD3E6: initialize the next attack. */
            wr8(m, a6 + 0x62u, 0u);             /* 0x0DD3E6 */
            wr8(m, a5 + 0x6F3Cu, 1u);           /* 0x0DD3EA */
            if (rd8(m, a6) & 2u) {              /* 0x0DD3F0-0x0DD3F4 */
                wr8(m, a6 + 0x62u, 0x80u);      /* 0x0DD3F6 */
                wr8(m, a5 + 0x6F3Cu, 0u);       /* 0x0DD3FC */
            }
            set_animation(m, a6, 0x0DC674u);    /* 0x0DD400-0x0DD40E */
            wr16(m, a6 + 0x64u, rd16(m, a6 + 0x78u)); /* 0x0DD412 */
            wr8(m, a6 + 0x73u, rd8(m, a6 + 0x73u) + 1u); /* 0x0DD418 */
        } else {
            return -1;
        }
        r->a[7] += 4u;                          /* 0x0DD1CA/0x0DD41C */
    }
    static const uint32_t damage_ret[] = {0x0DD18Eu, 0x0DD3D0u, 0x0DD6F6u};
    push_long(m, r, damage_ret[phase - 3u]);     /* 0x0DD18A/0x0DD3CC/0x0DD6F2 */
    late_damage(m, r);
    if (phase == 5u)
        save_position(m, r);                    /* 0x0DD6F6-0x0DD6FC */
    r->a[7] += 4u;                               /* 0x0DD18E/0x0DD3D0/0x0DD702 */
    return 0;
}

int Bb_0DCCC4(const f3mem_t *m, f3regs_t *r)
{
    save_position(m, r);                          /* 0x0DCCC4-0x0DCCCA */
    r->d[0] = rd8(m, r->a[6] + 0x70u);            /* 0x0DCCD0-0x0DCCD2 */
    push_long(m, r, 0x0DCCDCu);                   /* 0x0DCCD6 */
    int result;
    switch (rd32(m, 0x0DCCE0u + 4u * r->d[0])) {
    case 0x0DCCF8u: result = movement_tick(m, r); break;
    case 0x0DCF56u: result = fall_phase(m, r); break;
    case 0x0DD046u: result = return_phase(m, r); break;
    case 0x0DD16Eu: result = late_phase(m, r, 3u); break;
    case 0x0DD3ACu: result = late_phase(m, r, 4u); break;
    case 0x0DD6D0u: result = late_phase(m, r, 5u); break;
    default: return -1;
    }
    if (result < 0)
        return -1;
    r->a[7] += 4u;                                /* 0x0DCCDE */
    return 0;
}
