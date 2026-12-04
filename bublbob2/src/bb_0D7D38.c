/* ROM 0x0D7D38: update the actor target, movement and attack state,
 * then select its next update handler. */
#include "bb_auto.h"

/* ROM 0x01C16C: launch an enemy with the alternate jump-speed table. */
static int launch_alternate(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1], saved_a6 = r->a[6];
    push_movem(m, r, 0x4003u);                                    /* 0x01C16C */
    uint32_t actor = rd32(m, sp + 6u);                            /* 0x01C170 */
    r->a[6] = actor;
    uint16_t direction = rd16(m, sp + 4u);                        /* 0x01C174 */
    r->d[0] = set_word(r->d[0], direction);
    int16_t speed_class = (int16_t)rd16(m, actor + 0x4Cu);         /* 0x01C178 */
    uint32_t velocity = rd32(m, 0x01BDACu + (uint32_t)(speed_class * 4)); /* 0x01C17C */
    r->d[1] = velocity;

    push_long(m, r, actor);                                       /* 0x01C184 */
    push_word(m, r, direction);                                   /* 0x01C186 */
    push_long(m, r, velocity);                                    /* 0x01C188 */
    push_long(m, r, 0x01C18Eu);                                   /* 0x01C18A */
    push_movem(m, r, 0x4001u);                                    /* 0x01C1A6 */
    wr8(m, actor + 1u, rd8(m, actor + 1u) | 0x20u);               /* 0x01C1AA-0x01C1AE */
    wr32(m, actor + 0x40u, velocity);                             /* 0x01C1B4 */
    push_long(m, r, actor);                                       /* 0x01C1BA */
    push_word(m, r, 2u);                                          /* 0x01C1BC */
    push_long(m, r, 0x01C1C4u);                                   /* 0x01C1C0 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                /* 0x01C1C4 */
    wr16(m, actor + 0x48u, rd16(m, actor + 0xAu));                 /* 0x01C1C8 */
    wr8(m, actor + 0x52u, (uint8_t)direction);                     /* 0x01C1CE-0x01C1D2 */
    wr8(m, actor + 0x53u, (uint8_t)direction);                     /* 0x01C1D6 */
    wr16(m, actor + 0x56u, 0u);                                   /* 0x01C1DA */
    r->a[7] += 22u;                                               /* 0x01C1E0-0x01C1E4 / 0x01C18E */

    push_long(m, r, actor);                                       /* 0x01C192 */
    push_word(m, r, 2u);                                          /* 0x01C194 */
    push_long(m, r, 0x01C19Cu);                                   /* 0x01C198 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->d[0] = saved_d0;                                           /* 0x01C19C-0x01C1A0 */
    r->d[1] = saved_d1;
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                                            /* 0x01C1A4 */
    return 0;
}

