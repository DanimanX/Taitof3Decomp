/* ROM 0x0CE4FC: main boss flight/attack phase: update speed/rates (0x0CED62/0x0CE5AE), dispatch phase A5+0x6EFD (0x0CE540), handle hits/transition (0x0CEACC), and update HP bar (0x0D1788).
 * Fixed: 0x0D1788 dispatch return address is the nop at 0x0D179C (the jsr is 6 bytes).
 */
#include "bb_auto.h"

/* ROM 0x0CED62: load attack interval A5+0x6F04 and rate A5+0x6F06 from tables indexed by A5+0x6D3C. */
static void h_0CED62(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 + 0x6D3Cu);      /* 0x0CED62-0x0CED64 */

    r->d[0] = d0;
    wr16(m, a5 + 0x6F04u, rd16(m, 0x000CED7Eu + (uint32_t)(int16_t)d0 * 2u)); /* 0x0CED68 */
    wr16(m, a5 + 0x6F06u, rd16(m, 0x000CEDBEu + (uint32_t)(int16_t)d0 * 2u)); /* 0x0CED72 */
    r->a[7] += 4u;                             /* 0x0CED7C */
}

/* ROM 0x0CE5AE: load horizontal speed D5 from 0x01BCE0[+0x4C]. */
static void h_0CE5AE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = rd16(m, r->a[6] + 0x4Cu);    /* 0x0CE5AE */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[5] = rd32(m, 0x0001BCE0u + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x0CE5B2 */
    r->a[7] += 4u;                             /* 0x0CE5BA */
}

/* ROM 0x0CE66A: step intro timer +0x62 and advance +0x6C when +0x64 reaches 3. */
static void h_0CE66A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t t = (uint16_t)(rd16(m, a6 + 0x62u) - 1u);

    wr16(m, a6 + 0x62u, t);                    /* 0x0CE66A */
    if (t & 0x8000u) {                         /* 0x0CE66E bpl */
        wr16(m, a6 + 0x62u, 0x14u);            /* 0x0CE670 */
        wr32(m, a6 + 0x64u, rd32(m, a6 + 0x64u) + 1u); /* 0x0CE676 */
    }
    if ((int32_t)rd32(m, a6 + 0x64u) >= 3) {   /* 0x0CE67A-0x0CE682 */
        wr8(m, a6 + 0x6Cu, rd8(m, a6 + 0x6Cu) + 1u); /* 0x0CE684 */
        wr16(m, a6 + 0x62u, 0u);               /* 0x0CE688 */
        wr32(m, a6 + 0x64u, 0u);               /* 0x0CE68C */
    }
    r->a[7] += 4u;                             /* 0x0CE690 */
}

/* ROM 0x0CE692: set bit 2 on all other active enemies in A5-0x3EB8 and advance +0x6C. */
static void h_0CE692(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    uint32_t sv[7];

    sv[0] = r->d[0]; sv[1] = r->d[1]; sv[2] = r->d[2];
    sv[3] = r->a[0]; sv[4] = r->a[1]; sv[5] = r->a[2]; sv[6] = r->a[3];
    r->a[7] -= 28u;                            /* 0x0CE692 */
    for (int i = 0; i < 7; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv[i]);

    uint32_t a0 = a5 - 0x3EB8u;                /* 0x0CE696 */
    for (int d0 = 0x0F; d0 >= 0; d0--) {       /* 0x0CE69A-0x0CE6B0 */
        if ((rd8(m, a0) & 0x80u) && a0 != a6)  /* 0x0CE69E-0x0CE6A6 */
            wr8(m, a0, rd8(m, a0) | 4u);       /* 0x0CE6A8 */
        a0 += 0x80u;                           /* 0x0CE6AC */
    }

    r->d[0] = sv[0]; r->d[1] = sv[1]; r->d[2] = sv[2];
    r->a[0] = sv[3]; r->a[1] = sv[4]; r->a[2] = sv[5]; r->a[3] = sv[6];
    r->a[7] = sp;                              /* 0x0CE6B4 */
    wr8(m, a6 + 0x6Cu, rd8(m, a6 + 0x6Cu) + 1u); /* 0x0CE6B8 */
    r->a[7] += 4u;                             /* 0x0CE6BC */
}

