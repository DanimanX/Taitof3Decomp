/* ROM 0x0D99C4: update the enemy's target, movement and next behavior.
 * Fixed: the inlined 0x0D9A22 body now writes its movem.l D5 stack save. */
#include "bb_auto.h"

/* ROM 0x0D9A5E: classify the target's position and update the enemy's decision timer. */
static int h_0D9A5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], target = rd32(m, a6 + 0x7Cu);
    r->a[0] = target;                                /* 0x0D9A5E */
    if (rd8(m, a6 + 0x6Du) != 3u) {                  /* 0x0D9A62-0x0D9A68 */
        uint16_t dy = (uint16_t)(rd16(m, target + 0xAu) - rd16(m, a6 + 0xAu)); /* 0x0D9A6A-0x0D9A6E */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | dy;
        if (dy == 0u) {                              /* 0x0D9A72 */
            wr8(m, a6 + 0x6Au, 0u);                 /* 0x0D9A74 */
            wr8(m, a6 + 0x64u, 0u);                 /* 0x0D9A78 */
            wr8(m, a6 + 0x6Du, 2u);                 /* 0x0D9A7C-0x0D9A82 */
        } else if (dy & 0x8000u) {                   /* 0x0D9A84-0x0D9A86 */
            wr8(m, a6 + 0x6Du, 0u);                 /* 0x0D9A88-0x0D9A8C */
        } else {
            wr8(m, a6 + 0x64u, 0u);                 /* 0x0D9A8E */
            wr8(m, a6 + 0x6Du, 1u);                 /* 0x0D9A92 */
        }
        if ((int16_t)dy >= 0 && (int16_t)dy <= 0x28) { /* 0x0D9A8C, 0x0D9A98-0x0D9A9C */
            uint16_t dx = (uint16_t)(rd16(m, a6 + 6u) - rd16(m, target + 6u)); /* 0x0D9A9E-0x0D9AA2 */
            if (dx & 0x8000u)
                dx = (uint16_t)(0u - dx);            /* 0x0D9AA6-0x0D9AA8 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | dx;
            if ((int16_t)dx >= 0x50) {               /* 0x0D9AAA-0x0D9AAE */
                wr8(m, a6 + 0x6Du, 3u);             /* 0x0D9AB0 */
                wr8(m, a6 + 0x70u, 0u);             /* 0x0D9AB6 */
                wr8(m, a6 + 0x71u, rd8(m, a6 + 0x71u) & 0xFEu); /* 0x0D9ABA */
                wr32(m, a6 + 0x26u, 0x0D9828u);    /* 0x0D9AC0 */
                wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u)); /* 0x0D9AC8 */
                wr16(m, a6 + 0x2Eu, 0u);            /* 0x0D9ACE */
                wr16(m, a6 + 0x6Eu, rd16(m, 0x0D9F42u)); /* 0x0D9AD2 index suppressed */
                goto done;                          /* 0x0D9ADC */
            }
        }
    }
    uint16_t timer = (uint16_t)(rd16(m, a6 + 0x60u) - 1u);
    wr16(m, a6 + 0x60u, timer);                       /* 0x0D9ADE */
    if (timer & 0x8000u) {                            /* 0x0D9AE2 */
        timer = rd16(m, a6 + 0x7Au);                 /* 0x0D9AE4 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | timer;
        wr16(m, a6 + 0x60u, timer);                   /* 0x0D9AE8 */
        wr8(m, a6 + 0x64u, 0u);                      /* 0x0D9AEC */
        wr8(m, a6 + 0x67u, rd8(m, a6 + 0x67u) ^ 1u); /* 0x0D9AF0 */
    }
done:
    r->a[7] += 4u;                                   /* 0x0D9AF6 */
    return 0;
}

/* ROM 0x0D9A14: load horizontal speed from the enemy's speed index. */
static int h_0D9A14(const f3mem_t *m, f3regs_t *r)
{
    uint16_t index = rd16(m, r->a[6] + 0x4Cu);       /* 0x0D9A14 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | index;
    r->d[5] = rd32(m, 0x01BCE0u + 4u * (uint32_t)(int32_t)(int16_t)index); /* 0x0D9A18 */
    r->a[7] += 4u;                                   /* 0x0D9A20 */
    return 0;
}

/* ROM 0x0D9A22: clear the charge state and move in the facing direction.
 * Fixed: movem.l D5,-(a7) save/restore on the stack. */
