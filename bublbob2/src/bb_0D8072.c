/* ROM 0x0D8072: save the actor height and install the jump preparation handler,
 * or service a pending jump through 0x0D7D70. */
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

int Bb_0D8072(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    if (rd8(m, actor + 0x64u) == 0u)                             /* 0x0D8072-0x0D8076 */
        return h_0D7D70(m, r);                                   /* 0x0D80B8 */
    wr16(m, actor + 0x62u, rd16(m, actor + 0xAu));                /* 0x0D8078 */
    wr32(m, r->a[4], 0x0D80C4u);                                 /* 0x0D807E / 0x0D80BC */
    r->a[7] += 4u;                                                /* 0x0D80C2 */
    return 0;
}
