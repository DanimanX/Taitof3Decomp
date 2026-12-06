/* ROM 0x0D4148: update this enemy's movement and choose its next handler.
 * Fix: the 0x2160 probe frames (movem.l d0/a0, pushed map/row/column and return addresses) and D0 = row at each probe.
 * Fixed (stack compare): map_cell was a plain helper: missing 0x2160 arg pushes + movem.l d0/a0 frame; D0 = row at the probe
 */
#include "bb_auto.h"

/* ROM 0x002160: look up a cell in the 36-column map. The callee saves D0/A0
 * and returns the byte as a word in its stack arguments. */
static void read_map_tile(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0101u);                           /* 0x002160 movem.l d0/a0,-(a7) */
    uint32_t map = rd32(m, sp + 4u);                     /* 0x002164 */
    uint16_t row = rd16(m, sp + 10u);                    /* 0x002168 */
    int16_t offset = (int16_t)(uint16_t)(row * 0x24u + rd16(m, sp + 12u)); /* 0x00216C-0x002170 */
    wr16(m, sp + 8u, rd8(m, map + (uint32_t)(int32_t)offset)); /* 0x002174-0x00217C */
    r->a[7] = sp + 4u;                                   /* 0x002180-0x002184 */
}

/* Push the 0x2160 arguments (column, row, 0, map, return) and return the cell. */
static uint16_t probe_cell(const f3mem_t *m, f3regs_t *r, uint32_t map,
                           uint16_t row, uint16_t column, uint32_t ret)
{
    push_word(m, r, column);                             /* 0x0D426E / 0x0D42CE / 0x0D4378 / 0x0D452C */
    push_word(m, r, row);                                /* 0x0D4278 / 0x0D42D8 / 0x0D4384 / 0x0D452E */
    push_word(m, r, 0u);                                 /* 0x0D427A / 0x0D42DA / 0x0D4386 / 0x0D4530 */
    push_long(m, r, map);                                /* 0x0D427E / 0x0D42DE / 0x0D438A / 0x0D4534 pea -$ad8(a5) */
    push_long(m, r, ret);                                /* 0x0D4282 / 0x0D42E2 / 0x0D438E / 0x0D4538 jsr $2160.l */
    read_map_tile(m, r);
    uint16_t cell = rd16(m, r->a[7] + 4u);
    r->a[7] += 10u;                                      /* 0x0D428C / 0x0D42E8 / 0x0D4398 / 0x0D4542 lea $a(a7),a7 */
    return cell;
}

/* ROM 0x0D4192: load the enemy's horizontal speed into D5. */
static int h_0D4192(const f3mem_t *m, f3regs_t *r)
{
    uint16_t speed_class = rd16(m, r->a[6] + 0x4Cu);         /* 0x0D4192 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | speed_class;
    r->d[5] = rd32(m, 0x0001BCE0u + (uint32_t)(int32_t)(int16_t)speed_class * 4u); /* 0x0D4196 */
    r->a[7] += 4u;                                           /* 0x0D419E */
    return 0;
}

/* ROM 0x0D41A0: move horizontally by D5 and set the facing bit. */
static int h_0D41A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint32_t x = rd32(m, enemy + 6u);
    uint8_t sprite = rd8(m, enemy + 3u);

    if (rd8(m, enemy + 0x66u) == 0u) {                      /* 0x0D41A0-0x0D41A4 */
        wr32(m, enemy + 6u, x + r->d[5]);                   /* 0x0D41A6 */
        wr8(m, enemy + 3u, sprite & (uint8_t)~1u);           /* 0x0D41AA */
    } else {
        wr32(m, enemy + 6u, x - r->d[5]);                   /* 0x0D41B2 */
        wr8(m, enemy + 3u, sprite | 1u);                     /* 0x0D41B6 */
    }
    r->a[7] += 4u;                                           /* 0x0D41B0 / 0x0D41BC */
    return 0;
}

/* ROM 0x0D41BE: classify the target's height and tick the movement timer.
 * On expiry, reload it and toggle the movement mode. */
