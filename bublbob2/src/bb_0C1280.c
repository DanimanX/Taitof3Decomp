/* ROM 0x0C1280: initialize the animation and install the parent-following handler */
#include "bb_auto.h"

static int call_object_action(const f3mem_t *m, f3regs_t *r,
                              int (*callee)(const f3mem_t *, f3regs_t *),
                              uint16_t action, uint32_t ret)
{
    push_long(m, r, r->a[6]);
    r->a[7] -= 2u;
    wr16(m, r->a[7], action);
    push_long(m, r, ret);
    int result = callee(m, r);
    r->a[7] += 6u;
    return result;
}

int Bb_0C1280(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], sp = r->a[7];
    wr32(m, sp - 20u, r->d[0]);
    wr32(m, sp - 16u, r->d[1]);
    wr32(m, sp - 12u, r->a[0]);
    wr32(m, sp - 8u, r->a[1]);
    wr32(m, sp - 4u, enemy);                           /* 0x0C1280 */
    r->a[7] = sp - 20u;
    wr8(m, enemy + 2u, rd8(m, enemy + 2u) & ~0x18u);   /* 0x0C1284-0x0C128A */
    wr8(m, enemy + 1u, rd8(m, enemy + 1u) | 0x80u);    /* 0x0C1290 */
    wr8(m, enemy + 2u, rd8(m, enemy + 2u) | 0x40u);    /* 0x0C1296 */
    wr16(m, enemy + 0x16u, 5);                         /* 0x0C129C */
    wr16(m, enemy + 0x18u, 0x1919);                    /* 0x0C12A2 */
    if (call_object_action(m, r, Bb_01B308, 0, 0x0C12B4u) < 0) /* 0x0C12A8-0x0C12B4 */
        return -1;
    if (call_object_action(m, r, Bb_01B308, 6, 0x0C12C4u) < 0) /* 0x0C12B8-0x0C12C4 */
        return -1;
    wr8(m, enemy + 0xEu, 0x66);                        /* 0x0C12C8 */
    wr32(m, r->a[4], 0x0C12DAu);                       /* 0x0C12CE */
    r->d[0] = rd32(m, sp - 20u);                       /* 0x0C12D4 */
    r->d[1] = rd32(m, sp - 16u);
    r->a[0] = rd32(m, sp - 12u);
    r->a[1] = rd32(m, sp - 8u);
    r->a[6] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                                /* 0x0C12D8 */
    return 0;
}