/* ROM 0x0CE6BE: wait for A5+0x6F01 == 0xFF to advance to phase 1, playing sound 0x5B once past 0x7F. */
static int h_0CE6BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    if (rd8(m, a5 + 0x6F01u) == 0xFFu) {       /* 0x0CE6BE-0x0CE6C4 */
        wr8(m, a6 + 0x6Cu, 0u);                /* 0x0CE6C6 */
        wr8(m, a5 + 0x6EFDu, rd8(m, a5 + 0x6EFDu) + 1u); /* 0x0CE6CA */
    }
    if (!(rd8(m, a6 + 0x76u) & 1u) && rd8(m, a5 + 0x6F01u) > 0x7Fu) { /* 0x0CE6CE-0x0CE6DC */
        wr8(m, a6 + 0x76u, rd8(m, a6 + 0x76u) | 1u); /* 0x0CE6DE */
        if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) { /* 0x0CE6E4-0x0CE6F6 */
            wr16(m, a5 - 0x32B4u, 0x5Bu);      /* 0x0CE706 */
            push_word(m, r, 0x5Bu);            /* 0x0CE70C */
            push_long(m, r, 0x000CE716u);      /* 0x0CE710 */
            if (Bb_0F42E6(m, r) < 0)
                return -1;
            r->a[7] += 2u;                     /* 0x0CE716 */
        }
    }
    r->a[7] += 4u;                             /* 0x0CE718 */
    return 0;
}

/* ROM 0x0CE5BC: boss phase 0 (intro/summon) dispatcher via 0x0CE5D2[+0x6C]. */
static int h_0CE5BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x80u);  /* 0x0CE5BC */
    uint32_t d0 = rd8(m, a6 + 0x6Cu);          /* 0x0CE5C2-0x0CE5C4 */
    r->d[0] = d0;
    push_long(m, r, 0x000CE5D0u);              /* 0x0CE5C8 */
    switch (d0) {
    case 0u:
        h_0CE66A(m, r);
        break;
    case 1u:
        h_0CE692(m, r);
        break;
    case 2u:
        if (h_0CE6BE(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                             /* 0x0CE5D0 */
    return 0;
}

/* ROM 0x0CE71A: patrol horizontally until timer +0x62 expires, then switch to ascent substate 1. */
static void h_0CE71A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    if (rd8(m, a6 + 1u) & 4u) {                /* 0x0CE71A-0x0CE720 */
        wr8(m, a6 + 0x6Eu, 1u);                /* 0x0CE722 */
        wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 1u); /* 0x0CE728 */
        wr8(m, a5 + 0x6EFEu, 1u);              /* 0x0CE72E */
    } else if (rd8(m, a6 + 1u) & 8u) {         /* 0x0CE736-0x0CE73C */
        wr8(m, a6 + 0x6Eu, 0u);                /* 0x0CE73E */
        wr8(m, a6 + 3u, rd8(m, a6 + 3u) & ~1u); /* 0x0CE742 */
        wr8(m, a5 + 0x6EFEu, 1u);              /* 0x0CE748 */
    }
    uint16_t t = (uint16_t)(rd16(m, a6 + 0x62u) - 1u);
    wr16(m, a6 + 0x62u, t);                    /* 0x0CE74E */
    if (t & 0x8000u) {                         /* 0x0CE752 bpl */
        wr16(m, a6 + 0x62u, 0x60u);            /* 0x0CE754 */
        wr8(m, a6 + 0x6Cu, 1u);                /* 0x0CE75A */
        wr16(m, a6 + 0x72u, 2u);               /* 0x0CE760 */
        wr32(m, a6 + 0x68u, 0u);               /* 0x0CE766 */
    }
    r->a[7] += 4u;                             /* 0x0CE76A */
}

/* ROM 0x0CE76C: switch to substate 2 when bit 1 of +0x2 is set. */
static void h_0CE76C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 2u) & 2u) {                /* 0x0CE76C-0x0CE772 */
        wr8(m, a6 + 0x6Cu, 2u);                /* 0x0CE774 */
        wr8(m, a6 + 0x74u, 0u);                /* 0x0CE77A */
    }
    r->a[7] += 4u;                             /* 0x0CE77E */
}