static int h_0D41BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint32_t target = rd32(m, enemy + 0x7Cu);               /* 0x0D41BE */
    uint16_t dy = (uint16_t)(rd16(m, target + 0x0Au) - rd16(m, enemy + 0x0Au)); /* 0x0D41C2-0x0D41C6 */
    uint16_t timer;

    r->a[0] = target;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | dy;
    if (dy == 0u) {                                         /* 0x0D41CA */
        wr8(m, enemy + 0x6Au, 0u);                          /* 0x0D41CC */
        wr8(m, enemy + 0x64u, 0u);                          /* 0x0D41D0 */
        wr8(m, enemy + 0x6Du, 2u);                          /* 0x0D41D4 */
    } else if (dy & 0x8000u) {                              /* 0x0D41DC-0x0D41DE */
        wr8(m, enemy + 0x6Du, 0u);                          /* 0x0D41E0 */
    } else {
        wr8(m, enemy + 0x64u, 0u);                          /* 0x0D41E6 */
        wr8(m, enemy + 0x6Du, 1u);                          /* 0x0D41EA */
    }
    timer = (uint16_t)(rd16(m, enemy + 0x60u) - 1u);
    wr16(m, enemy + 0x60u, timer);                          /* 0x0D41F0 */
    if (timer & 0x8000u) {                                  /* 0x0D41F4 */
        uint16_t period = rd16(m, enemy + 0x7Au);           /* 0x0D41F6 */

        r->d[1] = (r->d[1] & 0xFFFF0000u) | period;
        wr16(m, enemy + 0x60u, period);                     /* 0x0D41FA */
        wr8(m, enemy + 0x64u, 0u);                          /* 0x0D41FE */
        wr8(m, enemy + 0x67u, rd8(m, enemy + 0x67u) ^ 1u);  /* 0x0D4202 */
    }
    r->a[7] += 4u;                                           /* 0x0D4208 */
    return 0;
}

/* ROM 0x0D420A: undo horizontal movement at a wall and turn around. */
static int h_0D420A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint8_t walls = rd8(m, enemy + 1u);

    if (walls & 0x0Cu) {                                   /* 0x0D420A-0x0D4210 / 0x0D4222-0x0D4228 */
        uint32_t x = rd32(m, enemy + 6u);

        wr32(m, enemy + 6u, (walls & 4u) ? x - r->d[5] : x + r->d[5]); /* 0x0D4212 / 0x0D422A */
        wr8(m, enemy + 0x66u, rd8(m, enemy + 0x66u) ^ 1u); /* 0x0D4216 / 0x0D422E */
        wr8(m, enemy + 0x6Au, (uint8_t)(rd8(m, enemy + 0x6Au) + 1u)); /* 0x0D421C / 0x0D4234 */
    }
    r->a[7] += 4u;                                         /* 0x0D4220 / 0x0D4238 */
    return 0;
}

/* ROM 0x0D423A: turn at walls, request a short jump near a ledge, or
 * search up to five rows for a passage in the alternate movement mode. */
