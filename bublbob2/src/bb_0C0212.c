/* ROM 0x0C0212: run the enemy movement state and select the next tick handler. */
/* Fixed: 0x0C06D2 pushes movem.l d0-d5/a0-a1 on every call, not only in its branch. */
#include "bb_auto.h"

#include <stdbool.h>

static void set_bits(const f3mem_t *m, uint32_t addr, uint8_t mask)
{
    wr8(m, addr, rd8(m, addr) | mask);
}

static void clear_bits(const f3mem_t *m, uint32_t addr, uint8_t mask)
{
    wr8(m, addr, rd8(m, addr) & (uint8_t)~mask);
}

/* ROM 0x002160: return map[row * 36 + col] in the caller's stack word. */
static uint8_t map_cell(const f3mem_t *m, f3regs_t *r, uint16_t col,
                        uint16_t row, uint32_t ret)
{
    uint32_t sp = r->a[7], map = r->a[5] - 0xAD8u;
    push_word(m, r, col);
    push_word(m, r, row);
    push_word(m, r, 0u);
    push_long(m, r, map);
    push_long(m, r, ret);
    push_long(m, r, r->a[0]);                                       /* 0x002160 */
    push_long(m, r, r->d[0]);
    uint16_t offset = (uint16_t)(rd16(m, r->a[7] + 0x12u) * 36u +
                                 rd16(m, r->a[7] + 0x14u));          /* 0x002168–0x002170 */
    uint8_t cell = rd8(m, rd32(m, r->a[7] + 0x0Cu) +
                           (uint32_t)(int32_t)(int16_t)offset);      /* 0x002164, 0x002174–0x002178 */
    wr16(m, r->a[7] + 0x10u, cell);                                 /* 0x00217C */
    r->a[7] = sp;                                                   /* 0x002180–0x002184 and argument cleanup */
    return cell;
}