/* ROM 0x0CE780: substate 2 sequence (only reached paths translated). */
static int h_0CE780(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t d0 = rd8(m, a6 + 0x74u);

    r->d[0] = d0;
    if (d0 == 0u) {                            /* 0x0CE7AC */
        uint8_t v = (uint8_t)(rd8(m, a6 + 0x70u) + 1u);
        wr8(m, a6 + 0x70u, v);                 /* 0x0CE7AC */
        if ((int8_t)v >= 0x40) {               /* 0x0CE7B0-0x0CE7B6 */
            wr8(m, a6 + 0x74u, rd8(m, a6 + 0x74u) + 1u); /* 0x0CE7B8 */
            wr32(m, a6 + 0x64u, 0u);           /* 0x0CE7BC */
            wr8(m, a5 + 0x6F00u, 0u);          /* 0x0CE7C0 */
        }
        r->a[7] += 4u;
        return 0;
    }
    return -1; /* 0x0CE7C6..0x0CE81E (no capture reaches it yet, not counted) */
}

/* ROM 0x0CE9BC: apply phase-1 motion according to +0x6C. */
static int h_0CE9BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t d0 = rd8(m, a6 + 0x6Cu);          /* 0x0CE9BC-0x0CE9BE */

    r->d[0] = d0;
    push_long(m, r, 0x000CE9CAu);              /* 0x0CE9C2 */
    switch (d0) {
    case 0u: {                                 /* 0x0CE9DC */
        uint32_t step = r->d[5] << 1;
        r->d[0] = step;
        if (rd8(m, a6 + 0x6Eu) == 0u)
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) + step); /* 0x0CE9E6 */
        else
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) - step); /* 0x0CE9EC */
        r->a[7] += 4u;
        break;
    }
    case 1u: {                                 /* 0x0CE9F2 */
        int32_t inc = (int32_t)(int16_t)rd16(m, a6 + 0x72u) << 8; /* 0x0CE9F4-0x0CE9FA */
        wr32(m, a6 + 0x68u, rd32(m, a6 + 0x68u) + (uint32_t)inc); /* 0x0CE9FC */
        wr32(m, a6 + 0x72u, rd32(m, a6 + 0x72u) + (uint32_t)inc); /* 0x0CEA00 */
        uint32_t vy = rd32(m, a6 + 0x68u);     /* 0x0CEA04 */
        r->d[0] = vy;
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + vy); /* 0x0CEA08 */
        r->a[7] += 4u;
        break;
    }
    case 2u:                                   /* 0x0CEA0E */
        r->a[7] += 4u;
        break;
    case 3u: {                                 /* 0x0CEA10 */
        uint32_t step = (uint32_t)((int32_t)r->d[5] >> 1);
        r->d[0] = step;
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - step);
        r->a[7] += 4u;
        break;
    }
    default:
        return -1;
    }
    r->a[7] += 4u;                             /* 0x0CE9CA */
    return 0;
}

/* ROM 0x0CE5DE: boss phase 1 (ground patrol/leap) via 0x0CE60E[+0x6C] and 0x0CE9BC. */
static int h_0CE5DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    wr8(m, a6 + 1u, rd8(m, a6 + 1u) & ~0x80u); /* 0x0CE5DE */
    uint32_t d0 = rd8(m, a6 + 0x6Cu);          /* 0x0CE5E4-0x0CE5E6 */
    r->d[0] = d0;
    push_long(m, r, 0x000CE5F2u);              /* 0x0CE5EA */
    switch (d0) {
    case 0u:
        h_0CE71A(m, r);
        break;
    case 1u:
        h_0CE76C(m, r);
        break;
    case 2u:
        if (h_0CE780(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }

    push_long(m, r, 0x000CE5F6u);              /* 0x0CE5F2 */
    if (h_0CE9BC(m, r) < 0)
        return -1;

    uint16_t thr = rd16(m, a5 + 0x6EF2u);      /* 0x0CE5F6 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | thr;
    if ((int16_t)thr > (int16_t)rd16(m, a6 + 0x60u)) { /* 0x0CE5FA-0x0CE5FE */
        wr8(m, a6 + 0x6Cu, 0u);                /* 0x0CE600 */
        wr8(m, a5 + 0x6F01u, 0u);              /* 0x0CE604 */
        wr8(m, a5 + 0x6EFDu, rd8(m, a5 + 0x6EFDu) + 1u); /* 0x0CE608 */
    }
    r->a[7] += 4u;                             /* 0x0CE60C */
    return 0;
}