static int move_above_or_level(const f3mem_t *m, f3regs_t *r, uint8_t mode)
{
    uint32_t enemy = r->a[6];
    uint32_t map = r->a[5] - 0x0AD8u;
    uint8_t direction = rd8(m, enemy + 0x66u);
    uint8_t wall = direction == 0u ? 4u : 8u;
    uint16_t x, y, column;

    if (mode != 0u && rd8(m, enemy + 0x64u) == 1u) {        /* 0x0D4312-0x0D4318 */
        uint16_t height = rd16(m, enemy + 0x62u);             /* 0x0D431A */

        r->d[0] = (r->d[0] & 0xFFFF0000u) | height;
        if ((int16_t)height <= (int16_t)rd16(m, enemy + 0x0Au)) { /* 0x0D431E-0x0D4322 */
            uint16_t timer = rd16(m, enemy + 0x7Au) >> 1;     /* 0x0D432A-0x0D432E */

            wr8(m, enemy + 0x64u, 2u);                      /* 0x0D4324 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | timer;
            wr16(m, enemy + 0x6Eu, timer);                  /* 0x0D4330 */
            goto done;
        }
        wr8(m, enemy + 0x64u, 0u);                          /* 0x0D4336 */
    }

    if (rd8(m, enemy + 1u) & wall) {                        /* 0x0D4242-0x0D4250 / 0x0D42AC / 0x0D433A-0x0D4346 / 0x0D43A8 */
        if (mode != 0u) {                                   /* 0x0D4348 / 0x0D43B0 */
            uint32_t position = rd32(m, enemy + 6u);

            wr32(m, enemy + 6u, direction == 0u ? position - r->d[5] : position + r->d[5]);
        }
        wr8(m, enemy + 0x66u, direction ^ 1u);               /* 0x0D4252 / 0x0D42B4 / 0x0D434C / 0x0D43B4 */
        wr8(m, enemy + 0x6Au, (uint8_t)(rd8(m, enemy + 0x6Au) + 1u)); /* 0x0D4258 / 0x0D42BA / 0x0D4352 / 0x0D43BA */
        goto done;
    }

    if (mode == 0u) {
        uint8_t cooldown = rd8(m, enemy + 0x6Bu);            /* 0x0D425E / 0x0D42C0 */
        uint16_t cell;

        if (cooldown != 0u) {
            wr8(m, enemy + 0x6Bu, (uint8_t)(cooldown - 1u)); /* 0x0D430C */
            goto done;
        }
        x = rd16(m, enemy + 6u);                            /* 0x0D4266 / 0x0D42C6 */
        y = rd16(m, enemy + 0x0Au);                         /* 0x0D4270 / 0x0D42D0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((y >> 3) - 1u); /* 0x0D4270-0x0D4278 move.w d0,-(a7): the callee saves D0 */
        cell = probe_cell(m, r, map, (uint16_t)((y >> 3) - 1u), (uint16_t)((x >> 3) - 2u),
                          direction == 0u ? 0x0D4288u : 0x0D42E8u); /* 0x0D426A-0x0D4290 / 0x0D42CA-0x0D42F0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | cell;
        if (cell != 0u || !(rd8(m, enemy + 2u) & 2u)) {      /* 0x0D4292-0x0D429A / 0x0D42F2-0x0D42FA */
            wr8(m, enemy + 0x6Cu, 1u);                      /* 0x0D429E / 0x0D42FE */
            wr8(m, enemy + 0x6Bu, 0x0Au);                   /* 0x0D42A4 / 0x0D4304 */
        }
        goto done;
    }

    uint16_t timer = rd16(m, enemy + 0x6Eu);                  /* 0x0D4358 / 0x0D43C0 */
    if (!(timer & 0x8000u)) {
        wr16(m, enemy + 0x6Eu, (uint16_t)(timer - 1u));       /* 0x0D435E / 0x0D43C6 */
        goto done;
    }
    y = rd16(m, enemy + 0x0Au);
    if ((int16_t)y <= 0x38)                                 /* 0x0D4364-0x0D436A / 0x0D43CC-0x0D43D2 */
        goto done;
    x = rd16(m, enemy + 6u);
    column = direction == 0u ? (uint16_t)((x >> 3) - 2u) :
                              (uint16_t)((uint16_t)(x - 0x10u) >> 3); /* 0x0D436C-0x0D4372 / 0x0D43D4-0x0D43DC */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | column;
    for (int16_t row_offset = 4; row_offset >= 0; row_offset--) { /* 0x0D4374 / 0x0D43DE */
        uint16_t row = (uint16_t)((y >> 3) - row_offset - 2u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | row;            /* 0x0D437A-0x0D4384 move.w d0,-(a7): the callee saves D0 */
        uint16_t cell = probe_cell(m, r, map, row, column,
                                   direction == 0u ? 0x0D4394u : 0x0D43FEu); /* 0x0D4378-0x0D439C / 0x0D43E2-0x0D4406 */

        r->d[0] = (r->d[0] & 0xFFFF0000u) | cell;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)row_offset;
        if (cell == 0u) {                                   /* 0x0D439E / 0x0D4408 */
            wr8(m, enemy + 0x64u, 1u);                      /* 0x0D4410 */
            goto done;
        }
    }
    r->d[2] |= 0xFFFFu;                                      /* 0x0D43A2 / 0x0D440A */
done:
    r->a[7] += 4u;                                           /* rts */
    return 0;
}

/* ROM 0x0D44D4: prepare a jump when the turn counter reaches thirty. */
static int h_0D44D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 0x64u) == 0u && rd8(m, enemy + 0x6Au) == 0x1Eu) { /* 0x0D44D4-0x0D44E0 */
        wr8(m, enemy + 0x6Au, 0u);                         /* 0x0D44E2 */
        wr8(m, enemy + 0x64u, 3u);                         /* 0x0D44E6 */
    }
    r->a[7] += 4u;                                         /* 0x0D44EC */
    return 0;
}