/* Shared floor probe at 0x0C0292–0x0C031C and 0x0C04DC–0x0C0566. */
static void probe_along_floor(const f3mem_t *m, f3regs_t *r,
                              uint32_t return_right, uint32_t return_left)
{
    uint32_t a6 = r->a[6];
    bool left = rd8(m, a6 + 0x62u) != 0u;                           /* 0x0C0292–0x0C0296, 0x0C04DC–0x0C04E0 */
    if (!(rd8(m, a6 + 1u) & (left ? 8u : 4u))) {                   /* 0x0C0298–0x0C029E, 0x0C02DE–0x0C02E4, 0x0C04E2–0x0C04E8, 0x0C0528–0x0C052E */
        uint16_t row = (uint16_t)((rd16(m, a6 + 10u) >> 3) - 1u);
        r->d[3] = set_word(r->d[3], row);                           /* 0x0C02A0–0x0C02A6, 0x0C02E6–0x0C02EC, 0x0C04EA–0x0C04F0, 0x0C0530–0x0C0536 */
        r->d[2] = 1u;                                               /* 0x0C02A8, 0x0C02EE, 0x0C04F2, 0x0C0538 */
        for (int i = 1; i >= 0; --i) {
            uint16_t col = (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u + (left ? -i : i));
            r->d[1] = set_word(r->d[1], col);                       /* 0x0C02AA–0x0C02B4, 0x0C02F0–0x0C02FA, 0x0C04F4–0x0C04FE, 0x0C053A–0x0C0544 */
            uint8_t tile = map_cell(m, r, col, row, left ? return_left : return_right); /* 0x0C02B6–0x0C02CA, 0x0C02FC–0x0C0310, 0x0C0500–0x0C0514, 0x0C0546–0x0C055A */
            r->d[1] = set_word(r->d[1], tile);
            if (!tile)                                             /* 0x0C02CE–0x0C02D0, 0x0C0314–0x0C0316, 0x0C0518–0x0C051A, 0x0C055E–0x0C0560 */
                return;
            r->d[2] = (uint16_t)(i - 1);                            /* 0x0C02D2, 0x0C0318, 0x0C051C, 0x0C0562 */
        }
    }
    wr8(m, a6 + 0x62u, left ? 0u : 1u);                             /* 0x0C02D6–0x0C02DC, 0x0C031C, 0x0C0520–0x0C0526, 0x0C0566 */
}
/* ROM 0x0C06D2: consume the map-width check and select state 2 in narrow spaces. */
static void check_width(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], sp = r->a[7];
    /* 0x0C06D2 movem.l d0-d5/a0-a1,-(a7): unconditional entry frame */
    push_movem(m, r, 0x033Fu);
    if (rd8(m, a6 + 0x6Cu) & 8u) {                                 /* 0x0C06D6–0x0C06DC */
        clear_bits(m, a6 + 0x6Cu, 8u);                              /* 0x0C06E0 */
        unsigned width = 0;                                        /* 0x0C06E6 */
        int16_t col = (int16_t)((rd16(m, a6 + 6u) >> 3) - 2u);      /* 0x0C06E8–0x0C06EE */
        uint16_t row = (uint16_t)((rd16(m, a6 + 10u) >> 3) - 1u);   /* 0x0C06F2–0x0C06F8 */
        do {
            r->d[0] = set_word(r->d[0], row);
            if (map_cell(m, r, (uint16_t)col, row, 0x0C070Au))      /* 0x0C06F0–0x0C0714 */
                break;
            ++width;                                               /* 0x0C0718 */
        } while (++col <= 0x24);                                    /* 0x0C0716, 0x0C071A–0x0C0720 */
        col = (int16_t)((rd16(m, a6 + 6u) >> 3) - 2u);             /* 0x0C0722–0x0C0728 */
        do {
            r->d[0] = set_word(r->d[0], row);
            if (map_cell(m, r, (uint16_t)col, row, 0x0C0744u))      /* 0x0C072A–0x0C074E */
                break;
            ++width;                                               /* 0x0C0752 */
        } while (--col >= 0);                                       /* 0x0C0750, 0x0C0754–0x0C0758 */
        if (width < 5u)                                             /* 0x0C075A–0x0C075E */
            wr8(m, a6 + 0x63u, 2u);                                 /* 0x0C0760 */
    }
    r->d[0] = rd32(m, r->a[7]);                                     /* 0x0C0766 movem.l (a7)+,d0-d5/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[1] = rd32(m, r->a[7] + 28u);
    r->a[7] = sp + 4u;                                              /* 0x0C076A rts */
}