/* ROM 0x0CEA36: fly toward center (0xA0,0x70) using 0x0BDC16/0x0BDD3E and advance +0x6C on arrival. */
static int h_0CEA36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    push_long(m, r, 0x00A00000u);              /* 0x0CEA36 */
    push_long(m, r, 0x00700000u);              /* 0x0CEA3C */
    push_long(m, r, rd32(m, a6 + 6u));         /* 0x0CEA42 */
    push_long(m, r, rd32(m, a6 + 0x0Au));      /* 0x0CEA46 */
    push_word(m, r, 0u);                       /* 0x0CEA4A */
    push_long(m, r, 0u);                       /* 0x0CEA4E */
    push_long(m, r, 0x000CEA5Au);              /* 0x0CEA54 */
    if (Bb_0BDC16(m, r) < 0)
        return -1;
    uint16_t ang = (uint16_t)((rd16(m, r->a[7] + 4u) >> 8) & 0xFFu); /* 0x0CEA5A-0x0CEA64 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ang;
    r->a[7] += 0x16u;                          /* 0x0CEA5E */

    push_word(m, r, ang);                      /* 0x0CEA68 */
    push_word(m, r, 0x40u);                    /* 0x0CEA6A */
    push_long(m, r, 0u);                       /* 0x0CEA6E */
    push_long(m, r, 0u);                       /* 0x0CEA74 */
    push_long(m, r, 0x000CEA80u);              /* 0x0CEA7A */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    uint32_t d0 = rd32(m, r->a[7] + 4u);       /* 0x0CEA80 */
    uint32_t d1 = rd32(m, r->a[7]);            /* 0x0CEA84 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 0x0Cu;                          /* 0x0CEA86 */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d0);   /* 0x0CEA8A */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d1); /* 0x0CEA8E */

    uint16_t dx = (uint16_t)(rd16(m, a6 + 6u) - 0xA0u); /* 0x0CEA92-0x0CEA96 */
    if (dx & 0x8000u)
        dx = (uint16_t)(-dx);                  /* 0x0CEA9C */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | dx;
    if ((int16_t)dx <= 5) {                    /* 0x0CEA9E-0x0CEAA2 */
        uint16_t dy = (uint16_t)(rd16(m, a6 + 0x0Au) - 0x70u); /* 0x0CEAA4-0x0CEAA8 */
        if (dy & 0x8000u)
            dy = (uint16_t)(-dy);              /* 0x0CEAAE */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | dy;
        if ((int16_t)dy <= 5) {                /* 0x0CEAB0-0x0CEAB4 */
            wr16(m, a6 + 6u, 0xA0u);           /* 0x0CEAB6 */
            wr16(m, a6 + 0x0Au, 0x70u);        /* 0x0CEABC */
            wr8(m, a6 + 0x6Cu, rd8(m, a6 + 0x6Cu) + 1u); /* 0x0CEAC2 */
        }
    }
    r->a[7] += 4u;                             /* 0x0CEAC6 */
    return 0;
}

/* ROM 0x0CE61E: boss phase 2 (fly to center and await A5+0x6F01 == 0xFF). */
static int h_0CE61E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t d0 = rd8(m, a6 + 0x6Cu);          /* 0x0CE61E-0x0CE620 */

    r->d[0] = d0;
    push_long(m, r, 0x000CE62Cu);              /* 0x0CE624 */
    if (d0 == 1u) {                            /* 0x0CE840 */
        if (rd8(m, a5 + 0x6F01u) == 0xFFu) {
            wr8(m, a6 + 0x6Cu, 0u);
            wr8(m, a5 + 0x6EFDu, rd8(m, a5 + 0x6EFDu) + 1u);
        }
    } else if (d0 != 0u) {
        return -1;
    }
    r->a[7] += 4u;                             /* 0x0CE83E/0x0CE850 */

    d0 = rd8(m, a6 + 0x6Cu);                   /* 0x0CEA1A-0x0CEA1C */
    r->d[0] = d0;
    push_long(m, r, 0x000CE630u);              /* 0x0CE62C */
    push_long(m, r, 0x000CEA28u);              /* 0x0CEA20 */
    if (d0 == 0u) {
        if (h_0CEA36(m, r) < 0)
            return -1;
    } else if (d0 == 1u) {
        r->a[7] += 4u;                         /* 0x0CEAC8 */
    } else {
        return -1;
    }
    r->a[7] += 4u;                             /* 0x0CEA28 */
    if (rd8(m, a5 + 0x6EFDu) == 3u)            /* 0x0CE630-0x0CE636 */
        wr8(m, a6 + 0x6Cu, 0u);                /* 0x0CE638 */
    r->a[7] += 4u;                             /* 0x0CE63C */
    return 0;
}

