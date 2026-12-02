/* ROM 0x0C4338: spin and move an effect along two superimposed arcs,
 * advance its animation, and release the slot at age 0x140. */
#include "bb_auto.h"

static void move_along_arc(const f3mem_t *m, f3regs_t *r, uint8_t angle,
                           uint16_t speed, uint32_t ret)
{
    uint32_t args = r->a[7] - 12u;

    /* 0x0C436C-0x0C4378 and 0x0C439C-0x0C43A8 */
    wr16(m, args + 10u, angle);
    wr16(m, args + 8u, speed);
    wr32(m, args + 4u, 0u);
    wr32(m, args, 0u);
    r->a[7] = args;
    push_long(m, r, ret);                       /* 0x0C437E / 0x0C43AE */
    Bb_0BDD3E(m, r);
    r->d[0] = rd32(m, args + 4u);                /* 0x0C4384 / 0x0C43B4 */
    r->d[1] = rd32(m, args);                     /* 0x0C4388 / 0x0C43B8 */
    r->a[7] += 12u;                             /* 0x0C438A / 0x0C43BA */
    wr32(m, r->a[6] + 6u, rd32(m, r->a[6] + 6u) + r->d[0]); /* 0x0C438E / 0x0C43BE */
    wr32(m, r->a[6] + 10u, rd32(m, r->a[6] + 10u) + r->d[1]); /* 0x0C4392 / 0x0C43C2 */
}

int Bb_0C4338(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6], sp = r->a[7];
    uint32_t saved[4] = { r->d[0], r->d[1], r->d[2], r->d[3] };
    int direction;
    uint8_t angle;
    uint16_t age;

    for (unsigned i = 0; i < 4; ++i)            /* 0x0C4338 movem.l */
        wr32(m, sp - 16u + 4u * i, saved[i]);
    r->a[7] = sp - 16u;
    r->d[0] = 0u;                               /* 0x0C433C */
    wr8(m, effect + 2u, rd8(m, effect + 2u) | 0x40u); /* 0x0C433E */
    wr8(m, effect, rd8(m, effect) ^ 4u);         /* 0x0C4344 */
    direction = rd8(m, effect + 0x23u) ? 1 : -1; /* 0x0C4348-0x0C434C */
    angle = (uint8_t)(rd8(m, effect + 0x25u) + 16 * direction);
    wr8(m, effect + 0x25u, angle);              /* 0x0C434E / 0x0C435E */
    wr8(m, effect + 0x28u, (uint8_t)(rd8(m, effect + 0x28u) + direction)); /* 0x0C4354 / 0x0C4364 */
    r->d[0] = angle;                            /* 0x0C4358 / 0x0C4368 */
    move_along_arc(m, r, angle, 0x10u, 0x0C4384u);
    r->d[0] = rd8(m, effect + 0x28u);            /* 0x0C4396-0x0C4398 */
    move_along_arc(m, r, (uint8_t)r->d[0], 0x60u, 0x0C43B4u);
    push_long(m, r, effect);                     /* 0x0C43C6 */
    push_long(m, r, 0x0C43CEu);                  /* 0x0C43C8 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                              /* 0x0C43CE */
    age = (uint16_t)(rd16(m, effect + 0x26u) + 1u); /* 0x0C43D2 */
    wr16(m, effect + 0x26u, age);
    if (age >= 0x140u)                          /* 0x0C43D6-0x0C43DC */
        wr8(m, effect, 0u);                     /* 0x0C43DE */
    for (unsigned i = 0; i < 4; ++i)            /* 0x0C43E0 movem.l */
        r->d[i] = saved[i];
    r->a[7] = sp + 4u;                          /* 0x0C43E4 rts */
    return 0;
}