/* ROM 0x0D8106: execute a pending jump in the direction the actor faces. */
static int h_0D8106(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    if (rd8(m, actor + 0x6Cu) != 0u) {                            /* 0x0D8106-0x0D810A */
        push_long(m, r, actor);                                  /* 0x0D810C */
        uint16_t direction = rd8(m, actor + 0x66u) ? 0xFFFFu : 1u; /* 0x0D810E-0x0D811A */
        push_word(m, r, direction);
        push_long(m, r, 0x0D8124u);                               /* 0x0D811E */
        if (launch_alternate(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                            /* 0x0D8124 */
        wr8(m, actor + 0x6Cu, 0u);                               /* 0x0D8128 */
    }
    r->a[7] += 4u;                                                /* 0x0D812C */
    return 0;
}

/* ROM 0x0D7D70: service the pending jump before returning from the actor update. */
static int h_0D7D70(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0D7D74u);                                   /* 0x0D7D70 */
    if (h_0D8106(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                /* 0x0D7D74 */
    return 0;
}

/* ROM 0x0D8072: save the actor height and install the jump preparation handler,
 * or service a pending jump through 0x0D7D70. */
static int h_0D8072(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    if (rd8(m, actor + 0x64u) == 0u)                             /* 0x0D8072-0x0D8076 */
        return h_0D7D70(m, r);                                   /* 0x0D80B8 */
    wr16(m, actor + 0x62u, rd16(m, actor + 0xAu));                /* 0x0D8078 */
    wr32(m, r->a[4], 0x0D80C4u);                                 /* 0x0D807E / 0x0D80BC */
    r->a[7] += 4u;                                                /* 0x0D80C2 */
    return 0;
}

/* ROM 0x0D7D86: load horizontal speed from the actor speed class. */
static int h_0D7D86(const f3mem_t *m, f3regs_t *r)
{
    uint16_t speed_class = rd16(m, r->a[6] + 0x4Cu);               /* 0x0D7D86 */
    r->d[0] = set_word(r->d[0], speed_class);
    r->d[5] = rd32(m, 0x01BCE0u + (uint32_t)((int16_t)speed_class * 4)); /* 0x0D7D8A */
    r->a[7] += 4u;                                                /* 0x0D7D92 */
    return 0;
}

/* ROM 0x0D7D94: move horizontally and update the sprite facing bit. */
static int h_0D7D94(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    uint32_t speed = r->d[5];
    wr32(m, r->a[7] - 4u, speed);                                 /* 0x0D7D94 */

    if (rd8(m, actor + 0x6Du) == 3u) {                            /* 0x0D7D98 */
        speed <<= 1;                                             /* 0x0D7DA0 */
        uint8_t step = rd8(m, actor + 0x6Eu);
        if (step == 3u || step == 1u)                                 /* 0x0D7DA2-0x0D7DB2 */
            speed = 0u;
    }
    uint32_t position = rd32(m, actor + 6u);
    uint8_t visual = rd8(m, actor + 3u);
    if (rd8(m, actor + 0x66u) == 0u) {                            /* 0x0D7DB4 */
        wr32(m, actor + 6u, position + speed);                     /* 0x0D7DBA */
        wr8(m, actor + 3u, visual & 0xFEu);                       /* 0x0D7DBE */
    } else {
        wr32(m, actor + 6u, position - speed);                     /* 0x0D7DC6 */
        wr8(m, actor + 3u, visual | 1u);                          /* 0x0D7DCA */
    }
    r->d[5] = rd32(m, r->a[7] - 4u);                             /* 0x0D7DD0 */
    r->a[7] += 4u;                                                /* 0x0D7DD4 */
    return 0;
}

/* ROM 0x0D7DD6: update the target-height state and toggle the movement timer. */
static int h_0D7DD6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    int reload = 0;
    r->a[0] = rd32(m, actor + 0x7Cu);                             /* 0x0D7DD6 */
    if (rd8(m, actor + 0x6Du) != 3u) {                            /* 0x0D7DDA */
        uint16_t dy = (uint16_t)(rd16(m, r->a[0] + 0xAu) -
                                  rd16(m, actor + 0xAu));          /* 0x0D7DE2-0x0D7DE6 */
        r->d[0] = set_word(r->d[0], dy);
        if (dy == 0u) {                                           /* 0x0D7DEA */
            wr8(m, actor + 0x6Au, 0u);                           /* 0x0D7DEC */
            wr8(m, actor + 0x64u, 0u);                           /* 0x0D7DF0 */
            wr8(m, actor + 0x6Du, 2u);                           /* 0x0D7DF4 */
            reload = 1;                                          /* 0x0D7DFA */
        } else if (dy & 0x8000u) {                                       /* 0x0D7DFC-0x0D7DFE */
            wr8(m, actor + 0x6Du, 0u);                           /* 0x0D7E00 */
        } else {
            wr8(m, actor + 0x64u, 0u);                           /* 0x0D7E06 */
            wr8(m, actor + 0x6Du, 1u);                           /* 0x0D7E0A */
        }
    }
    if (!reload) {
        uint16_t timer = (uint16_t)(rd16(m, actor + 0x60u) - 1u); /* 0x0D7E10 */
        wr16(m, actor + 0x60u, timer);
        reload = (timer & 0x8000u) != 0u;                         /* 0x0D7E14 */
    }
    if (reload) {
        uint16_t period = rd16(m, actor + 0x7Au);                 /* 0x0D7E16 */
        r->d[1] = set_word(r->d[1], period);
        wr16(m, actor + 0x60u, period);                           /* 0x0D7E1A */
        wr8(m, actor + 0x64u, 0u);                               /* 0x0D7E1E */
        wr8(m, actor + 0x67u, rd8(m, actor + 0x67u) ^ 1u);        /* 0x0D7E22 */
    }
    r->a[7] += 4u;                                                /* 0x0D7E28 */
    return 0;
}

/* ROM 0x0D7E2A: advance the attack timer when the target is in front and in range. */
static int h_0D7E2A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    if (rd8(m, actor + 0x6Du) == 3u)                             /* 0x0D7E2A */
        goto done;

    r->a[0] = rd32(m, actor + 0x7Cu);                            /* 0x0D7E32 */
    uint16_t dx = (uint16_t)(rd16(m, r->a[0] + 6u) -
                              rd16(m, actor + 6u));               /* 0x0D7E36-0x0D7E3A */
    r->d[0] = set_word(r->d[0], dx);
    if (rd8(m, actor + 0x66u) == 0u) {                           /* 0x0D7E3E-0x0D7E48 */
        if (dx & 0x8000u)
            goto done;
    } else {
        if (!(dx & 0x8000u))                                     /* 0x0D7E4A-0x0D7E4C */
            goto done;
        dx = (uint16_t)(0u - dx);                                /* 0x0D7E4E */
        r->d[0] = set_word(r->d[0], dx);
    }
    uint16_t dy = (uint16_t)(rd16(m, r->a[0] + 0xAu) -
                              rd16(m, actor + 0xAu));             /* 0x0D7E50-0x0D7E54 */
    r->d[1] = set_word(r->d[1], dy);
    if (dy == 0u ? (int16_t)dx <= 0x50 : (int16_t)dy < 0 || dy > 0x28u) /* 0x0D7E58-0x0D7E68 */
        goto done;

    uint16_t cooldown = (uint16_t)(rd16(m, actor + 0x72u) - 4u);  /* 0x0D7E6A */
    wr16(m, actor + 0x72u, cooldown);
    if (cooldown & 0x8000u) {                                     /* 0x0D7E6E */
        wr16(m, actor + 0x72u, rd16(m, actor + 0x78u));            /* 0x0D7E70 */
        wr8(m, actor + 0x6Du, 3u);                               /* 0x0D7E76 */
        wr8(m, actor + 0x6Eu, 0u);                               /* 0x0D7E7C */
        wr8(m, actor + 0x64u, 0u);                               /* 0x0D7E80 */
    }
done:
    r->a[7] += 4u;                                               /* 0x0D7E84 */
    return 0;
}

/* ROM 0x002160: return the map byte at row * 36 + column in the word at SP+8. */
static void read_map_cell(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0101u);                                    /* 0x002160 */
    uint32_t map = rd32(m, sp + 4u);                              /* 0x002164 */
    uint16_t row = rd16(m, sp + 10u), column = rd16(m, sp + 12u);  /* 0x002168-0x002170 */
    int16_t index = (int16_t)(row * 36u + column);
    wr16(m, sp + 8u, rd8(m, map + (uint32_t)(int32_t)index));      /* 0x002174-0x00217C */
    r->a[7] = sp + 4u;                                            /* 0x002180-0x002184 */
}