static int h_0D9A22(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], speed = r->d[5];
    push_long(m, r, speed);                          /* 0x0D9A22 movem.l D5,-(a7) */
    if (rd8(m, a6 + 0x6Du) != 3u) {                  /* 0x0D9A26-0x0D9A2C */
        wr16(m, a6 + 0x6Eu, 0u);                     /* 0x0D9A2E */
        wr8(m, a6 + 0x70u, 0u);                      /* 0x0D9A32 */
        wr8(m, a6 + 0x71u, rd8(m, a6 + 0x71u) & 0xFEu); /* 0x0D9A36 */
        uint32_t x = rd32(m, a6 + 6u);
        if (rd8(m, a6 + 0x66u) == 0u) {              /* 0x0D9A3C-0x0D9A40 */
            wr32(m, a6 + 6u, x + speed);             /* 0x0D9A42 */
            wr8(m, a6 + 3u, rd8(m, a6 + 3u) & 0xFEu); /* 0x0D9A46-0x0D9A4C */
        } else {
            wr32(m, a6 + 6u, x - speed);             /* 0x0D9A4E */
            wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 1u); /* 0x0D9A52 */
        }
    }
    r->a[7] += 8u;                                   /* 0x0D9A58 movem.l (a7)+,D5; 0x0D9A5C rts */
    return 0;
}

/* ROM 0x0D9AF8: undo horizontal movement at a wall and reverse direction. */
static int h_0D9AF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t walls = rd8(m, a6 + 1u);                 /* 0x0D9AF8, 0x0D9B10 */
    if (walls & 4u)                                  /* 0x0D9AFE */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) - r->d[5]); /* 0x0D9B00 */
    else if (walls & 8u)                             /* 0x0D9B16 */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[5]); /* 0x0D9B18 */
    if (walls & 0xCu) {
        wr8(m, a6 + 0x66u, rd8(m, a6 + 0x66u) ^ 1u); /* 0x0D9B04, 0x0D9B1C */
        wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) + 1u)); /* 0x0D9B0A, 0x0D9B22 */
    }
    r->a[7] += 4u;                                   /* 0x0D9B0E, 0x0D9B26 */
    return 0;
}

/* ROM 0x002160: read a cell from the 36-column collision map. */
static uint16_t map_cell(const f3mem_t *m, uint32_t map, uint16_t row, uint16_t column)
{
    uint16_t index = (uint16_t)((uint32_t)row * 0x24u + column); /* 0x002168-0x002170 */
    return rd8(m, map + (uint32_t)(int32_t)(int16_t)index);      /* 0x002174-0x002184 */
}

/* ROM 0x0D9B30: turn at a wall or schedule a hop when the floor test permits. */
static int h_0D9B30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t direction = rd8(m, a6 + 0x66u);          /* 0x0D9B30-0x0D9B34 */
    if (rd8(m, a6 + 1u) & (direction ? 8u : 4u)) {   /* 0x0D9B38-0x0D9B3E, 0x0D9B9A-0x0D9BA0 */
        wr8(m, a6 + 0x66u, direction ^ 1u);          /* 0x0D9B40, 0x0D9BA2 */
        wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) + 1u)); /* 0x0D9B46, 0x0D9BA8 */
    } else {
        uint8_t delay = rd8(m, a6 + 0x6Bu);           /* 0x0D9B4C-0x0D9B50, 0x0D9BAE-0x0D9BB2 */
        if (delay != 0u) {
            wr8(m, a6 + 0x6Bu, (uint8_t)(delay - 1u)); /* 0x0D9BFA */
        } else {
            uint16_t col = (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u);   /* 0x0D9B54-0x0D9B5C, 0x0D9BB4-0x0D9BBC */
            uint16_t row = (uint16_t)((rd16(m, a6 + 0xAu) >> 3) - 1u); /* 0x0D9B5E-0x0D9B66, 0x0D9BBE-0x0D9BC6 */
            uint16_t tile = map_cell(m, r->a[5] - 0xAD8u, row, col); /* 0x0D9B68-0x0D9B7A, 0x0D9BC8-0x0D9BDA */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | tile;
            if (tile != 0u || (rd8(m, a6 + 2u) & 2u) == 0u) { /* 0x0D9B7E-0x0D9B8A, 0x0D9BDE-0x0D9BEA */
                wr8(m, a6 + 0x6Cu, 1u);              /* 0x0D9B8C, 0x0D9BEC */
                wr8(m, a6 + 0x6Bu, 0xAu);            /* 0x0D9B92, 0x0D9BF2 */
            }
        }
    }
    r->a[7] += 4u;                                   /* 0x0D9B4A-0x0D9BFE: branch RTS */
    return 0;
}