/* ROM 0x01C1A6: initialize the jump's velocity, height and direction. */
static int launch_short(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_d0 = r->d[0], saved_a6 = r->a[6];
    uint32_t enemy = rd32(m, sp + 10u);
    uint8_t direction;

    push_long(m, r, saved_a6);                              /* 0x01C1A6 */
    push_long(m, r, saved_d0);
    r->a[6] = enemy;                                        /* 0x01C1AA */
    wr8(m, enemy + 1u, rd8(m, enemy + 1u) | 0x20u);         /* 0x01C1AE */
    wr32(m, enemy + 0x40u, rd32(m, sp + 4u));               /* 0x01C1B4 */
    push_long(m, r, enemy);                                /* 0x01C1BA */
    push_word(m, r, 2u);                                   /* 0x01C1BC */
    push_long(m, r, 0x0001C1C4u);                          /* 0x01C1C0 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                         /* 0x01C1C4 */
    wr16(m, enemy + 0x48u, rd16(m, enemy + 0x0Au));         /* 0x01C1C8 */
    direction = (uint8_t)rd16(m, sp + 8u);                  /* 0x01C1CE */
    wr8(m, enemy + 0x52u, direction);                      /* 0x01C1D2 */
    wr8(m, enemy + 0x53u, direction);                      /* 0x01C1D6 */
    wr16(m, enemy + 0x56u, 0u);                            /* 0x01C1DA */
    r->d[0] = saved_d0;                                    /* 0x01C1E0 */
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                                     /* 0x01C1E4 */
    return 0;
}

/* ROM 0x01C16C: start a directional jump using the short-jump speed table. */
static int short_jump(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_d0 = r->d[0], saved_d1 = r->d[1], saved_a6 = r->a[6];
    uint32_t enemy = rd32(m, sp + 6u);
    uint16_t direction = rd16(m, sp + 4u);
    int16_t speed_class = (int16_t)rd16(m, enemy + 0x4Cu);   /* 0x01C178 */

    push_long(m, r, saved_a6);                              /* 0x01C16C */
    push_long(m, r, saved_d1);
    push_long(m, r, saved_d0);
    r->a[6] = enemy;                                        /* 0x01C170 */
    r->d[0] = set_word(saved_d0, direction);                /* 0x01C174 */
    r->d[1] = rd32(m, 0x0001BDACu + (uint32_t)(int32_t)speed_class * 4u); /* 0x01C17C */
    push_long(m, r, enemy);                                /* 0x01C184 */
    push_word(m, r, direction);                            /* 0x01C186 */
    push_long(m, r, r->d[1]);                              /* 0x01C188 */
    push_long(m, r, 0x0001C18Eu);                          /* 0x01C18A */
    if (launch_short(m, r) < 0)
        return -1;
    r->a[7] += 10u;                                        /* 0x01C18E */
    push_long(m, r, enemy);                                /* 0x01C192 */
    push_word(m, r, 2u);                                   /* 0x01C194 */
    push_long(m, r, 0x0001C19Cu);                          /* 0x01C198 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                         /* 0x01C19C */
    r->d[0] = saved_d0;                                    /* 0x01C1A0 */
    r->d[1] = saved_d1;
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                                     /* 0x01C1A4 */
    return 0;
}