static uint16_t probe_map_cell(const f3mem_t *m, f3regs_t *r, uint16_t column,
                               uint16_t row, uint32_t return_pc)
{
    r->d[0] = set_word(r->d[0], row);
    push_word(m, r, column);                                     /* 0x0D7EEA / 0x0D7F4A / 0x0D7FDE / 0x0D803C */
    push_word(m, r, row);                                        /* 0x0D7EF4 / 0x0D7F54 / 0x0D7FEA / 0x0D8048 */
    push_word(m, r, 0u);                                         /* 0x0D7EF6 / 0x0D7F56 / 0x0D7FEC / 0x0D804A */
    push_long(m, r, r->a[5] - 0xAD8u);                           /* 0x0D7EFA / 0x0D7F5A / 0x0D7FF0 / 0x0D804E */
    push_long(m, r, return_pc);                                  /* 0x0D7EFE / 0x0D7F5E / 0x0D7FF4 / 0x0D8052 */
    read_map_cell(m, r);
    uint16_t tile = rd16(m, r->a[7] + 4u);                       /* 0x0D7F04 / 0x0D7F64 / 0x0D7FFA / 0x0D8058 */
    r->d[0] = set_word(r->d[0], tile);
    r->a[7] += 10u;                                              /* 0x0D7F08 / 0x0D7F68 / 0x0D7FFE / 0x0D805C */
    return tile;
}