/* ROM 0x042694: dispatch shot 0x39 to Bb_0C5D10. */
static int h_042694_39(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];

    push_movem(m, r, 0x471Fu);                 /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);
    uint16_t command = rd16(m, sp + 4u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | command;
    uint32_t desc = 0x0426DEu + (uint32_t)((int32_t)(int16_t)command * 8);
    r->a[1] = rd32(m, desc);
    r->a[0] = desc + 4u;
    r->d[1] = rd32(m, sp + 14u);
    r->d[2] = rd32(m, sp + 10u);
    uint32_t extra = sp + 20u;
    uint16_t count = rd16(m, sp + 18u);
    r->a[2] = extra;
    for (unsigned i = count; i != 0u; --i)
        push_word(m, r, rd16(m, extra + (i - 1u) * 2u));
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0xFFFFu;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(18u + 2u * count);
    push_long(m, r, r->a[6]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[2]);
    push_word(m, r, command);
    push_long(m, r, 0x0426D6u);
    if (rd32(m, r->a[0]) != 0x000C5D10u)
        return -1;
    if (Bb_0C5D10(m, r) < 0)
        return -1;
    for (unsigned i = 0; i < 5u; ++i)
        r->d[i] = saved.d[i];
    for (unsigned i = 0; i < 3u; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x0CE854: steer boss toward (0xA0,0xA0) via 0x0BDC16/0x0BDD3E and advance +0x6C on arrival. */
static int h_0CE854(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    push_long(m, r, 0x00A00000u);              /* 0x0CE854 */
    push_long(m, r, 0x00A00000u);              /* 0x0CE85A */
    push_long(m, r, rd32(m, a6 + 6u));         /* 0x0CE860 */
    push_long(m, r, rd32(m, a6 + 0x0Au));      /* 0x0CE864 */
    push_word(m, r, 0u);                       /* 0x0CE868 */
    push_long(m, r, 0u);                       /* 0x0CE86C */
    push_long(m, r, 0x000CE878u);              /* 0x0CE872 */
    if (Bb_0BDC16(m, r) < 0)
        return -1;
    uint16_t ang = (uint16_t)((rd16(m, r->a[7] + 4u) >> 8) & 0xFFu); /* 0x0CE878-0x0CE882 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ang;
    r->a[7] += 0x16u;                          /* 0x0CE87C */

    push_word(m, r, ang);                      /* 0x0CE886 */
    push_word(m, r, 0x10u);                    /* 0x0CE888 */
    push_long(m, r, 0u);                       /* 0x0CE88C */
    push_long(m, r, 0u);                       /* 0x0CE892 */
    push_long(m, r, 0x000CE89Eu);              /* 0x0CE898 */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    uint32_t d0 = rd32(m, r->a[7] + 4u);       /* 0x0CE89E */
    uint32_t d1 = rd32(m, r->a[7]);            /* 0x0CE8A2 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 0x0Cu;                          /* 0x0CE8A4 */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d0);   /* 0x0CE8A8 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d1); /* 0x0CE8AC */

    uint16_t dx = (uint16_t)(rd16(m, a6 + 6u) - 0xA0u); /* 0x0CE8B0-0x0CE8B4 */
    if (dx & 0x8000u)
        dx = (uint16_t)(-dx);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | dx;
    if ((int16_t)dx <= 5) {                    /* 0x0CE8BC-0x0CE8C0 */
        uint16_t dy = (uint16_t)(rd16(m, a6 + 0x0Au) - 0xA0u);
        if (dy & 0x8000u)
            dy = (uint16_t)(-dy);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | dy;
        if ((int16_t)dy <= 5) {                /* 0x0CE8CE-0x0CE8D2 */
            wr16(m, a6 + 6u, 0xA0u);           /* 0x0CE8D4 */
            wr16(m, a6 + 0x0Au, 0xA0u);        /* 0x0CE8DA */
            wr8(m, a6 + 0x70u, 0u);            /* 0x0CE8E0 */
            wr8(m, a6 + 0x6Cu, rd8(m, a6 + 0x6Cu) + 1u); /* 0x0CE8E4 */
        }
    }
    r->a[7] += 4u;                             /* 0x0CE8E8 */
    return 0;
}

/* ROM 0x0CE8EA: wait 0x40 ticks in +0x70, then pick sweep angle (+0x6D/+0x6E) from (A6)&2. */
static void h_0CE8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t v = (uint8_t)(rd8(m, a6 + 0x70u) + 1u);

    wr8(m, a6 + 0x70u, v);                     /* 0x0CE8EA */
    if ((int8_t)v >= 0x40) {                   /* 0x0CE8EE-0x0CE8F4 */
        wr8(m, a6 + 0x6Cu, rd8(m, a6 + 0x6Cu) + 1u); /* 0x0CE8F6 */
        wr8(m, a6 + 0x6Eu, 0u);                /* 0x0CE8FA */
        wr8(m, a6 + 0x6Du, 0u);                /* 0x0CE900 */
        if (rd8(m, a6) & 2u) {                 /* 0x0CE906-0x0CE90A */
            wr8(m, a6 + 0x6Du, 1u);            /* 0x0CE90C */
            wr8(m, a6 + 0x6Eu, 0x80u);         /* 0x0CE912 */
        }
    }
    r->a[7] += 4u;                             /* 0x0CE918 */
}