static bool turn_at_wall(const f3mem_t *m, uint32_t a6)
{
    bool left = rd8(m, a6 + 0x62u) != 0u;                           /* 0x0C0376–0x0C037A, 0x0C03BC–0x0C03C0 */
    if (!(rd8(m, a6 + 1u) & (left ? 8u : 4u)))                     /* 0x0C037C–0x0C0382, 0x0C0390–0x0C0396, 0x0C03C2–0x0C03C8, 0x0C03D6–0x0C03DC */
        return false;
    wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) + 1u));        /* 0x0C0384, 0x0C0398, 0x0C03CA, 0x0C03DE */
    wr8(m, a6 + 0x62u, left ? 0u : 1u);                             /* 0x0C0388–0x0C038E, 0x0C039C, 0x0C03CE–0x0C03D4, 0x0C03E2–0x0C03E6 */
    return true;
}
/* ROM 0x0C0376: handle repeated turns while at or above the target height. */
static void track_turns(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    turn_at_wall(m, a6);                                           /* 0x0C0376–0x0C039C */
    if ((int8_t)rd8(m, a6 + 0x65u) > 5) {                          /* 0x0C03A0–0x0C03A6 */
        uint8_t timer = (uint8_t)(rd8(m, a6 + 0x6Du) - 1u);
        wr8(m, a6 + 0x6Du, timer);                                  /* 0x0C03A8 */
        if (timer & 0x80u) {                                       /* 0x0C03AC */
            set_bits(m, a6 + 0x6Cu, 4u);                             /* 0x0C03AE */
            wr8(m, a6 + 0x6Du, 0x7Fu);                              /* 0x0C03B4 */
        }
    }
    r->a[7] += 4u;                                                  /* 0x0C03BA */
}
/* ROM 0x0C03BC: look for a route upward after checking for a wall turn. */
static void seek_above(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    bool inspect_turns = turn_at_wall(m, a6);                       /* 0x0C03BC–0x0C03E6 */
    uint16_t y = rd16(m, a6 + 10u);
    if (!inspect_turns && (int16_t)y > 0x38) {                      /* 0x0C03E8–0x0C03EE */
        uint16_t col = (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u);
        r->d[1] = set_word(r->d[1], col);                           /* 0x0C03F2–0x0C03F8 */
        r->d[2] = set_word(r->d[2], 4u);                             /* 0x0C03FA */
        for (int i = 4; i >= 0; --i) {
            uint16_t row = (uint16_t)((y >> 3) - 2u - i);
            r->d[0] = set_word(r->d[0], row);                        /* 0x0C03FE–0x0C040A */
            uint8_t tile = map_cell(m, r, col, row, 0x0C041Au);      /* 0x0C040C–0x0C041E */
            r->d[0] = set_word(r->d[0], tile);
            if (tile == 0u) {                                      /* 0x0C0422–0x0C0424 */
                uint8_t timer = (uint8_t)(rd8(m, a6 + 0x6Du) - 1u);
                wr8(m, a6 + 0x6Du, timer);                          /* 0x0C042E */
                if (timer & 0x80u) {                               /* 0x0C0432 */
                    set_bits(m, a6 + 0x6Cu, 4u);                     /* 0x0C0434 */
                    wr8(m, a6 + 0x6Du, 0x7Fu);                      /* 0x0C043A–0x0C0440 */
                } else {
                    inspect_turns = true;
                }
                break;
            }
            r->d[2] = set_word(r->d[2], (uint16_t)(i - 1));          /* 0x0C0426–0x0C042A */
        }
    }
    if (inspect_turns && (int8_t)rd8(m, a6 + 0x65u) > 5) {          /* 0x0C0442–0x0C0448 */
        set_bits(m, a6 + 0x6Cu, 4u);                                 /* 0x0C044A */
        wr8(m, a6 + 0x6Du, 0x7Fu);                                  /* 0x0C0450 */
    }
    r->a[7] += 4u;                                                  /* 0x0C0456 */
}
/* ROM 0x0C034E: reset the turn counter on height changes and choose a target-height handler. */
static void track_target_height(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    r->a[0] = rd32(m, a6 + 0x7Cu);                                 /* 0x0C034E */
    uint16_t y = rd16(m, a6 + 10u);
    r->d[1] = set_word(r->d[1], rd16(m, a6 + 0x66u));               /* 0x0C0352 */
    if ((uint16_t)r->d[1] != y)                                    /* 0x0C0356–0x0C035A */
        wr8(m, a6 + 0x65u, 0u);                                     /* 0x0C035C */
    r->d[1] = set_word(r->d[1], y);                                 /* 0x0C0360 */
    if (y > rd16(m, r->a[0] + 10u)) {                              /* 0x0C0364–0x0C0368 */
        push_long(m, r, 0x0C0374u);                                 /* 0x0C0370 */
        seek_above(m, r);
    } else {
        push_long(m, r, 0x0C036Eu);                                 /* 0x0C036A */
        track_turns(m, r);
    }
    r->a[7] += 4u;                                                  /* 0x0C036E, 0x0C0374 */
}
/* ROM 0x0C0260: load movement speed and mirror the facing flag. */
static void load_speed(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t speed = rd16(m, a6 + 0x4Cu);
    r->d[0] = set_word(r->d[0], speed);                             /* 0x0C0260 */
    r->d[5] = rd32(m, 0x01BCE0u + (uint32_t)(int32_t)(int16_t)speed * 4u); /* 0x0C0264 */
    if (rd8(m, a6 + 0x62u)) {                                      /* 0x0C026C–0x0C0270 */
        wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 1u);                    /* 0x0C027A */
    } else {
        wr8(m, a6 + 3u, rd8(m, a6 + 3u) & 0xFEu);                 /* 0x0C0272–0x0C0278 */
    }
    r->a[7] += 4u;                                                  /* 0x0C0280 */
}

