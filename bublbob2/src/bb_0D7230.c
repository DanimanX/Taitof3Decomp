/* ROM 0x0D7230: save the current height and switch handlers, or process a pending short jump. */
#include "bb_auto.h"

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

/* ROM 0x0D72C4: consume a pending short-jump request. */
static int consume_short_jump(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 0x6Cu) != 0u) {         /* 0x0D72C4-0x0D72C8 */
        push_long(m, r, enemy);                /* 0x0D72CA */
        push_word(m, r, rd8(m, enemy + 0x66u) != 0u ? 0xFFFFu : 1u); /* 0x0D72CC-0x0D72DA */
        push_long(m, r, 0x0D72E2u);            /* 0x0D72DC */
        if (short_jump(m, r) < 0)
            return -1;
        r->a[7] += 6u;                         /* 0x0D72E2 */
        wr8(m, enemy + 0x6Cu, 0u);             /* 0x0D72E6 */
    }
    r->a[7] += 4u;                             /* 0x0D72EA */
    return 0;
}

/* ROM 0x0D6FBC: tail path that processes a pending short jump. */
static int finish_step(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0D6FC0u);               /* 0x0D6FBC */
    if (consume_short_jump(m, r) < 0)
        return -1;
    r->a[7] += 4u;                            /* 0x0D6FC0 */
    return 0;
}

int Bb_0D7230(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 0x64u) == 0u)          /* 0x0D7230-0x0D7234 */
        return finish_step(m, r);            /* 0x0D7276 */
    wr16(m, enemy + 0x62u, rd16(m, enemy + 0x0Au)); /* 0x0D7236; 0x0D723C */
    wr32(m, r->a[4], 0x0D7282u);              /* 0x0D727A */
    r->a[7] += 4u;                            /* 0x0D7280 */
    return 0;
}
