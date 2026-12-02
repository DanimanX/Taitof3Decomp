/* ROM 0x0C11B8: advance the angle, move the object, and reverse at walls */
#include "bb_auto.h"

int Bb_0C11B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], sp = r->a[7];
    uint32_t d0 = r->d[0], a0 = r->a[0];
    wr32(m, sp - 12u, d0);
    wr32(m, sp - 8u, a0);
    wr32(m, sp - 4u, enemy);                          /* 0x0C11B8 */
    r->a[7] = sp - 12u;
    uint8_t angle = rd8(m, enemy + 0x60u) + (rd8(m, enemy + 0x61u) ? 1 : -1);
    wr8(m, enemy + 0x60u, angle);                     /* 0x0C11BC-0x0C11C8 */
    if (angle == 0xC0 && rd8(m, enemy + 0x62u) == 0) { /* 0x0C11CC-0x0C11D8 */
        wr8(m, enemy + 0x62u, 1);                     /* 0x0C11DA */
        /* 0x0C11DE-0x0C11E4 compares a word whose high byte is now 1. */
    }
    r->d[0] = angle;                                  /* 0x0C11E6-0x0C11E8 */
    r->a[7] -= 4u;
    wr16(m, r->a[7] + 2u, angle);                     /* 0x0C11EC */
    wr16(m, r->a[7], 0x3C);                           /* 0x0C11EE */
    push_long(m, r, 0);                              /* 0x0C11F2 */
    push_long(m, r, 0);                              /* 0x0C11F8 */
    push_long(m, r, 0x0C1204u);                       /* 0x0C11FE */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    uint32_t dx = rd32(m, r->a[7] + 4u);              /* 0x0C1204 */
    r->d[1] = rd32(m, r->a[7]);                       /* 0x0C1208 */
    r->a[7] += 12u;                                  /* 0x0C120A */
    wr32(m, enemy + 6u, rd32(m, enemy + 6u) + dx);     /* 0x0C120E */
    wr32(m, enemy + 0xAu, rd32(m, enemy + 0xAu) + r->d[1]); /* 0x0C1212 */
    int left = ((uint8_t)(angle - 0x40u) & 0x80u) == 0; /* 0x0C1216-0x0C121E */
    if (rd8(m, enemy + 1u) & (left ? 8u : 4u)) {       /* 0x0C1220 / 0x0C1236 */
        wr8(m, enemy + 0x60u, left ? 0x20u : 0x60u);   /* 0x0C1228 / 0x0C123E */
        wr8(m, enemy + 0x61u, left ? 0u : 1u);         /* 0x0C122E / 0x0C1244 */
    }
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[6] = enemy;                                 /* 0x0C124A */
    r->a[7] = sp + 4u;                               /* 0x0C124E */
    return 0;
}
