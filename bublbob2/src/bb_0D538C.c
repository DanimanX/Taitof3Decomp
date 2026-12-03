/* ROM 0x0D538C: process a pending fall or schedule the stationary turn. */
#include "bb_auto.h"

static int set_airborne(const f3mem_t *m, f3regs_t *r, uint32_t enemy, uint32_t return_pc)
{
    r->a[7] -= 6u;                                       /* 0x01C1BA–0x01C1BC / 0x01C192–0x01C194 */
    wr16(m, r->a[7], 2u);
    wr32(m, r->a[7] + 2u, enemy);
    push_long(m, r, return_pc);                         /* 0x01C1C0 / 0x01C198 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                       /* 0x01C1C4 / 0x01C19C */
    return 0;
}

/* ROM 0x01C1A6: begin airborne motion with the supplied speed and direction. */
static int begin_fall(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_d0 = r->d[0], saved_a6 = r->a[6];

    r->a[7] -= 8u;                                       /* 0x01C1A6 */
    wr32(m, sp - 8u, saved_d0);
    wr32(m, sp - 4u, saved_a6);
    uint32_t enemy = rd32(m, sp + 10u);                   /* 0x01C1AA */
    r->a[6] = enemy;
    wr8(m, enemy + 1u, rd8(m, enemy + 1u) | 0x20u);       /* 0x01C1AE */
    wr32(m, enemy + 0x40u, rd32(m, sp + 4u));             /* 0x01C1B4 */
    if (set_airborne(m, r, enemy, 0x01C1C4u) < 0)
        return -1;
    wr16(m, enemy + 0x48u, rd16(m, enemy + 0x0Au));       /* 0x01C1C8 */
    uint8_t direction = (uint8_t)rd16(m, sp + 8u);        /* 0x01C1CE */
    wr8(m, enemy + 0x52u, direction);                     /* 0x01C1D2 */
    wr8(m, enemy + 0x53u, direction);                     /* 0x01C1D6 */
    wr16(m, enemy + 0x56u, 0u);                           /* 0x01C1DA */
    r->d[0] = saved_d0;                                   /* 0x01C1E0 */
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                                    /* 0x01C1E4 */
    return 0;
}

/* ROM 0x01C16C: select the falling speed by the enemy's speed class. */
static int start_fall(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_d0 = r->d[0], saved_d1 = r->d[1], saved_a6 = r->a[6];

    r->a[7] -= 12u;                                      /* 0x01C16C */
    wr32(m, sp - 12u, saved_d0);
    wr32(m, sp - 8u, saved_d1);
    wr32(m, sp - 4u, saved_a6);
    uint32_t enemy = rd32(m, sp + 6u);                   /* 0x01C170 */
    r->a[6] = enemy;
    uint16_t direction = rd16(m, sp + 4u);               /* 0x01C174 */
    r->d[0] = (saved_d0 & 0xFFFF0000u) | direction;
    int16_t speed_class = (int16_t)rd16(m, enemy + 0x4Cu); /* 0x01C178 */
    r->d[1] = rd32(m, 0x01BDACu + (uint32_t)(int32_t)speed_class * 4u); /* 0x01C17C */
    r->a[7] -= 10u;                                      /* 0x01C184–0x01C188 */
    wr32(m, r->a[7], r->d[1]);
    wr16(m, r->a[7] + 4u, direction);
    wr32(m, r->a[7] + 6u, enemy);
    push_long(m, r, 0x01C18Eu);                          /* 0x01C18A */
    if (begin_fall(m, r) < 0)
        return -1;
    r->a[7] += 10u;                                      /* 0x01C18E */
    if (set_airborne(m, r, enemy, 0x01C19Cu) < 0)
        return -1;
    r->d[0] = saved_d0;                                  /* 0x01C1A0 */
    r->d[1] = saved_d1;
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                                   /* 0x01C1A4 */
    return 0;
}

/* ROM 0x0D5420: start a pending fall in the current horizontal direction. */
static int process_fall(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 0x6Cu) != 0u) {                   /* 0x0D5420–0x0D5424 */
        r->a[7] -= 6u;                                   /* 0x0D5426–0x0D5434 */
        wr32(m, r->a[7] + 2u, enemy);
        wr16(m, r->a[7], rd8(m, enemy + 0x66u) ? 0xFFFFu : 1u);
        push_long(m, r, 0x0D543Eu);                      /* 0x0D5438 */
        if (start_fall(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                   /* 0x0D543E */
        wr8(m, enemy + 0x6Cu, 0u);                        /* 0x0D5442 */
    }
    r->a[7] += 4u;                                       /* 0x0D5446 */
    return 0;
}

/* ROM 0x0D50F6: process the pending fall and return to the caller. */
static int finish_movement(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0D50FAu);                          /* 0x0D50F6 */
    if (process_fall(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                       /* 0x0D50FA */
    return 0;
}

int Bb_0D538C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 0x64u) == 0u)                     /* 0x0D538C–0x0D5390 */
        return finish_movement(m, r);                   /* 0x0D53D2 */
    wr16(m, enemy + 0x62u, rd16(m, enemy + 0x0Au));       /* 0x0D5392 */
    wr32(m, r->a[4], 0x0D53DEu);                         /* 0x0D5398 / 0x0D53D6 */
    r->a[7] += 4u;                                       /* 0x0D53DC */
    return 0;
}