static void reverse_direction(const f3mem_t *m, uint32_t actor)
{
    wr8(m, actor + 0x66u, rd8(m, actor + 0x66u) ^ 1u);            /* 0x0D7ECE / 0x0D7F30 / 0x0D7FBE / 0x0D801A / 0x0D7E92 / 0x0D7EAA */
    wr8(m, actor + 0x6Au, (uint8_t)(rd8(m, actor + 0x6Au) + 1u)); /* 0x0D7ED4 / 0x0D7F36 / 0x0D7FC4 / 0x0D8020 / 0x0D7E98 / 0x0D7EB0 */
}

static void walk_and_probe(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    int left = rd8(m, actor + 0x66u) != 0u;                     /* 0x0D7EBE-0x0D7EC2 */
    if (rd8(m, actor + 1u) & (left ? 8u : 4u)) {                /* 0x0D7EC6-0x0D7ECC / 0x0D7F28-0x0D7F2E */
        reverse_direction(m, actor);
        return;
    }

    uint8_t delay = rd8(m, actor + 0x6Bu);                       /* 0x0D7EDA-0x0D7EDE / 0x0D7F3C-0x0D7F40 */
    if (delay != 0u) {
        wr8(m, actor + 0x6Bu, (uint8_t)(delay - 1u));            /* 0x0D7F88 */
        return;
    }

    uint16_t column = (uint16_t)((rd16(m, actor + 6u) >> 3) - 2u); /* 0x0D7EE2-0x0D7EE8 / 0x0D7F42-0x0D7F48 */
    uint16_t row = (uint16_t)((rd16(m, actor + 0xAu) >> 3) - 1u);  /* 0x0D7EEC-0x0D7EF2 / 0x0D7F4C-0x0D7F52 */
    uint16_t tile = probe_map_cell(m, r, column, row, left ? 0x0D7F64u : 0x0D7F04u);
    if (tile != 0u || !(rd8(m, actor + 2u) & 2u)) {              /* 0x0D7F0C-0x0D7F18 / 0x0D7F6C-0x0D7F78 */
        wr8(m, actor + 0x6Cu, 1u);                              /* 0x0D7F1A / 0x0D7F7A */
        wr8(m, actor + 0x6Bu, 10u);                             /* 0x0D7F20 / 0x0D7F80 */
    }
}

static void look_for_jump(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    if (rd8(m, actor + 0x64u) == 1u) {                          /* 0x0D7F8E-0x0D7F94 */
        uint16_t baseline = rd16(m, actor + 0x62u);               /* 0x0D7F96 */
        r->d[0] = set_word(r->d[0], baseline);
        if ((int16_t)baseline <= (int16_t)rd16(m, actor + 0xAu)) { /* 0x0D7F9A-0x0D7F9E */
            wr8(m, actor + 0x64u, 2u);                           /* 0x0D7FA0 */
            return;
        }
        wr8(m, actor + 0x64u, 0u);                               /* 0x0D7FA8 */
    }
    int left = rd8(m, actor + 0x66u) != 0u;                     /* 0x0D7FAC */
    if (rd8(m, actor + 1u) & (left ? 8u : 4u)) {                /* 0x0D7FB2-0x0D7FB8 / 0x0D800E-0x0D8014 */
        uint32_t x = rd32(m, actor + 6u);
        wr32(m, actor + 6u, left ? x + r->d[5] : x - r->d[5]);   /* 0x0D7FBA / 0x0D8016 */
        reverse_direction(m, actor);
        return;
    }

    uint16_t y = rd16(m, actor + 0xAu);
    if ((int16_t)y <= 0x38)                                      /* 0x0D7FCA-0x0D7FD0 / 0x0D8026-0x0D802C */
        return;
    uint16_t x = rd16(m, actor + 6u);
    uint16_t column = left ? (uint16_t)((uint16_t)(x - 16u) >> 3)
                           : (uint16_t)((x >> 3) - 2u);          /* 0x0D7FD2-0x0D7FD8 / 0x0D802E-0x0D8036 */
    r->d[1] = set_word(r->d[1], column);
    uint16_t count = 4u;                                         /* 0x0D7FDA / 0x0D8038 */
    do {
        r->d[2] = set_word(r->d[2], count);
        uint16_t row = (uint16_t)((rd16(m, actor + 0xAu) >> 3) - count - 2u); /* 0x0D7FE0-0x0D7FE8 / 0x0D803E-0x0D8046 */
        if (probe_map_cell(m, r, column, row, left ? 0x0D8058u : 0x0D7FFAu) == 0u) { /* 0x0D8002-0x0D8004 / 0x0D8060-0x0D8062 */
            wr8(m, actor + 0x64u, 1u);                           /* 0x0D806A */
            return;
        }
    } while (count-- != 0u);                                     /* 0x0D8008 / 0x0D8064 */
    r->d[2] = set_word(r->d[2], count);
}