/* ROM 0x0D9B28: select the floor or overhead collision behavior. */
static int h_0D9B28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    if (rd8(m, a6 + 0x67u) == 0u)                    /* 0x0D9B28-0x0D9B2C */
        return h_0D9B30(m, r);                       /* 0x0D9B30 fallthrough */

    uint16_t y = rd16(m, a6 + 0xAu);
    if (rd8(m, a6 + 0x64u) == 1u) {                  /* 0x0D9C00-0x0D9C06 */
        uint16_t previous_y = rd16(m, a6 + 0x62u);   /* 0x0D9C08 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | previous_y;
        if ((int16_t)previous_y <= (int16_t)y) {     /* 0x0D9C0C-0x0D9C10 */
            wr8(m, a6 + 0x64u, 2u);                  /* 0x0D9C12 */
            r->a[7] += 4u;                           /* 0x0D9C18 */
            return 0;
        }
        wr8(m, a6 + 0x64u, 0u);                      /* 0x0D9C1A */
    }
    uint8_t direction = rd8(m, a6 + 0x66u);          /* 0x0D9C1E-0x0D9C22 */
    if (rd8(m, a6 + 1u) & (direction ? 8u : 4u)) {   /* 0x0D9C24-0x0D9C2A, 0x0D9C80-0x0D9C86 */
        uint32_t x = rd32(m, a6 + 6u);
        wr32(m, a6 + 6u, direction ? x + r->d[5] : x - r->d[5]); /* 0x0D9C2C, 0x0D9C88 */
        wr8(m, a6 + 0x66u, direction ^ 1u);          /* 0x0D9C30, 0x0D9C8C */
        wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) + 1u)); /* 0x0D9C36, 0x0D9C92 */
    } else if ((int16_t)y > 0x38) {                  /* 0x0D9C3C-0x0D9C42, 0x0D9C98-0x0D9C9E */
        uint16_t col = (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u); /* 0x0D9C44-0x0D9C4A, 0x0D9CA0-0x0D9CA6 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | col;
        uint16_t step = 4u;                          /* 0x0D9C4C, 0x0D9CA8 */
        do {
            uint16_t row = (uint16_t)((y >> 3) - step - 2u); /* 0x0D9C50-0x0D9C5C, 0x0D9CAC-0x0D9CB8 */
            uint16_t tile = map_cell(m, r->a[5] - 0xAD8u, row, col); /* 0x0D9C5E-0x0D9C70, 0x0D9CBA-0x0D9CCC */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | tile;
            if (tile == 0u) {                        /* 0x0D9C74-0x0D9C76, 0x0D9CD0-0x0D9CD2 */
                wr8(m, a6 + 0x64u, 1u);              /* 0x0D9CDA */
                break;
            }
        } while (step-- != 0u);                      /* 0x0D9C7A, 0x0D9CD4 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | step;
    }
    r->a[7] += 4u;                                   /* 0x0D9C3A, 0x0D9C7E, 0x0D9C96, 0x0D9CD8, 0x0D9CE0 */
    return 0;
}

/* ROM 0x0D9DE0: move at charge speed and turn at the facing wall. */
static void charge_move(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t direction = rd8(m, a6 + 0x66u);          /* 0x0D9DE0-0x0D9DE4 */
    uint32_t x = rd32(m, a6 + 6u);
    uint32_t speed = r->d[5];
    wr32(m, a6 + 6u, direction ? x - speed : x + speed); /* 0x0D9DE6, 0x0D9E04 */
    if (rd8(m, a6 + 1u) & (direction ? 8u : 4u)) {   /* 0x0D9DEA-0x0D9DF0, 0x0D9E08-0x0D9E0E */
        uint8_t flags = rd8(m, a6 + 3u);
        wr8(m, a6 + 3u, direction ? (flags & 0xFEu) : (flags | 1u)); /* 0x0D9DF2, 0x0D9E10 */
        wr8(m, a6 + 0x66u, direction ? 0u : 1u);     /* 0x0D9DF8, 0x0D9E16 */
        wr32(m, a6 + 6u, x);                         /* 0x0D9DFE, 0x0D9E1A */
    }
    r->a[7] += 4u;                                   /* 0x0D9E1E */
}