/* ROM 0x0C0282: walk along the platform and turn when the route is blocked. */
static void walk_step(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    push_long(m, r, 0x0C0286u);                                    /* 0x0C0282 */
    check_width(m, r);
    clear_bits(m, a6 + 0x6Cu, 1u);                                  /* 0x0C0286 */
    set_bits(m, a6 + 0x6Cu, 2u);                                    /* 0x0C028C */
    probe_along_floor(m, r, 0x0C02C6u, 0x0C030Cu);                  /* 0x0C0292–0x0C031C */
    r->a[7] += 4u;                                                  /* 0x0C0320 */
}

/* ROM 0x0C0322: time the pursuit and return to walking after it expires. */
static void pursuit_step(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    set_bits(m, a6 + 0x6Cu, 2u);                                    /* 0x0C0322 */
    clear_bits(m, a6 + 0x6Cu, 1u);                                  /* 0x0C0328 */
    uint16_t timer = (uint16_t)(rd16(m, a6 + 0x60u) - 1u);
    wr16(m, a6 + 0x60u, timer);                                     /* 0x0C032E */
    if (timer & 0x8000u) {                                          /* 0x0C0332 */
        wr16(m, a6 + 0x60u, 0xF0u);                                 /* 0x0C0334 */
        wr8(m, a6 + 0x63u, 0u);                                     /* 0x0C033A */
        set_bits(m, a6 + 0x6Cu, 8u);                                 /* 0x0C0340 */
    } else {
        push_long(m, r, 0x0C034Cu);                                 /* 0x0C0348 */
        track_target_height(m, r);
    }
    r->a[7] += 4u;                                                  /* 0x0C0346, 0x0C034C */
}

/* ROM 0x0C0660: signal a completed movement action. */
static void check_action(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    if (rd8(m, a6 + 2u) & 0x80u) {                                 /* 0x0C0660–0x0C0666 */
        set_bits(m, a6 + 0x6Cu, 1u);                                /* 0x0C0668 */
        clear_bits(m, a6 + 0x6Cu, 0x10u);                            /* 0x0C066E */
    }
    r->a[7] += 4u;                                                  /* 0x0C0674 */
}

/* ROM 0x0C04A8: start the rapid-walk sequence and turn at walls or map obstacles. */
static int rapid_walk(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    if (!(rd8(m, a6 + 0x6Cu) & 0x10u)) {                            /* 0x0C04A8–0x0C04AE */
        push_long(m, r, a6);                                       /* 0x0C04B0 */
        push_word(m, r, 4u);                                        /* 0x0C04B2 */
        push_long(m, r, 0x0C04BCu);                                 /* 0x0C04B6 */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                              /* 0x0C04BC */
        wr32(m, a6 + 0x2Au, 0x0C00C0u);                            /* 0x0C04C0 */
        wr16(m, a6 + 0x2Eu, 0u);                                    /* 0x0C04C8 */
        clear_bits(m, a6 + 2u, 0x80u);                              /* 0x0C04CC */
        set_bits(m, a6 + 0x6Cu, 0x10u);                             /* 0x0C04D2 */
    }
    push_long(m, r, 0x0C04DCu);                                    /* 0x0C04D8 */
    check_action(m, r);
    probe_along_floor(m, r, 0x0C0510u, 0x0C0556u);                  /* 0x0C04DC–0x0C0566 */
    if (rd8(m, a6 + 0x6Cu) & 1u) {                                 /* 0x0C056A–0x0C0570 */
        push_long(m, r, a6);                                       /* 0x0C0572 */
        push_word(m, r, 1u);                                        /* 0x0C0574 */
        push_long(m, r, 0x0C057Eu);                                 /* 0x0C0578 */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                              /* 0x0C057E */
        wr8(m, a6 + 0x63u, 0u);                                     /* 0x0C0582 */
        set_bits(m, a6 + 0x6Cu, 8u);                                /* 0x0C0588 */
    }
    r->a[7] += 4u;                                                  /* 0x0C058E */
    return 0;
}