/* ROM 0x0D7EB6: respond to walls and check map cells for walking and jumping. */
static int h_0D7EB6(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[6] + 0x67u) != 0u)                           /* 0x0D7EB6-0x0D7EBA */
        look_for_jump(m, r);
    else
        walk_and_probe(m, r);
    /* RTS at 0x0D7ED8, 0x0D7F18, 0x0D7F26, 0x0D7F3A, 0x0D7F78, 0x0D7F86,
     * 0x0D7F8C, 0x0D7FA6, 0x0D7FC8, 0x0D800C, 0x0D8024, 0x0D8068 or 0x0D8070. */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0D812E: request a jump after exactly 30 turns. */
static int h_0D812E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    if (rd8(m, actor + 0x64u) == 0u &&                            /* 0x0D8132 */
        rd8(m, actor + 0x6Au) == 30u) {                           /* 0x0D8134-0x0D813A */
        wr8(m, actor + 0x6Au, 0u);                               /* 0x0D813C */
        wr8(m, actor + 0x64u, 3u);                               /* 0x0D8140 */
    }
    r->a[7] += 4u;                                                /* 0x0D8146 */
    return 0;
}

/* ROM 0x0D816C: initialize the attack delay and animation and face the target. */
static int h_0D816C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    wr8(m, actor + 0x6Fu, 0x60u);                                 /* 0x0D816C */
    wr32(m, actor + 0x26u, 0x0D7B60u);                            /* 0x0D8172 */
    wr32(m, actor + 0x2Au, rd32(m, actor + 0x26u));                /* 0x0D817A */
    wr16(m, actor + 0x2Eu, 0u);                                   /* 0x0D8180 */
    r->a[0] = rd32(m, actor + 0x7Cu);                              /* 0x0D8184 */
    uint16_t dx = (uint16_t)(rd16(m, actor + 6u) -
                              rd16(m, r->a[0] + 6u));              /* 0x0D8188-0x0D818C */
    r->d[0] = set_word(r->d[0], dx);
    wr8(m, actor + 0x66u, (dx & 0x8000u) ? 0u : 1u);              /* 0x0D8190-0x0D8198 */
    wr8(m, actor + 0x6Eu, (uint8_t)(rd8(m, actor + 0x6Eu) + 1u)); /* 0x0D819E */
    r->a[7] += 4u;                                                 /* 0x0D81A2 */
    return 0;
}

