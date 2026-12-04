/* ROM 0x0D7A04: configure the enemy for horizontal movement and update its timer. */
#include "bb_auto.h"

/* ROM 0x0D7A24: load twice the horizontal speed for the enemy speed class. */
static int step_0D7A24(const f3mem_t *m, f3regs_t *r)
{
    uint16_t speed = rd16(m, r->a[6] + 0x4Cu);        /* 0x0D7A24 */

    r->d[0] = set_word(r->d[0], speed);                        /* 0x0D7A24 */
    r->d[5] = rd32(m, 0x01BCE0u + (uint32_t)(int32_t)(int16_t)speed * 4u); /* 0x0D7A28 */
    r->d[5] <<= 1;                                    /* 0x0D7A30 */
    r->a[7] += 4u;                                    /* 0x0D7A32 */
    return 0;
}

/* ROM 0x0D7A34: move horizontally and reverse direction at a wall. */
static int step_0D7A34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6], x = rd32(m, obj + 6u);
    uint32_t speed = r->d[5];

    if (rd8(m, obj + 0x60u) == 0u) {                 /* 0x0D7A34-0x0D7A38 */
        wr32(m, obj + 6u, x + speed);                /* 0x0D7A3A */
        if (rd8(m, obj + 1u) & 4u) {                 /* 0x0D7A3E-0x0D7A44 */
            wr8(m, obj + 3u, rd8(m, obj + 3u) | 1u); /* 0x0D7A46 */
            wr8(m, obj + 0x60u, 1u);                 /* 0x0D7A4C */
            wr32(m, obj + 6u, rd32(m, obj + 6u) - speed); /* 0x0D7A52 */
        }
    } else {
        wr32(m, obj + 6u, x - speed);                /* 0x0D7A58 */
        if (rd8(m, obj + 1u) & 8u) {                 /* 0x0D7A5C-0x0D7A62 */
            wr8(m, obj + 3u, rd8(m, obj + 3u) & ~1u); /* 0x0D7A64 */
            wr8(m, obj + 0x60u, 0u);                 /* 0x0D7A6A */
            wr32(m, obj + 6u, rd32(m, obj + 6u) + speed); /* 0x0D7A6E */
        }
    }
    r->a[7] += 4u;                                    /* 0x0D7A56, 0x0D7A72 */
    return 0;
}

/* ROM 0x0D7A96: tick the timer and enter mode 4 when it expires. */
static int step_0D7A96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint16_t timer = (uint16_t)(rd16(m, obj + 0x6Au) - 1u);

    wr16(m, obj + 0x6Au, timer);                      /* 0x0D7A96 */
    if (timer & 0x8000u) {                            /* 0x0D7A9A */
        wr16(m, obj + 0x6Au, 0x4Bu);                 /* 0x0D7A9C */
        push_long(m, r, obj);                        /* 0x0D7AA2 */
        push_word(m, r, 4u);                         /* 0x0D7AA4 */
        push_long(m, r, 0x0D7AAEu);                  /* 0x0D7AA8 */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                /* 0x0D7AAE */
        wr8(m, obj + 0x60u, 0x14u);                  /* 0x0D7AB2-0x0D7AC4: the nonzero write always takes BNE */
        wr8(m, obj + 0x62u, 0x14u);                  /* 0x0D7AC4 */
        wr8(m, obj + 0x6Cu, 0u);                     /* 0x0D7ACA */
        wr8(m, obj + 0x6Du, 0u);                     /* 0x0D7ACE */
    }
    r->a[7] += 4u;                                    /* 0x0D7AD2 */
    return 0;
}

int Bb_0D7A04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    wr16(m, obj + 0x18u, 0x8388u);                   /* 0x0D7A04 */
    wr8(m, obj + 2u, rd8(m, obj + 2u) & ~0x40u);     /* 0x0D7A0A */
    wr8(m, obj + 2u, rd8(m, obj + 2u) & ~0x04u);     /* 0x0D7A10 */
    push_long(m, r, 0x0D7A1Au);                       /* 0x0D7A16 */
    step_0D7A24(m, r);
    push_long(m, r, 0x0D7A1Eu);                       /* 0x0D7A1A */
    step_0D7A34(m, r);
    push_long(m, r, 0x0D7A22u);                       /* 0x0D7A1E */
    if (step_0D7A96(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                    /* 0x0D7A22 */
    return 0;
}