/* ROM 0x0174B2: find and reset the first free effect slot. */
static void find_slot(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0107u);                                    /* 0x0174B2 */
    uint32_t slot = rd32(m, sp + 12u);                             /* 0x0174B6 */
    uint16_t left = rd16(m, sp + 8u);                              /* 0x0174BA */
    int16_t stride = (int16_t)rd16(m, sp + 10u);                    /* 0x0174BE */
    uint32_t index = 0;                                            /* 0x0174C2 */
    do {
        if (!(rd8(m, slot) & 0x80u)) {                             /* 0x0174C4–0x0174C8 */
            wr32(m, slot, 0u);                                     /* 0x0174CA–0x0174DA */
            wr8(m, slot + 0x0Fu, 0u);                              /* 0x0174E0 */
            wr32(m, sp + 4u, slot);                                /* 0x0174E6 */
            wr16(m, sp + 8u, (uint16_t)index);                      /* 0x0174EA–0x0174EE */
            break;
        }
        slot += (uint32_t)(int32_t)stride;                         /* 0x0174F0 */
        ++index;                                                   /* 0x0174F2 */
    } while (left-- != 0u);                                        /* 0x0174F4 */
    r->a[7] = sp + 4u;                                             /* 0x0174F8–0x0174FC */
}

/* ROM 0x0C38E8: spawn one effect on each side of the enemy. */
static int spawn_attack_pair(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x410Fu);                                    /* 0x0C38E8 */
    uint32_t enemy = rd32(m, sp + 18u);
    r->a[0] = enemy;                                               /* 0x0C38EC */
    for (r->d[3] = 1u; (uint16_t)r->d[3] != 0xFFFFu;
         r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u))) {   /* 0x0C38F0, 0x0C39CE */
        push_long(m, r, r->a[5] - 0x60B8u);                       /* 0x0C38F2 */
        push_word(m, r, 0x40u);                                    /* 0x0C38F6 */
        push_word(m, r, 0x2Bu);                                    /* 0x0C38FA */
        push_long(m, r, 0u);                                       /* 0x0C38FE */
        push_long(m, r, 0x0C390Au);                                /* 0x0C3904 */
        find_slot(m, r);
        uint32_t effect = rd32(m, r->a[7]);                        /* 0x0C390A */
        r->a[6] = effect;
        r->a[7] += 12u;                                            /* 0x0C390C */
        if (!effect) {                                             /* 0x0C3910–0x0C3916 */
            set_bits(m, enemy + 2u, 0x20u);                         /* 0x0C3918–0x0C391E */
            break;
        }
        wr8(m, effect, 0x8Cu);                                     /* 0x0C3922 */
        wr8(m, effect + 1u, 0u);                                   /* 0x0C3926 */
        wr8(m, effect + 2u, 0u);                                   /* 0x0C392C */
        wr16(m, effect + 4u, 0u);                                  /* 0x0C3932 */
        wr16(m, effect + 0x10u, 0u);                               /* 0x0C3938 */
        wr16(m, effect + 0x12u, 0u);                               /* 0x0C393E */
        wr16(m, effect + 0x18u, 0x2323u);                          /* 0x0C3944 */
        wr16(m, effect + 0x16u, 0u);                               /* 0x0C394A */
        wr8(m, effect + 0x0Eu, rd8(m, enemy + 0x5Eu));              /* 0x0C3950 */
        wr32(m, effect + 0x38u, 0x0C3024u);                        /* 0x0C3956 */
        wr16(m, effect + 0x3Eu, 0xFFFFu);                          /* 0x0C395E */
        wr16(m, effect + 0x3Cu, 0u);                               /* 0x0C3964 */
        wr32(m, effect + 0x30u, enemy);                            /* 0x0C396A */
        wr32(m, effect + 0x34u, rd32(m, sp + 14u));                /* 0x0C396E */
        wr8(m, effect + 0x14u, rd8(m, sp + 5u));                   /* 0x0C3974 */
        wr8(m, effect + 0x22u, 7u);                                /* 0x0C397A */
        push_long(m, r, effect);                                   /* 0x0C3980 */
        push_long(m, r, 0x0C3988u);                                /* 0x0C3982 */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                             /* 0x0C3988 */
        bool left = (uint16_t)r->d[3] == 0u;
        wr8(m, effect + 0x23u, left);                              /* 0x0C398C–0x0C39A0 */
        int16_t speed = (int16_t)rd16(m, enemy + 0x4Cu);             /* 0x0C39A6 */
        r->d[0] = rd32(m, 0x01BCE0u + (uint32_t)(speed * 4)) + 0x18000u; /* 0x0C39AA–0x0C39B2 */
        wr32(m, effect + 0x2Cu, r->d[0]);                           /* 0x0C39B8 */
        r->d[1] = rd32(m, sp + 10u) + (left ? 0xFFF80000u : 0x80000u); /* 0x0C39BC */
        wr32(m, effect + 6u, r->d[1]);                             /* 0x0C39C0 */
        wr32(m, effect + 10u, rd32(m, sp + 6u));                    /* 0x0C39C4 */
        wr16(m, effect + 10u, (uint16_t)(rd16(m, effect + 10u) - 2u)); /* 0x0C39CA */
    }
    *r = saved;                                                    /* 0x0C39D2 */
    r->a[7] += 4u;                                                 /* 0x0C39D6 */
    return 0;
}

