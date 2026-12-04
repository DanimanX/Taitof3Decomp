#include "bb_auto.h"

/* ROM 0x01C1A6: start the vertical motion and put the object in mode 2. */
static int start_motion(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], d0 = r->d[0], saved_a6 = r->a[6];
    uint32_t a6 = rd32(m, sp + 10u);                 /* 0x01C1A6-0x01C1AA */
    wr32(m, sp - 8u, d0);
    wr32(m, sp - 4u, saved_a6);
    r->a[6] = a6;
    wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x20u);      /* 0x01C1AE */
    wr32(m, a6 + 0x40u, rd32(m, sp + 4u));          /* 0x01C1B4 */
    wr32(m, sp - 12u, a6);                           /* 0x01C1BA */
    wr16(m, sp - 14u, 2u);                           /* 0x01C1BC */
    r->a[7] = sp - 14u;
    push_long(m, r, 0x01C1C4u);                      /* 0x01C1C0 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                   /* 0x01C1C4 */
    wr16(m, a6 + 0x48u, rd16(m, a6 + 0xAu));        /* 0x01C1C8 */
    uint8_t direction = (uint8_t)rd16(m, sp + 8u);   /* 0x01C1CE */
    wr8(m, a6 + 0x52u, direction);                    /* 0x01C1D2 */
    wr8(m, a6 + 0x53u, direction);                    /* 0x01C1D6 */
    wr16(m, a6 + 0x56u, 0u);                         /* 0x01C1DA */
    r->d[0] = d0;                                    /* 0x01C1E0 */
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                               /* 0x01C1E4 */
    return 0;
}

/* ROM 0x01C16C: initiate a hop using the hop velocity table. */
static int enter_motion(const f3mem_t *m, f3regs_t *r, uint32_t table,
                        uint32_t motion_return, uint32_t mode_return)
{
    uint32_t sp = r->a[7], a6 = rd32(m, sp + 6u);
    uint32_t d0 = r->d[0], d1 = r->d[1], saved_a6 = r->a[6];
    uint16_t direction = rd16(m, sp + 4u);
    uint16_t index = rd16(m, a6 + 0x4Cu);
    uint32_t velocity = rd32(m, table + 4u * (uint32_t)(int32_t)(int16_t)index);
    wr32(m, sp - 12u, d0);                           /* 0x01C132, 0x01C16C */
    wr32(m, sp - 8u, d1);
    wr32(m, sp - 4u, saved_a6);
    r->a[6] = a6;                                    /* 0x01C136, 0x01C170 */
    r->d[0] = (d0 & 0xFFFF0000u) | direction;        /* 0x01C13A, 0x01C174 */
    r->d[1] = velocity;                              /* 0x01C13E-0x01C142, 0x01C178-0x01C17C */
    wr32(m, sp - 16u, a6);                           /* 0x01C14A, 0x01C184 */
    wr16(m, sp - 18u, direction);                    /* 0x01C14C, 0x01C186 */
    wr32(m, sp - 22u, velocity);                     /* 0x01C14E, 0x01C188 */
    r->a[7] = sp - 22u;
    push_long(m, r, motion_return);                  /* 0x01C150, 0x01C18A */
    if (start_motion(m, r) < 0)
        return -1;
    r->a[7] += 10u;                                  /* 0x01C154, 0x01C18E */
    wr32(m, sp - 16u, a6);                           /* 0x01C158, 0x01C192 */
    wr16(m, sp - 18u, 2u);                           /* 0x01C15A, 0x01C194 */
    r->a[7] = sp - 18u;
    push_long(m, r, mode_return);                    /* 0x01C15E, 0x01C198 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                   /* 0x01C162, 0x01C19C */
    r->d[0] = d0;                                    /* 0x01C166, 0x01C1A0 */
    r->d[1] = d1;
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                               /* 0x01C16A, 0x01C1A4 */
    return 0;
}

/* ROM 0x0D9D76: consume a queued hop. */
static int pending_hop(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], sp = r->a[7];
    if (rd8(m, a6 + 0x6Cu) != 0u) {                  /* 0x0D9D76-0x0D9D7A */
        wr32(m, sp - 4u, a6);                        /* 0x0D9D7C */
        wr16(m, sp - 6u, rd8(m, a6 + 0x66u) ? 0xFFFFu : 1u); /* 0x0D9D7E-0x0D9D8A */
        r->a[7] = sp - 6u;
        push_long(m, r, 0x0D9D94u);                  /* 0x0D9D8E */
        if (enter_motion(m, r, 0x01BDACu, 0x01C18Eu, 0x01C19Cu) < 0)
            return -1;
        r->a[7] += 6u;                               /* 0x0D9D94 */
        wr8(m, a6 + 0x6Cu, 0u);                      /* 0x0D9D98 */
    }
    r->a[7] += 4u;                                   /* 0x0D9D9C */
    return 0;
}

/* ROM 0x0D99FE: dispatch the queued hop and return. */
static int h_0D99FE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0D9A02u);                      /* 0x0D99FE */
    if (pending_hop(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                   /* 0x0D9A02 */
    return 0;
}

/* ROM 0x0D9CE2: record the current height and queue the turn animation, or dispatch a hop. */
int Bb_0D9CE2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    if (rd8(m, a6 + 0x64u) == 0u)                     /* 0x0D9CE2-0x0D9CE6 */
        return h_0D99FE(m, r);                       /* 0x0D9D28 */
    wr16(m, a6 + 0x62u, rd16(m, a6 + 0xAu));         /* 0x0D9CE8-0x0D9CEE */
    wr32(m, r->a[4], 0x0D9D34u);                     /* 0x0D9D2C */
    r->a[7] += 4u;                                   /* 0x0D9D32 */
    return 0;
}