/* ROM 0x042694: dispatch effect type 2 with no additional word arguments. */
static int dispatch_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    f3regs_t saved = *r;
    push_movem(m, r, 0x471Fu);                                    /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                                   /* 0x042698 */
    uint16_t type = rd16(m, sp + 4u);                             /* 0x04269C */
    r->d[0] = set_word(r->d[0], type);
    r->a[0] = 0x0426DEu + (uint32_t)((int16_t)type * 8);           /* 0x0426A0 */
    r->a[1] = rd32(m, r->a[0]);                                   /* 0x0426A4 */
    r->a[0] += 4u;
    r->d[1] = rd32(m, sp + 14u);                                  /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);                                  /* 0x0426AA */
    r->a[2] = sp + 20u;                                           /* 0x0426AE-0x0426B6 */
    r->d[4] = set_word(r->d[4], 0x12u);
    uint16_t extra = rd16(m, sp + 18u);
    r->d[3] = set_word(r->d[3], (uint16_t)(extra - 1u));           /* 0x0426B8 */
    if (extra != 0u || rd32(m, r->a[0]) != 0x0C6D50u)
        return -1;                                               /* 0x0426BA / 0x0426D2 */

    push_long(m, r, r->a[6]);                                     /* 0x0426C8 */
    push_long(m, r, r->a[1]);                                     /* 0x0426CA */
    push_long(m, r, r->d[1]);                                     /* 0x0426CC */
    push_long(m, r, r->d[2]);                                     /* 0x0426CE */
    push_word(m, r, type);                                        /* 0x0426D0 */
    push_long(m, r, 0x0426D6u);                                   /* 0x0426D2 */
    if (Bb_0C6D50(m, r) < 0)
        return -1;

    for (unsigned i = 0; i < 5; ++i)                             /* 0x0426D6-0x0426D8 */
        r->d[i] = saved.d[i];
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;                                            /* 0x0426DC */
    return 0;
}

static int spawn_attack_effect(const f3mem_t *m, f3regs_t *r, uint32_t return_pc)
{
    uint32_t actor = r->a[6];
    push_word(m, r, 0u);                                         /* 0x0D81C2 / 0x0D81FE */
    push_long(m, r, rd32(m, actor + 6u));                         /* 0x0D81C6 / 0x0D8202 */
    push_long(m, r, rd32(m, actor + 0xAu));                       /* 0x0D81CA / 0x0D8206 */
    push_long(m, r, actor);                                      /* 0x0D81CE / 0x0D820A */
    push_word(m, r, 2u);                                         /* 0x0D81D0 / 0x0D820C */
    push_long(m, r, return_pc);                                  /* 0x0D81D4 / 0x0D8210 */
    if (dispatch_effect(m, r) < 0)
        return -1;
    r->a[7] += 16u;                                              /* 0x0D81DA / 0x0D8216 */
    return 0;
}

/* ROM 0x0D81A4: tick the attack delay, emit an effect every eight ticks,
 * and advance the attack when the delay expires. */
static int h_0D81A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    uint8_t timer = (uint8_t)(rd8(m, actor + 0x6Fu) - 1u);         /* 0x0D81A4 */
    wr8(m, actor + 0x6Fu, timer);
    if (timer & 0x80u) {                                         /* 0x0D81A8 */
        wr8(m, actor + 0x6Fu, 0x60u);                            /* 0x0D81AA */
        wr8(m, actor + 0x6Eu, (uint8_t)(rd8(m, actor + 0x6Eu) + 1u)); /* 0x0D81B0 */
    } else {
        r->d[0] = timer & 7u;                                    /* 0x0D81B6-0x0D81BC */
        if (r->d[0] == 0u && spawn_attack_effect(m, r, 0x0D81DAu) < 0) /* 0x0D81C0-0x0D81DA */
            return -1;
    }
    r->a[7] += 4u;                                                /* 0x0D81DE */
    return 0;
}

/* ROM 0x0D7E86: undo horizontal motion at a wall and turn around. */
static void turn_at_wall(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    uint8_t flags = rd8(m, actor + 1u);
    uint32_t x = rd32(m, actor + 6u);
    if (flags & 4u) {                                            /* 0x0D7E86-0x0D7E8C */
        wr32(m, actor + 6u, x - r->d[5]);                        /* 0x0D7E8E */
        reverse_direction(m, actor);
    } else if (flags & 8u) {                                     /* 0x0D7E9E-0x0D7EA4 */
        wr32(m, actor + 6u, x + r->d[5]);                        /* 0x0D7EA6 */
        reverse_direction(m, actor);
    }
    r->a[7] += 4u;                                                /* 0x0D7E9C / 0x0D7EB4 */
}