/* ROM 0x0CE91A: sweep angle +0x6E, move via 0x0BDD3E, flip direction at 0x40/0xC0, and fire shot 0x39. */
static int h_0CE91A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    if (rd8(m, a6 + 0x6Du) != 0u)              /* 0x0CE91A-0x0CE91E */
        wr8(m, a6 + 0x6Eu, rd8(m, a6 + 0x6Eu) + 2u); /* 0x0CE920 */
    else
        wr8(m, a6 + 0x6Eu, rd8(m, a6 + 0x6Eu) - 2u); /* 0x0CE926 */

    uint32_t ang = rd8(m, a6 + 0x6Eu);         /* 0x0CE92A-0x0CE92C */
    r->d[0] = ang;
    push_word(m, r, (uint16_t)ang);            /* 0x0CE930 */
    push_word(m, r, 0x20u);                    /* 0x0CE932 */
    push_long(m, r, 0u);                       /* 0x0CE936 */
    push_long(m, r, 0u);                       /* 0x0CE93C */
    push_long(m, r, 0x000CE948u);              /* 0x0CE942 */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    uint32_t d0 = rd32(m, r->a[7] + 4u);       /* 0x0CE948 */
    uint32_t d1 = rd32(m, r->a[7]);            /* 0x0CE94C */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 0x0Cu;                          /* 0x0CE94E */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d0);   /* 0x0CE952 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d1); /* 0x0CE956 */

    uint8_t cur = rd8(m, a6 + 0x6Eu);          /* 0x0CE95A */
    if (cur == 0x40u || cur == 0xC0u)          /* 0x0CE95A-0x0CE968 */
        wr8(m, a5 + 0x6EFEu, 1u);              /* 0x0CE96A */
    wr8(m, a6 + 3u, rd8(m, a6 + 3u) & ~1u);    /* 0x0CE970 */
    wr8(m, a6, rd8(m, a6) & ~2u);              /* 0x0CE976 */
    r->d[0] = cur;                             /* 0x0CE97A-0x0CE97C */
    uint8_t diff = (uint8_t)(cur - 0x40u);     /* 0x0CE980 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | diff;
    if (!(diff & 0x80u)) {                     /* 0x0CE984 bmi */
        wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 1u); /* 0x0CE986 */
        wr8(m, a6, rd8(m, a6) | 2u);           /* 0x0CE98C */
    }
    uint16_t t = (uint16_t)(rd16(m, a5 + 0x6F02u) - 1u);
    wr16(m, a5 + 0x6F02u, t);                  /* 0x0CE990 */
    if (t & 0x8000u) {                         /* 0x0CE994 bpl */
        wr16(m, a5 + 0x6F02u, rd16(m, a5 + 0x6F04u)); /* 0x0CE996 */
        push_word(m, r, 0u);                   /* 0x0CE99C */
        push_long(m, r, rd32(m, a6 + 6u));     /* 0x0CE9A0 */
        push_long(m, r, rd32(m, a6 + 0x0Au));  /* 0x0CE9A4 */
        push_long(m, r, a6);                   /* 0x0CE9A8 */
        push_word(m, r, 0x39u);                /* 0x0CE9AA */
        push_long(m, r, 0x000CE9B4u);          /* 0x0CE9AE */
        if (h_042694_39(m, r) < 0)
            return -1;
        r->a[7] += 0x10u;                      /* 0x0CE9B4 */
    }
    r->a[7] += 4u;                             /* 0x0CE9B8 */
    return 0;
}

