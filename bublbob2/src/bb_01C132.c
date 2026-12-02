/* ROM 0x01C132: launch the enemy at SP+6 with the jump speed indexed by
 * its speed class and the horizontal controls from the word at SP+4. */
#include "bb_auto.h"

static int set_airborne(const f3mem_t *m, f3regs_t *r, uint32_t return_pc)
{
    r->a[7] -= 6u;                         /* 0x01C158-0x01C15A / 0x01C1BA-0x01C1BC */
    wr32(m, r->a[7] + 2u, r->a[6]);
    wr16(m, r->a[7], 2u);
    push_long(m, r, return_pc);            /* 0x01C15E / 0x01C1C0 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                         /* 0x01C162 / 0x01C1C4 */
    return 0;
}

/* ROM 0x01C1A6: install vertical speed, set airborne mode and initialize
 * the takeoff height, horizontal controls and jump-path index. */
static int launch(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_d0 = r->d[0], saved_a6 = r->a[6];

    r->a[7] -= 8u;                         /* 0x01C1A6 */
    wr32(m, sp - 8u, saved_d0);
    wr32(m, sp - 4u, saved_a6);
    uint32_t enemy = rd32(m, sp + 10u);    /* 0x01C1AA */
    r->a[6] = enemy;
    wr8(m, enemy + 1u, (uint8_t)(rd8(m, enemy + 1u) | 0x20u)); /* 0x01C1AE */
    wr32(m, enemy + 0x40u, rd32(m, sp + 4u));                   /* 0x01C1B4 */
    if (set_airborne(m, r, 0x0001C1C4u) < 0)                   /* 0x01C1BA-0x01C1C4 */
        return -1;
    wr16(m, enemy + 0x48u, rd16(m, enemy + 0x0Au));             /* 0x01C1C8 */
    uint16_t direction = rd16(m, sp + 8u);                     /* 0x01C1CE */
    wr8(m, enemy + 0x52u, (uint8_t)direction);                  /* 0x01C1D2 */
    wr8(m, enemy + 0x53u, (uint8_t)direction);                  /* 0x01C1D6 */
    wr16(m, enemy + 0x56u, 0u);                                /* 0x01C1DA */
    r->d[0] = saved_d0;                                         /* 0x01C1E0 */
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                                         /* 0x01C1E4 */
    return 0;
}

int Bb_01C132(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1], saved_a6 = r->a[6];

    r->a[7] -= 12u;                        /* 0x01C132 */
    wr32(m, sp - 12u, saved_d0);
    wr32(m, sp - 8u, saved_d1);
    wr32(m, sp - 4u, saved_a6);
    uint32_t enemy = rd32(m, sp + 6u);     /* 0x01C136 */
    r->a[6] = enemy;
    uint16_t direction = rd16(m, sp + 4u); /* 0x01C13A */
    r->d[0] = (saved_d0 & 0xFFFF0000u) | direction;
    int16_t speed_class = (int16_t)rd16(m, enemy + 0x4Cu);       /* 0x01C13E */
    r->d[1] = rd32(m, 0x0001BD68u + (uint32_t)(int32_t)speed_class * 4u); /* 0x01C142 */

    r->a[7] -= 10u;                        /* 0x01C14A-0x01C14E */
    wr32(m, r->a[7] + 6u, enemy);
    wr16(m, r->a[7] + 4u, direction);
    wr32(m, r->a[7], r->d[1]);
    push_long(m, r, 0x0001C154u);         /* 0x01C150 */
    if (launch(m, r) < 0)
        return -1;
    r->a[7] += 10u;                        /* 0x01C154 */
    if (set_airborne(m, r, 0x0001C162u) < 0) /* 0x01C158-0x01C162 */
        return -1;

    r->d[0] = saved_d0;                    /* 0x01C166 */
    r->d[1] = saved_d1;
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                     /* 0x01C16A */
    return 0;
}