/* ROM 0x0D81E0: emit the attack effect when near the target or against a wall. */
static int finish_attack(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    r->a[0] = rd32(m, actor + 0x7Cu);                            /* 0x0D81E0 */
    uint16_t dx = (uint16_t)(rd16(m, actor + 6u) -
                              rd16(m, r->a[0] + 6u));            /* 0x0D81E4-0x0D81E8 */
    if (dx & 0x8000u)                                            /* 0x0D81EC-0x0D81EE */
        dx = (uint16_t)(0u - dx);
    r->d[0] = set_word(r->d[0], dx);
    if ((rd8(m, actor + 1u) & 2u) || (int16_t)dx <= 24) {        /* 0x0D81F0-0x0D81FC */
        if (spawn_attack_effect(m, r, 0x0D8216u) < 0)             /* 0x0D81FE-0x0D8216 */
            return -1;
        wr32(m, actor + 0x2Au, 0x0D7B94u);                       /* 0x0D821A */
        wr16(m, actor + 0x2Eu, 0u);                              /* 0x0D8222 */
        wr8(m, actor + 0x6Eu, (uint8_t)(rd8(m, actor + 0x6Eu) + 1u)); /* 0x0D8226 */
    }
    r->a[7] += 4u;                                               /* 0x0D822A */
    return 0;
}

/* ROM 0x0D822C: restore the walking animation after the attack completes. */
static void resume_walking(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    if (rd8(m, actor + 2u) & 0x80u) {                             /* 0x0D822C-0x0D8232 */
        wr32(m, actor + 0x26u, 0x0D7B3Cu);                        /* 0x0D8234 */
        wr32(m, actor + 0x2Au, rd32(m, actor + 0x26u));            /* 0x0D823C */
        wr16(m, actor + 0x2Eu, 0u);                               /* 0x0D8242 */
        wr8(m, actor + 0x6Du, 2u);                                /* 0x0D8246 */
        wr8(m, actor + 0x6Eu, 0u);                                /* 0x0D824C */
    }
    r->a[7] += 4u;                                                /* 0x0D8250 */
}

static int dispatch_attack(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    wr8(m, actor + 0x64u, 0u);                                    /* 0x0D8148 */
    r->d[0] = rd8(m, actor + 0x6Eu);                              /* 0x0D814C-0x0D814E */
    uint32_t handler = rd32(m, 0x0D815Cu + 4u * r->d[0]);          /* 0x0D8152 */
    push_long(m, r, 0x0D8158u);
    switch (handler) {
    case 0x0D816Cu:
        h_0D816C(m, r);
        break;
    case 0x0D81A4u:
        if (h_0D81A4(m, r) < 0)
            return -1;
        break;
    case 0x0D81E0u:
        if (finish_attack(m, r) < 0)
            return -1;
        break;
    case 0x0D822Cu:
        resume_walking(m, r);
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                                                /* 0x0D815A */
    return 0;
}

int Bb_0D7D38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    wr8(m, actor + 2u, rd8(m, actor + 2u) & 0xEFu);               /* 0x0D7D38 */
    wr8(m, actor + 2u, rd8(m, actor + 2u) & 0xF7u);               /* 0x0D7D3E */
    push_long(m, r, 0x0D7D48u);                                   /* 0x0D7D44 */
    h_0D7DD6(m, r);
    push_long(m, r, 0x0D7D4Cu);                                   /* 0x0D7D48 */
    h_0D7E2A(m, r);
    push_long(m, r, 0x0D7D50u);                                   /* 0x0D7D4C */
    h_0D7D86(m, r);

    r->d[0] = rd8(m, actor + 0x6Du);                              /* 0x0D7D50-0x0D7D52 */
    uint32_t handler = rd32(m, 0x0D7D76u + 4u * r->d[0]);          /* 0x0D7D56 */
    push_long(m, r, 0x0D7D5Cu);
    switch (handler) {
    case 0x0D7EB6u:
        h_0D7EB6(m, r);
        break;
    case 0x0D7E86u:
        turn_at_wall(m, r);
        break;
    case 0x0D7EBEu:
        walk_and_probe(m, r);
        r->a[7] += 4u;
        break;
    case 0x0D8148u:
        if (dispatch_attack(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    push_long(m, r, 0x0D7D62u);                                   /* 0x0D7D5E */
    h_0D7D94(m, r);
    wr32(m, r->a[4], 0x0D7D38u);                                 /* 0x0D7D62 */
    push_long(m, r, 0x0D7D6Cu);                                   /* 0x0D7D68 */
    h_0D812E(m, r);
    return h_0D8072(m, r);                                        /* 0x0D7D6C */
}