/* ROM 0x042694: forward the effect parameters to the selected effect factory. */
static int spawn_effect(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x471Fu);                                    /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                                    /* 0x042698 */
    r->d[0] = set_word(r->d[0], rd16(m, sp + 4u));                   /* 0x04269C */
    r->a[0] = 0x0426DEu + (uint32_t)((int16_t)r->d[0] * 8);         /* 0x0426A0 */
    r->a[1] = rd32(m, r->a[0]);                                    /* 0x0426A4 */
    r->a[0] += 4u;
    r->d[1] = rd32(m, sp + 14u);                                   /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);                                   /* 0x0426AA */
    uint16_t count = rd16(m, sp + 18u);                             /* 0x0426AE–0x0426B6 */
    r->d[4] = set_word(r->d[4], (uint16_t)(18u + 2u * count));
    r->d[3] = set_word(r->d[3], (uint16_t)(count - 1u));             /* 0x0426B8 */
    r->a[2] = sp + 18u;
    if (count) {                                                   /* 0x0426BA–0x0426BC */
        r->a[2] = sp + 20u + 2u * count;
        do {
            r->a[2] -= 2u;
            push_word(m, r, rd16(m, r->a[2]));
        } while (--count != 0u);                                   /* 0x0426C0–0x0426C4 */
    }
    r->d[3] = set_word(r->d[3], 0xFFFFu);
    push_long(m, r, r->a[6]);                                      /* 0x0426C8 */
    push_long(m, r, r->a[1]);                                      /* 0x0426CA */
    push_long(m, r, r->d[1]);                                      /* 0x0426CC */
    push_long(m, r, r->d[2]);                                      /* 0x0426CE */
    push_word(m, r, (uint16_t)r->d[0]);                             /* 0x0426D0 */
    push_long(m, r, 0x0426D6u);                                    /* 0x0426D2 */
    if (rd32(m, r->a[0]) != 0x0C38E8u || spawn_attack_pair(m, r) < 0)
        return -1;
    *r = saved;                                                    /* 0x0426D6–0x0426D8 */
    r->a[7] += 4u;                                                 /* 0x0426DC */
    return 0;
}

