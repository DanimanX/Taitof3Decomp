/* ROM 0x0D8ED2: launch the current jump and advance or reset the sequence. */

#include "bb_auto.h"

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

int Bb_0D8ED2(const f3mem_t *m, f3regs_t *r)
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
