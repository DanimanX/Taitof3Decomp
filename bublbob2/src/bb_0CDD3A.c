/* ROM 0x0CDD3A: launch a vertical jump via 0x01C16C in direction +0x68 when +0x6D is 0 and +0x71 is set, then clear +0x71.
 * Fixed: 0x01C16C now sets D0 = direction at 0x01C174 so the callee's saved D0 is right.
 */
#include "bb_auto.h"

/* ROM 0x01C1A6: install vertical speed, set airborne mode and initialize takeoff height/direction. */
static int h_01C1A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_d0 = r->d[0], saved_a6 = r->a[6];
    uint32_t enemy = rd32(m, sp + 10u);

    r->a[7] -= 8u;                             /* 0x01C1A6 */
    wr32(m, sp - 8u, saved_d0);
    wr32(m, sp - 4u, saved_a6);
    r->a[6] = enemy;                           /* 0x01C1AA */
    wr8(m, enemy + 1u, rd8(m, enemy + 1u) | 0x20u); /* 0x01C1AE */
    wr32(m, enemy + 0x40u, rd32(m, sp + 4u));  /* 0x01C1B4 */
    r->a[7] -= 6u;                             /* 0x01C1BA-0x01C1BC */
    wr32(m, r->a[7] + 2u, enemy);
    wr16(m, r->a[7], 2u);
    push_long(m, r, 0x0001C1C4u);              /* 0x01C1C0 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x01C1C4 */
    wr16(m, enemy + 0x48u, rd16(m, enemy + 0x0Au)); /* 0x01C1C8 */
    uint16_t dir = rd16(m, sp + 8u);           /* 0x01C1CE */
    wr8(m, enemy + 0x52u, (uint8_t)dir);       /* 0x01C1D2 */
    wr8(m, enemy + 0x53u, (uint8_t)dir);       /* 0x01C1D6 */
    wr16(m, enemy + 0x56u, 0u);                /* 0x01C1DA */
    r->d[0] = saved_d0;                        /* 0x01C1E0 */
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                         /* 0x01C1E4 */
    return 0;
}

/* ROM 0x01C16C: launch enemy SP+6 with vertical speed from 0x01BDAC[+0x4C] and direction SP+4, then set mode 2. */
static int h_01C16C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv0 = r->d[0], sv1 = r->d[1], sva6 = r->a[6];
    uint32_t enemy = rd32(m, sp + 6u);
    uint16_t dir = rd16(m, sp + 4u);

    r->a[7] -= 12u;                            /* 0x01C16C */
    wr32(m, sp - 12u, sv0);
    wr32(m, sp - 8u, sv1);
    wr32(m, sp - 4u, sva6);
    r->a[6] = enemy;                           /* 0x01C170 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | dir;   /* 0x01C174 move.w $10(a7),d0 */
    int16_t sc = (int16_t)rd16(m, enemy + 0x4Cu); /* 0x01C178 */
    uint32_t vy = rd32(m, 0x0001BDACu + (uint32_t)(int32_t)sc * 4u); /* 0x01C17C */
    r->a[7] -= 10u;                            /* 0x01C184-0x01C188 */
    wr32(m, r->a[7] + 6u, enemy);
    wr16(m, r->a[7] + 4u, dir);
    wr32(m, r->a[7], vy);
    push_long(m, r, 0x0001C18Eu);              /* 0x01C18A */
    if (h_01C1A6(m, r) < 0)
        return -1;
    r->a[7] += 10u;                            /* 0x01C18E */
    r->a[7] -= 6u;                             /* 0x01C192-0x01C194 */
    wr32(m, r->a[7] + 2u, enemy);
    wr16(m, r->a[7], 2u);
    push_long(m, r, 0x0001C19Cu);              /* 0x01C198 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x01C19C */
    r->d[0] = sv0;                             /* 0x01C1A0 */
    r->d[1] = sv1;
    r->a[6] = sva6;
    r->a[7] = sp + 4u;                         /* 0x01C1A4 */
    return 0;
}

int Bb_0CDD3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x6Du) == 0u && rd8(m, a6 + 0x71u) != 0u) { /* 0x0CDD3A-0x0CDD44 */
        uint16_t dir = rd8(m, a6 + 0x68u) ? 0xFFFFu : 1u; /* 0x0CDD48-0x0CDD54 */

        r->a[7] -= 4u; wr32(m, r->a[7], a6);   /* 0x0CDD46 */
        r->a[7] -= 2u; wr16(m, r->a[7], dir);  /* 0x0CDD4E/0x0CDD54 */
        push_long(m, r, 0x000CDD5Eu);          /* 0x0CDD58 */
        if (h_01C16C(m, r) < 0)
            return -1;
        r->a[7] += 6u;                         /* 0x0CDD5E */
        wr8(m, a6 + 0x71u, 0u);                /* 0x0CDD62 */
    }
    r->a[7] += 4u;                             /* 0x0CDD66 rts */
    return 0;
}