/* ROM 0x0CE64A: boss phase 3 (fly to (0xA0,0xA0) and fire sweep) via 0x0CE65A[+0x6C]. */
static int h_0CE64A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = rd8(m, r->a[6] + 0x6Cu);     /* 0x0CE64A-0x0CE64C */

    r->d[0] = d0;
    push_long(m, r, 0x000CE658u);              /* 0x0CE650 */
    switch (d0) {
    case 0u:
        if (h_0CE854(m, r) < 0)
            return -1;
        break;
    case 1u:
        h_0CE8EA(m, r);
        break;
    case 2u:
        if (h_0CE91A(m, r) < 0)
            return -1;
        break;
    case 3u:
        r->a[7] += 4u;                         /* 0x0CE9BA */
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                             /* 0x0CE658 */
    return 0;
}

/* ROM 0x0CEACC: tick hit flash +0x6F, apply damage bit 4 of +0x3, and switch to 0x0CE550 when HP +0x60 <= 0. */
static void h_0CEACC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    int8_t f = (int8_t)rd8(m, a6 + 0x6Fu);

    if (f > 0)                                 /* 0x0CEACC-0x0CEAD2 */
        wr8(m, a6 + 0x6Fu, (uint8_t)(f - 1));  /* 0x0CEAD4 */
    if (rd8(m, a6 + 3u) & 0x10u) {             /* 0x0CEAD8-0x0CEADE */
        wr16(m, a6 + 0x60u, rd16(m, a6 + 0x60u) - 1u); /* 0x0CEAE0 */
        wr16(m, a5 + 0x6F0Cu, rd16(m, a5 + 0x6F0Cu) - 1u); /* 0x0CEAE4 */
        wr8(m, a6 + 0x6Fu, 4u);                /* 0x0CEAE8 */
        wr8(m, a6 + 3u, rd8(m, a6 + 3u) & ~0x10u); /* 0x0CEAEE */
    }
    int16_t hp = (int16_t)rd16(m, a6 + 0x60u); /* 0x0CEAF4 */
    if (hp <= 0) {                             /* 0x0CEAF8-0x0CEAFA */
        wr32(m, r->a[4], 0x000CE550u);         /* 0x0CEAFC */
        wr32(m, a6 + 0x26u, 0x000CDF2Cu);      /* 0x0CEB02 */
        wr32(m, a6 + 0x2Au, 0x000CDF2Cu);      /* 0x0CEB0A */
        wr16(m, a6 + 0x2Eu, 0u);               /* 0x0CEB12 */
        wr8(m, a5 + 0x6EFDu, 1u);              /* 0x0CEB16 */
        wr8(m, a6 + 0x6Cu, 0u);                /* 0x0CEB1C */
    }
    r->a[7] += 4u;                             /* 0x0CEB20 */
}