/* ROM 0x0D9E4A: dispatch a charge phase. */
static int charge_phase(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t phase = rd8(m, a6 + 0x70u);
    r->d[0] = phase;                                  /* 0x0D9E4A-0x0D9E4C */
    push_long(m, r, 0x0D9E56u);                      /* 0x0D9E50 */
    uint16_t timer;
    uint32_t script = 0;
    switch (phase) {
    case 0:                                         /* ROM 0x0D9E6C: move through the opening phase. */
        push_long(m, r, 0x0D9E70u);                  /* 0x0D9E6C */
        charge_move(m, r);
        timer = (uint16_t)(rd16(m, a6 + 0x6Eu) - 1u);
        wr16(m, a6 + 0x6Eu, timer);                  /* 0x0D9E70 */
        if (timer & 0x8000u) {                       /* 0x0D9E74 */
            wr8(m, a6 + 0x70u, 1u);                 /* 0x0D9E76 */
            r->d[0] = 1u;                            /* 0x0D9E7A-0x0D9E7C */
            wr16(m, a6 + 0x6Eu, rd16(m, 0x0D9E68u)); /* 0x0D9E80 */
            script = 0x0D981Cu;                      /* 0x0D9E86 */
        }
        break;
    case 1:                                         /* ROM 0x0D9E9A: run or finish the second phase. */
        timer = (uint16_t)(rd16(m, a6 + 0x6Eu) - 1u);
        wr16(m, a6 + 0x6Eu, timer);                  /* 0x0D9E9A */
        if (timer & 0x8000u) {                       /* 0x0D9E9E */
            wr8(m, a6 + 0x70u, 2u);                 /* 0x0D9EA0 */
            r->d[0] = 2u;                            /* 0x0D9EA4-0x0D9EA6 */
            wr16(m, a6 + 0x6Eu, rd16(m, 0x0D9E6Au)); /* 0x0D9EAA */
            script = 0x0D983Cu;                      /* 0x0D9EB0-0x0D9EC2 */
        } else {
            push_long(m, r, 0x0D9EC8u);              /* 0x0D9EC4 */
            charge_move(m, r);
        }
        break;
    case 2:                                         /* ROM 0x0D9ECA: finish the charge cooldown. */
        timer = (uint16_t)(rd16(m, a6 + 0x6Eu) - 1u);
        wr16(m, a6 + 0x6Eu, timer);                  /* 0x0D9ECA */
        if (timer & 0x8000u) {                       /* 0x0D9ECE */
            wr8(m, a6 + 0x6Du, 0u);                 /* 0x0D9ED0 */
            wr16(m, a6 + 0x6Eu, 0u);                /* 0x0D9ED4 */
            wr8(m, a6 + 0x70u, 0u);                 /* 0x0D9ED8 */
            wr8(m, a6 + 0x71u, rd8(m, a6 + 0x71u) & 0xFEu); /* 0x0D9EDC */
            script = 0x0D97BCu;                      /* 0x0D9EE2 */
        }
        break;
    default:
        return -1;                                  /* 0x0D9E50: no captured target outside phases 0-2 */
    }
    if (script != 0u) {
        wr32(m, a6 + 0x26u, script);                  /* 0x0D9E86, 0x0D9EB0, 0x0D9EE2 */
        wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));    /* 0x0D9E8E, 0x0D9EB8, 0x0D9EEA */
        wr16(m, a6 + 0x2Eu, 0u);                    /* 0x0D9E94, 0x0D9EBE, 0x0D9EF0 */
    }
    r->a[7] += 8u;                                   /* 0x0D9E98, 0x0D9EC8, 0x0D9EF4; 0x0D9E56-0x0D9E58 */
    return 0;
}

/* ROM 0x0D9E20: reset the animation script on request. */
static void charge_animation(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t flags = rd8(m, a6 + 0x71u);              /* 0x0D9E20-0x0D9E26 */
    if (flags & 1u) {
        r->d[0] = rd8(m, a6 + 0x70u);                /* 0x0D9E28-0x0D9E2A */
        wr32(m, a6 + 0x26u, rd32(m, 0x0D9F42u + 4u * r->d[0])); /* 0x0D9E2E-0x0D9E36 */
        wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));    /* 0x0D9E38 */
        wr16(m, a6 + 0x2Eu, 0u);                    /* 0x0D9E3E */
        wr8(m, a6 + 0x71u, flags & 0xFEu);           /* 0x0D9E42 */
    }
    r->a[7] += 4u;                                   /* 0x0D9E48 */
}

