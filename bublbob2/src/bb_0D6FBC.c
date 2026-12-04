/* ROM 0x0D6FBC: start a pending fall in the current direction. */
#include "bb_auto.h"

static int set_mode(const f3mem_t *m, f3regs_t *r, uint16_t mode, uint32_t ret)
{
    push_long(m, r, r->a[6]);
    r->a[7] -= 2u; wr16(m, r->a[7], mode);
    push_long(m, r, ret);
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;
    return 0;
}

/* ROM 0x01C1A6: set jump velocity and animation, then enter mode 2. */
static int start_jump(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t saved_d0 = r->d[0], saved_a6 = r->a[6];
    uint32_t object = rd32(m, sp + 10u);

    wr32(m, sp - 8u, saved_d0);                  /* 0x01C1A6 */
    wr32(m, sp - 4u, saved_a6);
    r->a[7] = sp - 8u;
    r->a[6] = object;                            /* 0x01C1AA */
    wr8(m, object + 1u, rd8(m, object + 1u) | 0x20u); /* 0x01C1AE */
    wr32(m, object + 0x40u, rd32(m, sp + 4u));    /* 0x01C1B4 */
    push_long(m, r, object);                     /* 0x01C1BA */
    r->a[7] -= 2u; wr16(m, r->a[7], 2u);         /* 0x01C1BC */
    push_long(m, r, 0x01C1C4u);                  /* 0x01C1C0 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                               /* 0x01C1C4 */
    wr16(m, object + 0x48u, rd16(m, object + 0x0Au)); /* 0x01C1C8 */
    uint8_t frame = (uint8_t)rd16(m, sp + 8u);   /* 0x01C1CE */
    wr8(m, object + 0x52u, frame);               /* 0x01C1D2 */
    wr8(m, object + 0x53u, frame);               /* 0x01C1D6 */
    wr16(m, object + 0x56u, 0u);                 /* 0x01C1DA */
    r->d[0] = saved_d0;                          /* 0x01C1E0 */
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                           /* 0x01C1E4 */
    return 0;
}

/* ROM 0x01C16C: launch with the falling speed for the enemy's speed class. */
static int start_fall(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_d0 = r->d[0], saved_d1 = r->d[1], saved_a6 = r->a[6];
    uint16_t facing = rd16(m, sp + 4u);           /* 0x01C174 */
    uint32_t object = rd32(m, sp + 6u);          /* 0x01C170 */
    int16_t speed_class = (int16_t)rd16(m, object + 0x4Cu); /* 0x01C178 */
    uint32_t velocity = rd32(m, 0x01BDACu + (uint32_t)((int32_t)speed_class * 4)); /* 0x01C17C */

    wr32(m, sp - 12u, saved_d0);                 /* 0x01C16C */
    wr32(m, sp - 8u, saved_d1);
    wr32(m, sp - 4u, saved_a6);
    r->a[7] = sp - 12u;
    r->d[0] = (saved_d0 & 0xFFFF0000u) | facing;
    r->d[1] = velocity;
    r->a[6] = object;
    push_long(m, r, object);                     /* 0x01C184 */
    r->a[7] -= 2u; wr16(m, r->a[7], facing);      /* 0x01C186 */
    push_long(m, r, velocity);                   /* 0x01C188 */
    push_long(m, r, 0x01C18Eu);                  /* 0x01C18A */
    if (start_jump(m, r) < 0)
        return -1;
    r->a[7] += 10u;                              /* 0x01C18E */
    if (set_mode(m, r, 2u, 0x01C19Cu) < 0)       /* 0x01C192–0x01C19C */
        return -1;
    r->d[0] = saved_d0;                          /* 0x01C1A0 */
    r->d[1] = saved_d1;
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                           /* 0x01C1A4 */
    return 0;
}

/* ROM 0x0D72C4: consume the pending fall and choose its direction. */
static int pending_fall(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];

    if (rd8(m, object + 0x6Cu) != 0u) {          /* 0x0D72C4–0x0D72C8 */
        push_long(m, r, object);                 /* 0x0D72CA */
        uint16_t facing = rd8(m, object + 0x66u) ? 0xFFFFu : 1u; /* 0x0D72CC–0x0D72D8 */

        r->a[7] -= 2u; wr16(m, r->a[7], facing);
        push_long(m, r, 0x0D72E2u);              /* 0x0D72DC */
        if (start_fall(m, r) < 0)
            return -1;
        r->a[7] += 6u;                           /* 0x0D72E2 */
        wr8(m, object + 0x6Cu, 0u);              /* 0x0D72E6 */
    }
    r->a[7] += 4u;                               /* 0x0D72EA */
    return 0;
}

int Bb_0D6FBC(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0D6FC0u);                  /* 0x0D6FBC */
    if (pending_fall(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x0D6FC0 */
    return 0;
}