/* ROM 0x0D1788: update the boss HP bar tilemap display. */
static int h_0D1788(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv[11];

    for (int i = 0; i < 6; i++) sv[i] = r->d[i];
    for (int i = 0; i < 5; i++) sv[6 + i] = r->a[i];
    r->a[7] -= 44u;                            /* 0x0D1788 movem.l d0-d5/a0-a4,-(a7) */
    for (int i = 0; i < 11; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv[i]);

    uint16_t d4 = rd8(m, a5 + 0x6F1Au);        /* 0x0D17B0-0x0D17B6 */
    uint8_t state = rd8(m, a5 + 0x6F0Eu);      /* 0x0D1792 */
    push_long(m, r, 0x000D179Cu);              /* 0x0D1796 jsr (d16,pc,d0.w*4) resumes at the nop 0x0D179C */
    if (state == 0u) {                         /* 0x0D17D4 */
        uint8_t cnt = rd8(m, a5 + 0x6F0Fu);
        wr8(m, a5 + 0x6F0Fu, (uint8_t)(cnt - 1u));
        if ((uint8_t)(cnt - 1u) & 0x80u) {
            wr8(m, a5 + 0x6F0Fu, 8u);
            uint16_t d0 = rd8(m, a5 + 0x6F16u);
            if (d4 != 0u)
                d0 = (uint16_t)(d0 << d4);
            if ((int16_t)d0 >= (int16_t)rd16(m, a5 + 0x6F0Cu)) {
                if (rd8(m, a5 + 0x6F14u) == 0u)
                    wr32(m, a5 + 0x6F10u, rd32(m, a5 + 0x6F10u) - 4u);
                wr8(m, a5 + 0x6F0Eu, rd8(m, a5 + 0x6F0Eu) + 1u);
            } else {
                uint32_t dest = rd32(m, a5 + 0x6F10u);
                uint32_t src = (rd8(m, a5 + 0x6F14u) == 0u) ? 0x00084C22u : 0x00084C1Eu;
                push_long(m, r, src);
                push_word(m, r, 0x0056u);
                push_long(m, r, dest);
                push_long(m, r, (src == 0x00084C22u) ? 0x000D1826u : 0x000D184Eu);
                Bb_01B434_copy(m, r);
                r->a[7] += 10u;
                wr8(m, a5 + 0x6F14u, rd8(m, a5 + 0x6F14u) ^ 1u);
                wr8(m, a5 + 0x6F16u, rd8(m, a5 + 0x6F16u) + 1u);
                if (src == 0x00084C1Eu)
                    wr32(m, a5 + 0x6F10u, rd32(m, a5 + 0x6F10u) + 4u);
            }
        }
    } else if (state == 2u) {                  /* 0x0D18D6 */
        wr8(m, a5 + 0x6F14u, 0u);
    } else {
        return -1;
    }

    for (int i = 0; i < 6; i++) r->d[i] = sv[i];
    for (int i = 0; i < 5; i++) r->a[i] = sv[6 + i];
    r->a[7] = sp + 4u;                         /* 0x0D17A2 */
    return 0;
}

int Bb_0CE4FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    wr8(m, a6 + 2u, rd8(m, a6 + 2u) & ~0x40u); /* 0x0CE4FC */
    wr8(m, a5 + 0x6EFEu, 0u);                  /* 0x0CE502 */
    wr16(m, a6 + 0x18u, 0x2F32u);              /* 0x0CE506 */
    wr16(m, a6 + 0x16u, 6u);                   /* 0x0CE50C */
    r->a[0] = rd32(m, a6 + 0x7Cu);             /* 0x0CE512 */
    wr8(m, a5 + 0x6EFCu, 0u);                  /* 0x0CE516 */
    push_long(m, r, 0x000CE51Eu);              /* 0x0CE51A */
    h_0CED62(m, r);
    push_long(m, r, 0x000CE522u);              /* 0x0CE51E */
    h_0CE5AE(m, r);

    uint32_t d0 = rd8(m, a5 + 0x6EFDu);        /* 0x0CE522-0x0CE524 */
    r->d[0] = d0;
    push_long(m, r, 0x000CE530u);              /* 0x0CE528 */
    switch (d0) {
    case 0u:
        if (h_0CE5BC(m, r) < 0)
            return -1;
        break;
    case 1u:
        if (h_0CE5DE(m, r) < 0)
            return -1;
        break;
    case 2u:
        if (h_0CE61E(m, r) < 0)
            return -1;
        break;
    case 3u:
        if (h_0CE64A(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }

    push_long(m, r, 0x000CE534u);              /* 0x0CE530 */
    h_0CEACC(m, r);
    push_long(m, r, 0x000CE53Au);              /* 0x0CE534 */
    if (h_0D1788(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0CE53A rts */
    return 0;
}