/* ROM 0x0D9DD0: double the normal horizontal speed. */
static void charge_speed(const f3mem_t *m, f3regs_t *r)
{
    uint16_t index = rd16(m, r->a[6] + 0x4Cu);       /* 0x0D9DD0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | index;
    r->d[5] = rd32(m, 0x01BCE0u + 4u * (uint32_t)(int32_t)(int16_t)index) << 1; /* 0x0D9DD4-0x0D9DDC */
    r->a[7] += 4u;                                   /* 0x0D9DDE */
}

/* ROM 0x0D9DBC: advance the active charge and reschedule it. */
static int charge_tick(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0D9DC0u);                      /* 0x0D9DBC */
    charge_speed(m, r);
    push_long(m, r, 0x0D9DC4u);                      /* 0x0D9DC0 */
    if (charge_phase(m, r) < 0)
        return -1;
    push_long(m, r, 0x0D9DC8u);                      /* 0x0D9DC4 */
    charge_animation(m, r);
    wr32(m, r->a[4], 0x0D9DBCu);                     /* 0x0D9DC8 */
    r->a[7] += 4u;                                   /* 0x0D9DCE */
    return 0;
}

/* ROM 0x01C1A6: start the vertical motion and put the object in mode 2. */
static int start_motion(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], d0 = r->d[0], saved_a6 = r->a[6];
    uint32_t a6 = rd32(m, sp + 10u);                 /* 0x01C1A6-0x01C1AA */
    wr32(m, sp - 8u, d0);
    wr32(m, sp - 4u, saved_a6);
    r->a[6] = a6;
    wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x20u);      /* 0x01C1AE */
    wr32(m, a6 + 0x40u, rd32(m, sp + 4u));          /* 0x01C1B4 */
    wr32(m, sp - 12u, a6);                           /* 0x01C1BA */
    wr16(m, sp - 14u, 2u);                           /* 0x01C1BC */
    r->a[7] = sp - 14u;
    push_long(m, r, 0x01C1C4u);                      /* 0x01C1C0 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                   /* 0x01C1C4 */
    wr16(m, a6 + 0x48u, rd16(m, a6 + 0xAu));        /* 0x01C1C8 */
    uint8_t direction = (uint8_t)rd16(m, sp + 8u);   /* 0x01C1CE */
    wr8(m, a6 + 0x52u, direction);                    /* 0x01C1D2 */
    wr8(m, a6 + 0x53u, direction);                    /* 0x01C1D6 */
    wr16(m, a6 + 0x56u, 0u);                         /* 0x01C1DA */
    r->d[0] = d0;                                    /* 0x01C1E0 */
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                               /* 0x01C1E4 */
    return 0;
}

/* ROM 0x01C16C: initiate a hop using the hop velocity table. */
static int enter_motion(const f3mem_t *m, f3regs_t *r, uint32_t table,
                        uint32_t motion_return, uint32_t mode_return)
{
    uint32_t sp = r->a[7], a6 = rd32(m, sp + 6u);
    uint32_t d0 = r->d[0], d1 = r->d[1], saved_a6 = r->a[6];
    uint16_t direction = rd16(m, sp + 4u);
    uint16_t index = rd16(m, a6 + 0x4Cu);
    uint32_t velocity = rd32(m, table + 4u * (uint32_t)(int32_t)(int16_t)index);
    wr32(m, sp - 12u, d0);                           /* 0x01C132, 0x01C16C */
    wr32(m, sp - 8u, d1);
    wr32(m, sp - 4u, saved_a6);
    r->a[6] = a6;                                    /* 0x01C136, 0x01C170 */
    r->d[0] = (d0 & 0xFFFF0000u) | direction;        /* 0x01C13A, 0x01C174 */
    r->d[1] = velocity;                              /* 0x01C13E-0x01C142, 0x01C178-0x01C17C */
    wr32(m, sp - 16u, a6);                           /* 0x01C14A, 0x01C184 */
    wr16(m, sp - 18u, direction);                    /* 0x01C14C, 0x01C186 */
    wr32(m, sp - 22u, velocity);                     /* 0x01C14E, 0x01C188 */
    r->a[7] = sp - 22u;
    push_long(m, r, motion_return);                  /* 0x01C150, 0x01C18A */
    if (start_motion(m, r) < 0)
        return -1;
    r->a[7] += 10u;                                  /* 0x01C154, 0x01C18E */
    wr32(m, sp - 16u, a6);                           /* 0x01C158, 0x01C192 */
    wr16(m, sp - 18u, 2u);                           /* 0x01C15A, 0x01C194 */
    r->a[7] = sp - 18u;
    push_long(m, r, mode_return);                    /* 0x01C15E, 0x01C198 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                   /* 0x01C162, 0x01C19C */
    r->d[0] = d0;                                    /* 0x01C166, 0x01C1A0 */
    r->d[1] = d1;
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                               /* 0x01C16A, 0x01C1A4 */
    return 0;
}