/* ROM 0x0C0628: spawn effects when the delayed attack is ready. */
static int attack_complete(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    if (rd8(m, a6 + 2u) & 0x80u) {                                /* 0x0C0628–0x0C062E */
        push_word(m, r, 0u);                                       /* 0x0C0630 */
        push_long(m, r, rd32(m, a6 + 6u));                         /* 0x0C0634 */
        push_long(m, r, rd32(m, a6 + 10u));                        /* 0x0C0638 */
        push_long(m, r, a6);                                      /* 0x0C063C */
        push_word(m, r, 9u);                                       /* 0x0C063E */
        push_long(m, r, 0x0C0648u);                                /* 0x0C0642 */
        if (spawn_effect(m, r) < 0)
            return -1;
        r->a[7] += 16u;                                            /* 0x0C0648 */
        wr8(m, a6 + 0x63u, 0u);                                    /* 0x0C064C */
        set_bits(m, a6 + 0x6Cu, 8u);                                /* 0x0C0652 */
        clear_bits(m, a6 + 0x6Cu, 0x10u);                           /* 0x0C0658 */
    }
    r->a[7] += 4u;                                                  /* 0x0C065E */
    return 0;
}

/* ROM 0x0C0590: set up a delayed attack and check its completion. */
static int prepare_attack(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    if (!(rd8(m, a6 + 0x6Cu) & 0x10u)) {                            /* 0x0C0590–0x0C0596 */
        wr32(m, a6 + 0x2Au, 0x0C0038u);                            /* 0x0C0598 */
        wr16(m, a6 + 0x2Eu, 0u);                                    /* 0x0C05A0 */
        clear_bits(m, a6 + 2u, 0x80u);                              /* 0x0C05A4 */
        set_bits(m, a6 + 0x6Cu, 0x10u);                             /* 0x0C05AA */
    }
    push_long(m, r, 0x0C05B4u);                                    /* 0x0C05B0 */
    if (attack_complete(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                  /* 0x0C05B4 */
    return 0;
}

/* ROM 0x0C0458: apply horizontal speed for the current movement state. */
static void move_x(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t state = rd8(m, a6 + 0x63u);
    if (state == 0u || state == 2u) {                               /* 0x0C0458–0x0C0466 */
        uint32_t step = rd8(m, a6 + 0x62u) ? 0u - r->d[5] : r->d[5]; /* 0x0C0468–0x0C0478 */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + step);
    } else if (state == 1u) {                                       /* 0x0C047A–0x0C0480 */
        uint16_t frame = rd16(m, a6 + 4u);
        if (frame != 0x234u && frame != 0x235u) {                   /* 0x0C0482–0x0C0490 */
            r->d[5] <<= 1;                                          /* 0x0C0492 */
            uint32_t step = rd8(m, a6 + 0x62u) ? 0u - r->d[5] : r->d[5]; /* 0x0C0494–0x0C04A4 */
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) + step);
        }
    }
    r->a[7] += 4u;                                                  /* 0x0C0472, 0x0C0478, 0x0C049E, 0x0C04A4–0x0C04A6 */
}

