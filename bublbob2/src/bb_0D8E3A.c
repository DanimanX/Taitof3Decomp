/* ROM 0x0D8E3A: clear contact flags, walk while the jump sequence is idle
 * and update the jump sequence. */

#include "bb_auto.h"

/* ROM 0x0D8E74: step right or reverse at a right wall. */
static int walk_right(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 1u) & 4u) {                  /* 0x0D8E74-0x0D8E7A */
        wr8(m, enemy + 0x60u, 1u);                  /* 0x0D8E7C-0x0D8E82 */
    } else {
        wr8(m, enemy + 0x68u, rd8(m, enemy + 0x68u) + 1u); /* 0x0D8E84 */
        wr32(m, enemy + 6u, rd32(m, enemy + 6u) + 0x10000u); /* 0x0D8E88 */
        wr8(m, enemy + 3u, rd8(m, enemy + 3u) & 0xFEu); /* 0x0D8E90 */
    }
    r->a[7] += 4u;                                  /* 0x0D8E96 */
    return 0;
}

/* ROM 0x0D8E98: step left or reverse at a left wall. */
static int walk_left(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 1u) & 8u) {                  /* 0x0D8E98-0x0D8E9E */
        wr8(m, enemy + 0x60u, 0u);                  /* 0x0D8EA0-0x0D8EA4 */
    } else {
        wr8(m, enemy + 0x68u, rd8(m, enemy + 0x68u) + 1u); /* 0x0D8EA6 */
        wr32(m, enemy + 6u, rd32(m, enemy + 6u) - 0x10000u); /* 0x0D8EAA */
        wr8(m, enemy + 3u, rd8(m, enemy + 3u) | 1u); /* 0x0D8EB2 */
    }
    r->a[7] += 4u;                                  /* 0x0D8EB8 */
    return 0;
}

/* ROM 0x0D8EBA: start the jump sequence after 40 walking steps. */
static int start_jump_sequence(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if ((int8_t)rd8(m, enemy + 0x68u) >= 0x28) {    /* 0x0D8EBA-0x0D8EC0 */
        wr8(m, enemy + 0x68u, 0u);                  /* 0x0D8EC2 */
        wr8(m, enemy + 0x63u, 0u);                  /* 0x0D8EC6 */
        wr8(m, enemy + 0x69u, rd8(m, enemy + 0x69u) | 1u); /* 0x0D8ECA */
    }
    r->a[7] += 4u;                                  /* 0x0D8ED0 */
    return 0;
}

/* ROM 0x01C1A6: install the vertical velocity and switch to airborne mode. */
static int launch(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_d0 = r->d[0], saved_a6 = r->a[6];
    uint32_t enemy;
    uint16_t direction;

    push_movem(m, r, 0x4001u);                      /* 0x01C1A6 */
    enemy = rd32(m, sp + 10u);                      /* 0x01C1AA */
    r->a[6] = enemy;
    wr8(m, enemy + 1u, rd8(m, enemy + 1u) | 0x20u); /* 0x01C1AE */
    wr32(m, enemy + 0x40u, rd32(m, sp + 4u));        /* 0x01C1B4 */
    push_long(m, r, enemy);                         /* 0x01C1BA */
    push_word(m, r, 2u);                            /* 0x01C1BC */
    push_long(m, r, 0x0001C1C4u);                   /* 0x01C1C0 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                  /* 0x01C1C4 */
    wr16(m, enemy + 0x48u, rd16(m, enemy + 0xAu));   /* 0x01C1C8 */
    direction = rd16(m, sp + 8u);                   /* 0x01C1CE */
    wr8(m, enemy + 0x52u, (uint8_t)direction);       /* 0x01C1D2 */
    wr8(m, enemy + 0x53u, (uint8_t)direction);       /* 0x01C1D6 */
    wr16(m, enemy + 0x56u, 0u);                     /* 0x01C1DA */
    r->d[0] = saved_d0;                             /* 0x01C1E0 */
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                              /* 0x01C1E4 */
    return 0;
}

/* ROM 0x0D8EFC: launch with the velocity for this jump index and the
 * horizontal direction from the walking state. */
static int jump_step(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 0x69u) & 1u) {               /* 0x0D8EFC-0x0D8F02 */
        uint32_t direction = rd8(m, enemy + 0x60u);  /* 0x0D8F04-0x0D8F06 */
        uint32_t index = rd8(m, enemy + 0x63u);      /* 0x0D8F12-0x0D8F14 */

        r->d[0] = rd16(m, 0x000D8F4Eu + direction * 2u); /* 0x0D8F0A, 0x0D8F0E-0x0D8F10 nop */
        r->d[1] = rd32(m, 0x000D8F3Au + index * 4u); /* 0x0D8F18, 0x0D8F1C-0x0D8F1E nop */
        if (rd16(m, enemy + 0x4Cu) & 0x8000u)       /* 0x0D8F20-0x0D8F24 */
            r->d[1] = (r->d[1] >> 1) | (r->d[1] & 0x80000000u); /* 0x0D8F26 */
        push_long(m, r, enemy);                     /* 0x0D8F28 */
        push_word(m, r, (uint16_t)r->d[0]);          /* 0x0D8F2A */
        push_long(m, r, r->d[1]);                   /* 0x0D8F2C */
        push_long(m, r, 0x000D8F34u);               /* 0x0D8F2E */
        if (launch(m, r) < 0)
            return -1;
        r->a[7] += 10u;                             /* 0x0D8F34 */
    }
    r->a[7] += 4u;                                  /* 0x0D8F38 */
    return 0;
}

/* ROM 0x0D8ED2: launch the current jump and advance or reset the sequence. */
static int advance_jump(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 0x69u) & 1u) {               /* 0x0D8ED2-0x0D8ED8 */
        push_long(m, r, 0x000D8EDEu);               /* 0x0D8EDA */
        if (jump_step(m, r) < 0)
            return -1;
        uint8_t index = rd8(m, enemy + 0x63u);

        if ((int8_t)index >= 4) {                   /* 0x0D8EDE-0x0D8EE4 */
            wr8(m, enemy + 0x69u, rd8(m, enemy + 0x69u) & 0xFEu); /* 0x0D8EE6 */
            wr8(m, enemy + 0x63u, 0u);              /* 0x0D8EEC */
            wr8(m, enemy + 0x68u, 0u);              /* 0x0D8EF0-0x0D8EF4 */
        } else {
            wr8(m, enemy + 0x63u, index + 1u);      /* 0x0D8EF6 */
        }
    }
    r->a[7] += 4u;                                  /* 0x0D8EFA */
    return 0;
}

int Bb_0D8E3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    wr8(m, enemy + 2u, rd8(m, enemy + 2u) & 0xE6u); /* 0x0D8E3A-0x0D8E46 */
    if (!(rd8(m, enemy + 0x69u) & 1u)) {             /* 0x0D8E4C-0x0D8E52 */
        r->d[0] = rd8(m, enemy + 0x60u);             /* 0x0D8E54-0x0D8E56 */
        push_long(m, r, 0x000D8E60u);               /* 0x0D8E5A */
        switch (rd32(m, 0x000D8E6Cu + r->d[0] * 4u)) {
        case 0x000D8E74u:
            walk_right(m, r);
            break;
        case 0x000D8E98u:
            walk_left(m, r);
            break;
        default:
            return -1;
        }
    }
    push_long(m, r, 0x000D8E66u);                   /* 0x0D8E62 */
    start_jump_sequence(m, r);
    push_long(m, r, 0x000D8E6Au);                   /* 0x0D8E66 */
    if (advance_jump(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                  /* 0x0D8E6A */
    return 0;
}