/* ROM 0x0D44AC: consume a pending short-jump request. */
static int h_0D44AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 0x6Cu) != 0u) {                      /* 0x0D44AC-0x0D44B0 */
        push_long(m, r, enemy);                             /* 0x0D44B2 */
        push_word(m, r, rd8(m, enemy + 0x66u) == 0u ? 1u : 0xFFFFu); /* 0x0D44B4-0x0D44C0 */
        push_long(m, r, 0x000D44CAu);                       /* 0x0D44C4 */
        if (short_jump(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                      /* 0x0D44CA */
        wr8(m, enemy + 0x6Cu, 0u);                          /* 0x0D44CE */
    }
    r->a[7] += 4u;                                         /* 0x0D44D2 */
    return 0;
}

/* ROM 0x0D44F2: when a side collision occurs, probe behind the enemy
 * and turn into a jump if that map cell is blocked. */
static int h_0D44F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 1u) & 2u) {                          /* 0x0D44F2-0x0D44F8 */
        uint16_t x = rd16(m, enemy + 6u);

        if ((int16_t)x >= 0x20 && (int16_t)x <= 0x120) {    /* 0x0D44FC-0x0D450C */
            int facing_left = rd8(m, enemy + 0x66u) != 0u; /* 0x0D4518 */
            uint16_t column = (uint16_t)((x >> 3) - (facing_left ? 0u : 4u)); /* 0x0D4510-0x0D4522 */
            uint16_t row = (uint16_t)((rd16(m, enemy + 0x0Au) >> 3) - 6u); /* 0x0D4524-0x0D452A */
            r->d[0] = set_word(r->d[0], column);            /* 0x0D452C move.w d0,-(a7): the callee saves D0 */
            uint16_t cell = probe_cell(m, r, r->a[5] - 0x0AD8u, row, column, 0x0D453Eu); /* 0x0D452C-0x0D4542 */

            r->d[1] = set_word(r->d[1], row);
            r->d[0] = set_word(r->d[0], cell);
            if (cell != 0u) {                              /* 0x0D4546-0x0D4548 */
                uint8_t sprite = rd8(m, enemy + 3u);        /* 0x0D4554 / 0x0D4576 */
                uint8_t flags = rd8(m, enemy);              /* 0x0D455A / 0x0D457C */

                wr8(m, enemy + 0x66u, facing_left ? 0u : 1u); /* 0x0D4550 / 0x0D4570 */
                wr8(m, enemy + 3u, facing_left ? sprite & (uint8_t)~1u : sprite | 1u);
                wr8(m, enemy, facing_left ? flags & (uint8_t)~2u : flags | 2u);
                push_long(m, r, enemy);                     /* 0x0D455E / 0x0D4580 */
                push_word(m, r, facing_left ? 1u : 0xFFFFu); /* 0x0D4560 / 0x0D4582 */
                push_long(m, r, facing_left ? 0x000D456Au : 0x000D458Cu); /* 0x0D4564 / 0x0D4586 */
                if (Bb_01C132(m, r) < 0)
                    return -1;
                r->a[7] += 6u;                              /* 0x0D456A / 0x0D458C */
            }
        }
    }
    r->a[7] += 4u;                                         /* 0x0D4590 */
    return 0;
}

/* ROM 0x0D417C: process a requested short jump, then test for a rebound. */
static int h_0D417C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000D4180u);                           /* 0x0D417C */
    if (h_0D44AC(m, r) < 0)
        return -1;
    push_long(m, r, 0x000D4184u);                           /* 0x0D4180 */
    if (h_0D44F2(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                         /* 0x0D4184 */
    return 0;
}

/* ROM 0x0D4418: when preparing a jump, save the current height and
 * install the delay handler. Otherwise continue with the jump checks. */
static int h_0D4418(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 0x64u) == 0u)                        /* 0x0D4418-0x0D441C */
        return h_0D417C(m, r);                             /* 0x0D445E */
    wr16(m, enemy + 0x62u, rd16(m, enemy + 0x0Au));         /* 0x0D441E */
    wr32(m, r->a[4], 0x000D446Au);                          /* 0x0D4424 / 0x0D4462 */
    r->a[7] += 4u;                                         /* 0x0D4468 */
    return 0;
}

int Bb_0D4148(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], handler;
    uint8_t flags;

    wr32(m, r->a[4], 0x000D4148u);                          /* 0x0D4148 */
    flags = rd8(m, enemy + 2u);
    wr8(m, enemy + 2u, flags & (uint8_t)~0x18u);            /* 0x0D414E-0x0D4154 */
    push_long(m, r, 0x000D415Eu);                           /* 0x0D415A */
    h_0D41BE(m, r);
    push_long(m, r, 0x000D4162u);                           /* 0x0D415E */
    h_0D4192(m, r);
    r->d[0] = rd8(m, enemy + 0x6Du);                        /* 0x0D4162-0x0D4164 */
    handler = rd32(m, 0x000D4186u + r->d[0] * 4u);          /* 0x0D4168 */
    push_long(m, r, 0x000D416Eu);
    switch (handler) {
    case 0x000D423Au:
        move_above_or_level(m, r, rd8(m, enemy + 0x67u)); /* 0x0D423A-0x0D423E */
        break;
    case 0x000D420Au:
        h_0D420A(m, r);
        break;
    case 0x000D4242u:                                      /* enter below the mode test */
        move_above_or_level(m, r, 0u);
        break;
    default:
        return -1;
    }
    push_long(m, r, 0x000D4174u);                           /* 0x0D4170 */
    h_0D41A0(m, r);
    push_long(m, r, 0x000D4178u);                           /* 0x0D4174 */
    h_0D44D4(m, r);
    return h_0D4418(m, r);                                 /* 0x0D4178 */
}