/* ROM 0x0C0676: update movement state from distance to the target. */
static void check_target_distance(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    if (rd8(m, a6 + 0x6Cu) & 2u) {                                 /* 0x0C0676–0x0C067C */
        clear_bits(m, a6 + 0x6Cu, 2u);                              /* 0x0C067E */
        uint16_t dy = (uint16_t)(rd16(m, a6 + 10u) - rd16(m, r->a[0] + 10u)); /* 0x0C0684–0x0C0688 */
        if (dy & 0x8000u) dy = (uint16_t)(0u - dy);                 /* 0x0C068C–0x0C068E */
        uint16_t dx = (uint16_t)(rd16(m, a6 + 6u) - rd16(m, r->a[0] + 6u)); /* 0x0C0690–0x0C0694 */
        if (dx & 0x8000u) dx = (uint16_t)(0u - dx);                 /* 0x0C0698–0x0C069A */
        r->d[1] = set_word(r->d[1], dy);
        r->d[2] = set_word(r->d[2], dx);
        if (dy) {                                                  /* 0x0C069C–0x0C069E */
            if (dy <= 0x40u)                                       /* 0x0C06A0–0x0C06A4 */
                wr8(m, a6 + 0x63u, 2u);                             /* 0x0C06A6 */
        } else if ((int16_t)dx >= 0x68) {                           /* 0x0C06AE–0x0C06B2 */
            uint16_t timer = (uint16_t)(rd16(m, a6 + 0x6Au) - 1u);
            wr16(m, a6 + 0x6Au, timer);                              /* 0x0C06B4 */
            if (timer & 0x8000u) {                                 /* 0x0C06B8 */
                wr16(m, a6 + 0x6Au, rd16(m, a6 + 0x78u));           /* 0x0C06BA */
                if (!(rd8(m, a6 + 2u) & 0x80u))                    /* 0x0C06C0–0x0C06C6 */
                    wr8(m, a6 + 0x63u, 3u);                         /* 0x0C06C8 */
            }
        }
    }
    r->a[7] += 4u;                                                  /* 0x0C06AC, 0x0C06CE–0x0C06D0 */
}

/* ROM 0x0C0248: remember the current height. */
static void remember_height(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[6] + 0x66u, rd16(m, r->a[6] + 10u));               /* 0x0C0248 */
    r->a[7] += 4u;                                                  /* 0x0C024E */
}

/* ROM 0x0C05B6: switch to the turning handler or remember the current height. */
static void next_handler(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[6] + 0x6Cu) & 4u) {                            /* 0x0C05B6–0x0C05BE */
        wr32(m, r->a[4], 0x0C05E8u);                               /* 0x0C05E0 */
        r->a[7] += 4u;                                              /* 0x0C05E6 */
    } else {
        remember_height(m, r);                                    /* 0x0C05DC */
    }
}

int Bb_0C0212(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    clear_bits(m, a6 + 2u, 0x10u);                                  /* 0x0C0212 */
    clear_bits(m, a6 + 2u, 8u);                                     /* 0x0C0218 */
    r->a[0] = rd32(m, a6 + 0x7Cu);                                 /* 0x0C021E */
    push_long(m, r, 0x0C0226u);                                     /* 0x0C0222 */
    load_speed(m, r);
    r->d[1] = rd8(m, a6 + 0x63u);                                  /* 0x0C0226–0x0C0228 */
    uint32_t handler = rd32(m, 0x0C0250u + r->d[1] * 4u);           /* 0x0C022C */
    push_long(m, r, 0x0C0232u);
    switch (handler) {
    case 0x0C0282u: walk_step(m, r); break;
    case 0x0C04A8u:
        if (rapid_walk(m, r) < 0) return -1;
        break;
    case 0x0C0322u: pursuit_step(m, r); break;
    case 0x0C0590u:
        if (prepare_attack(m, r) < 0) return -1;
        break;
    default:
        return -1;
    }
    push_long(m, r, 0x0C0238u);                                     /* 0x0C0232–0x0C0234 */
    move_x(m, r);
    push_long(m, r, 0x0C023Cu);                                     /* 0x0C0238 */
    check_target_distance(m, r);
    wr32(m, r->a[4], 0x0C0212u);                                    /* 0x0C023C */
    next_handler(m, r);                                             /* 0x0C0242 */
    return 0;
}
