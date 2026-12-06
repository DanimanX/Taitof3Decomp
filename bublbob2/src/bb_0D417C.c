/* ROM 0x0D417C: process a requested short jump, then test for a rebound.
 * Fix: the 0x2160 probe frame (movem.l d0/a0, pushed map/row/column and return address) with D0 = column.
 * Fixed (stack compare): same: 0x2160 arg pushes + movem.l d0/a0 frame; D0 = column at the probe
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
    push_word(m, r, column);                             /* 0x0D452C move.w d0,-(a7) */
    push_word(m, r, row);                                /* 0x0D452E move.w d1,-(a7) */
    push_word(m, r, 0u);                                 /* 0x0D4530 move.w #0,-(a7) */
    push_long(m, r, map);                                /* 0x0D4534 pea -$ad8(a5) */
    push_long(m, r, ret);                                /* 0x0D4538 jsr $2160.l */
    read_map_tile(m, r);
    uint16_t cell = rd16(m, r->a[7] + 4u);
    r->a[7] += 10u;                                      /* 0x0D4542 lea $a(a7),a7 */
    return cell;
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
int Bb_0D417C(const f3mem_t *m, f3regs_t *r)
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
