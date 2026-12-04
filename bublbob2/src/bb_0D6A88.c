/* ROM 0x0D6A88: look up the jump velocity and facing value, then launch. */
#include "bb_auto.h"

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

int Bb_0D6A88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];

    r->d[0] = rd8(m, object + 0x60u);             /* 0x0D6A88–0x0D6A8A */
    r->d[0] = rd16(m, 0x0D6AD2u + r->d[0] * 2u); /* 0x0D6A8E */
    /* 0x0D6A92–0x0D6A94 nop */
    r->d[1] = rd8(m, object + 0x63u);             /* 0x0D6A96–0x0D6A98 */
    r->d[1] = rd32(m, 0x0D6ABEu + r->d[1] * 4u); /* 0x0D6A9C */
    /* 0x0D6AA0–0x0D6AA2 nop */
    if (rd16(m, object + 0x4Cu) & 0x8000u)       /* 0x0D6AA4–0x0D6AA8 */
        r->d[1] = (r->d[1] >> 1) | (r->d[1] & 0x80000000u); /* 0x0D6AAA */
    push_long(m, r, object);                     /* 0x0D6AAC */
    r->a[7] -= 2u; wr16(m, r->a[7], (uint16_t)r->d[0]); /* 0x0D6AAE */
    push_long(m, r, r->d[1]);                    /* 0x0D6AB0 */
    push_long(m, r, 0x0D6AB8u);                  /* 0x0D6AB2 */
    if (start_jump(m, r) < 0)
        return -1;
    r->a[7] += 10u;                              /* 0x0D6AB8 */
    r->a[7] += 4u;                               /* 0x0D6ABC */
    return 0;
}