/* ROM 0x0D9D76: consume a queued hop. */
static int pending_hop(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], sp = r->a[7];
    if (rd8(m, a6 + 0x6Cu) != 0u) {                  /* 0x0D9D76-0x0D9D7A */
        wr32(m, sp - 4u, a6);                        /* 0x0D9D7C */
        wr16(m, sp - 6u, rd8(m, a6 + 0x66u) ? 0xFFFFu : 1u); /* 0x0D9D7E-0x0D9D8A */
        r->a[7] = sp - 6u;
        push_long(m, r, 0x0D9D94u);                  /* 0x0D9D8E */
        if (enter_motion(m, r, 0x01BDACu, 0x01C18Eu, 0x01C19Cu) < 0)
            return -1;
        r->a[7] += 6u;                               /* 0x0D9D94 */
        wr8(m, a6 + 0x6Cu, 0u);                      /* 0x0D9D98 */
    }
    r->a[7] += 4u;                                   /* 0x0D9D9C */
    return 0;
}

/* ROM 0x0D99FE: dispatch the queued hop and return. */
static int h_0D99FE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0D9A02u);                      /* 0x0D99FE */
    if (pending_hop(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                   /* 0x0D9A02 */
    return 0;
}

/* ROM 0x0D9CE2: record the current height and queue the turn animation, or dispatch a hop. */
static int h_0D9CE2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    if (rd8(m, a6 + 0x64u) == 0u)                     /* 0x0D9CE2-0x0D9CE6 */
        return h_0D99FE(m, r);                       /* 0x0D9D28 */
    wr16(m, a6 + 0x62u, rd16(m, a6 + 0xAu));         /* 0x0D9CE8-0x0D9CEE */
    wr32(m, r->a[4], 0x0D9D34u);                     /* 0x0D9D2C */
    r->a[7] += 4u;                                   /* 0x0D9D32 */
    return 0;
}
/* ROM 0x0D9D9E: queue a turn after thirty wall contacts while idle. */
static void queue_turn(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    if (rd8(m, a6 + 0x64u) == 0u && rd8(m, a6 + 0x6Au) == 0x1Eu) { /* 0x0D9D9E-0x0D9DAA */
        wr8(m, a6 + 0x6Au, 0u);                     /* 0x0D9DAC */
        wr8(m, a6 + 0x64u, 3u);                     /* 0x0D9DB0 */
    }
    r->a[7] += 4u;                                  /* 0x0D9DB6 */
}

int Bb_0D99C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    wr8(m, a6 + 2u, rd8(m, a6 + 2u) & 0xE7u);      /* 0x0D99C4-0x0D99CA */
    wr8(m, a6 + 0x71u, rd8(m, a6 + 0x71u) & 0xFDu); /* 0x0D99D0 */
    push_long(m, r, 0x0D99DAu);                      /* 0x0D99D6 */
    h_0D9A5E(m, r);
    push_long(m, r, 0x0D99DEu);                      /* 0x0D99DA */
    h_0D9A14(m, r);
    r->d[0] = rd8(m, a6 + 0x6Du);                    /* 0x0D99DE-0x0D99E0 */
    push_long(m, r, 0x0D99EAu);                      /* 0x0D99E4 */
    uint32_t handler = rd32(m, 0x0D9A04u + 4u * r->d[0]);
    switch (handler) {
    case 0x0D9B28u: h_0D9B28(m, r); break;
    case 0x0D9AF8u: h_0D9AF8(m, r); break;
    case 0x0D9B30u: h_0D9B30(m, r); break;
    case 0x0D9DBCu:
        if (charge_tick(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    push_long(m, r, 0x0D99F0u);                      /* 0x0D99EA-0x0D99EC */
    h_0D9A22(m, r);
    wr32(m, r->a[4], 0x0D99C4u);                     /* 0x0D99F0 */
    push_long(m, r, 0x0D99FAu);                      /* 0x0D99F6 */
    queue_turn(m, r);
    return h_0D9CE2(m, r);                           /* 0x0D99FA */
}
