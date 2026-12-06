/* ROM 0x0D0190: dispatch boss part update via A5+0x6EFD / A0+0x6C, sync animation script, priority +0x0E, and flip flag.
 * Fix (stack check): the inlined 0x0D15D2 left D0/D1 stale for the Bb_0BDC16/Bb_0BDD3E calls; set D1/D2 before the first call and D0/D1 after it.
 * Fixed (stack compare): same D0/D1 fix in its inlined 0x0D15D2; 26/40 -> 40/40 when 0BDC16's frame is written, so the rest is that frame only
 */
#include "bb_auto.h"

/* ROM 0x0D15D2: steer A6 toward (A0+6 + A6+0x62, A0+0xA + A6+0x64) at speed 0x60. */
static int sBb_0D15D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0];
    uint32_t d1 = (uint32_t)(uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u)) << 16;     /* 0x0D15D2-0x0D15E4 */
    uint32_t d2 = (uint32_t)(uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)) << 16; /* 0x0D15DA-0x0D15E8 */
    uint16_t d0;

    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] -= 4u; wr32(m, r->a[7], d1);                       /* 0x0D15EA */
    r->a[7] -= 4u; wr32(m, r->a[7], d2);                       /* 0x0D15EC */
    r->a[7] -= 4u; wr32(m, r->a[7], rd32(m, a6 + 6u));         /* 0x0D15EE */
    r->a[7] -= 4u; wr32(m, r->a[7], rd32(m, a6 + 0x0Au));      /* 0x0D15F2 */
    r->a[7] -= 2u; wr16(m, r->a[7], 0u);                       /* 0x0D15F6 */
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);                       /* 0x0D15FA */
    push_long(m, r, 0x000D1606u);                              /* 0x0D1600 jsr 0x0BDC16 */
    if (Bb_0BDC16(m, r) < 0) return -1;
    d0 = (rd16(m, r->a[7] + 4u) >> 8) & 0x00FFu;               /* 0x0D1606, 0x0D1610-0x0D1612 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;                    /* 0x0D1612 andi.w #$ff,d0 */
    r->d[1] = rd32(m, r->a[7]);                                /* 0x0D160A move.l (a7),d1 */
    r->a[7] += 0x16u;                                          /* 0x0D160C */
    r->a[7] -= 2u; wr16(m, r->a[7], d0);                       /* 0x0D1616 */
    r->a[7] -= 2u; wr16(m, r->a[7], 0x0060u);                  /* 0x0D1618 */
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);                       /* 0x0D161C */
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);                       /* 0x0D1622 */
    push_long(m, r, 0x000D162Eu);                              /* 0x0D1628 jsr 0x0BDD3E */
    if (Bb_0BDD3E(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7] + 4u);                           /* 0x0D162E */
    r->d[1] = rd32(m, r->a[7]);                                /* 0x0D1632 */
    r->a[7] += 0x0Cu;                                          /* 0x0D1634 */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[0]);              /* 0x0D1638 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + r->d[1]);        /* 0x0D163C */
    r->a[7] += 4u;                                             /* 0x0D1640 rts */
    return 0;
}

static void follow_parent_xy(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0];
    uint16_t d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u));

    wr16(m, a6 + 6u, d0);
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u));
    wr16(m, a6 + 0x0Au, d0);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
}

/* ROM 0x0D0276: no-op handler */
static int sBb_0D0276(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                             /* 0x0D0276 rts */
    return 0;
}

static int sub_0D0278(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr16(m, a6 + 6u, 0x006Au);                                 /* 0x0D0278 */
    wr16(m, a6 + 0x0Au, 0x0100u);                              /* 0x0D027E */
    wr32(m, a6 + 0x26u, 0x000CDEF0u);                          /* 0x0D0284 */
    wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));                  /* 0x0D028C */
    wr16(m, a6 + 0x2Eu, 0u);                                   /* 0x0D0292 */
    wr32(m, a6 + 0x66u, rd32(m, a6 + 0x26u));                  /* 0x0D0296 */
    r->a[7] += 4u;                                             /* 0x0D029C rts */
    return 0;
}

static int sub_0D029E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0], a5 = r->a[5];
    uint16_t d0, d1, d2;

    wr8(m, a6, rd8(m, a6) | 0x04u);                            /* 0x0D029E */
    push_long(m, r, 0x000D02A6u);                              /* 0x0D02A2 bsr.w 0x0D15D2 */
    if (sBb_0D15D2(m, r) < 0) return -1;
    d1 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u));   /* 0x0D02A6-0x0D02AA */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    d2 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0D02AE-0x0D02B2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    d0 = (uint16_t)(rd16(m, a6 + 6u) - d1);                    /* 0x0D02B6-0x0D02BA */
    if (d0 & 0x8000u) d0 = (uint16_t)-d0;                      /* 0x0D02BC-0x0D02BE */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 > 10) {                                    /* 0x0D02C0-0x0D02C4 */
        r->a[7] += 4u;
        return 0;
    }
    d0 = (uint16_t)(rd16(m, a6 + 0x0Au) - d2);                 /* 0x0D02C6-0x0D02CA */
    if (d0 & 0x8000u) d0 = (uint16_t)-d0;                      /* 0x0D02CC-0x0D02CE */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 > 10) {                                    /* 0x0D02D0-0x0D02D4 */
        r->a[7] += 4u;
        return 0;
    }
    wr8(m, a5 + 0x6F01u, rd8(m, a5 + 0x6F01u) | 0x10u);        /* 0x0D02D6 bset #4, 0x6F01(a5) */
    wr16(m, a6 + 6u, d1);                                      /* 0x0D02DC */
    wr16(m, a6 + 0x0Au, d2);                                   /* 0x0D02E0 */
    wr32(m, a6 + 0x26u, 0x000CDE4Cu);                          /* 0x0D02E4 */
    wr32(m, a6 + 0x2Au, 0x000CDE4Cu);                          /* 0x0D02EC */
    wr16(m, a6 + 0x2Eu, 0u);                                   /* 0x0D02F4 */
    wr32(m, a6 + 0x66u, rd32(m, a6 + 0x26u));                  /* 0x0D02F8 */
    r->a[7] += 4u;                                             /* 0x0D02FE rts */
    return 0;
}

/* ROM 0x0D01FE: phase-0 sub-dispatch on A0+0x6C. */
static int sBb_0D01FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = rd8(m, r->a[0] + 0x6Cu);                     /* 0x0D01FE-0x0D0200 */

    r->d[0] = d0;
    switch ((uint16_t)d0) {                                    /* 0x0D0204 jsr ([0x0D020E,pc,d0.w*4]) */
    case 0:
        push_long(m, r, 0x000D020Au);
        if (sBb_0D0276(m, r) < 0) return -1;
        break;
    case 1:
        push_long(m, r, 0x000D020Au);
        if (sub_0D0278(m, r) < 0) return -1;
        break;
    case 2:
        push_long(m, r, 0x000D020Au);
        if (sub_0D029E(m, r) < 0) return -1;
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                                             /* 0x0D020C rts */
    return 0;
}

static int sub_0D021A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0];
    uint32_t d0 = rd8(m, a0 + 0x6Cu);                          /* 0x0D021A-0x0D021C */

    r->d[0] = d0;
    switch ((uint16_t)d0) {                                    /* 0x0D0220 jsr ([0x0D022A,pc,d0.w*4]) */
    case 0:                                                    /* 0x0D0300 */
        push_long(m, r, 0x000D0226u);
        follow_parent_xy(m, r);
        if (rd32(m, a6 + 0x26u) != 0x000CDE4Cu) {             /* 0x0D0318-0x0D0320 */
            wr32(m, a6 + 0x26u, 0x000CDE4Cu);                  /* 0x0D0322 */
            wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));          /* 0x0D032A */
            wr16(m, a6 + 0x2Eu, 0u);                           /* 0x0D0330 */
            wr32(m, a6 + 0x66u, rd32(m, a6 + 0x26u));          /* 0x0D0334 */
        }
        r->a[7] += 4u;                                         /* 0x0D033A rts */
        break;
    case 1:                                                    /* 0x0D033C */
        push_long(m, r, 0x000D0226u);
        follow_parent_xy(m, r);
        r->a[7] += 4u;                                         /* 0x0D0354 rts */
        break;
    case 2:                                                    /* 0x0D0356 */
        push_long(m, r, 0x000D0226u);
        d0 = rd8(m, a0 + 0x74u);                               /* 0x0D0356-0x0D0358 */
        r->d[0] = d0;
        if ((uint16_t)d0 >= 7u) return -1;                     /* 0x0D035C jsr ([0x0D037E,pc,d0.w*4]) -> 0D039A..0D03A6 rts */
        push_long(m, r, 0x000D0362u);
        r->a[7] += 4u;                                         /* callee rts */
        follow_parent_xy(m, r);                                /* 0x0D0364-0x0D0378 */
        r->a[7] += 4u;                                         /* 0x0D037C rts */
        break;
    case 3:                                                    /* 0x0D03A8 */
        push_long(m, r, 0x000D0226u);
        follow_parent_xy(m, r);
        r->a[7] += 4u;                                         /* 0x0D03C0 rts */
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                                             /* 0x0D0228 rts */
    return 0;
}

static int sub_0D03C2_or_0D040C(const f3mem_t *m, f3regs_t *r, int set_bit)
{
    uint32_t a6 = r->a[6], a0 = r->a[0], a5 = r->a[5];
    uint16_t d0;

    push_long(m, r, set_bit ? 0x000D0410u : 0x000D03C6u);      /* 0x0D03C2 / 0x0D040C bsr.w 0x0D15D2 */
    if (sBb_0D15D2(m, r) < 0) return -1;
    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u) - rd16(m, a6 + 6u));
    if (d0 & 0x8000u) d0 = (uint16_t)-d0;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 > 10) {
        r->a[7] += 4u;
        return 0;
    }
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u) - rd16(m, a6 + 0x0Au));
    if (d0 & 0x8000u) d0 = (uint16_t)-d0;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 > 10) {
        r->a[7] += 4u;
        return 0;
    }
    follow_parent_xy(m, r);
    if (set_bit) {
        uint32_t bit = rd8(m, a6 + 0x71u);                     /* 0x0D0454-0x0D045A */
        r->d[0] = bit;
        wr8(m, a5 + 0x6F01u, (uint8_t)(rd8(m, a5 + 0x6F01u) | (1u << (bit & 7u))));
    }
    r->a[7] += 4u;                                             /* 0x0D040A / 0x0D045E rts */
    return 0;
}

static int sub_0D023A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = rd8(m, r->a[0] + 0x6Cu);                     /* 0x0D023A-0x0D023C */

    r->d[0] = d0;
    switch ((uint16_t)d0) {                                    /* 0x0D0240 jsr ([0x0D024A,pc,d0.w*4]) */
    case 0:
        push_long(m, r, 0x000D0246u);
        if (sub_0D03C2_or_0D040C(m, r, 0) < 0) return -1;
        break;
    case 1:
        push_long(m, r, 0x000D0246u);
        if (sub_0D03C2_or_0D040C(m, r, 1) < 0) return -1;
        break;
    case 2:
        push_long(m, r, 0x000D0246u);
        follow_parent_xy(m, r);                                /* 0x0D0460 */
        r->a[7] += 4u;                                         /* 0x0D0478 rts */
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                                             /* 0x0D0248 rts */
    return 0;
}

static int sub_0D0256(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = rd8(m, r->a[0] + 0x6Cu);                     /* 0x0D0256-0x0D0258 */

    r->d[0] = d0;
    switch ((uint16_t)d0) {                                    /* 0x0D025C jsr ([0x0D0266,pc,d0.w*4]) */
    case 0:
    case 1:
    case 2:
        push_long(m, r, 0x000D0262u);
        follow_parent_xy(m, r);                                /* 0x0D0460 */
        r->a[7] += 4u;                                         /* 0x0D0478 rts */
        break;
    case 3:
        push_long(m, r, 0x000D0262u);
        r->a[7] += 4u;                                         /* 0x0D047A rts */
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                                             /* 0x0D0264 rts */
    return 0;
}

int Bb_0D0190(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0], a5 = r->a[5];
    uint32_t d0;
    int16_t w;
    int8_t b;

    wr8(m, a6, rd8(m, a6) | 0x04u);                            /* 0x0D0190 bset #2, (a6) */
    d0 = rd8(m, a5 + 0x6EFDu);                                 /* 0x0D0194-0x0D0196 */
    r->d[0] = d0;
    switch ((uint16_t)d0) {                                    /* 0x0D019A jsr ([0x0D01EE,pc,d0.w*4]) */
    case 0:
        push_long(m, r, 0x000D01A0u);
        if (sBb_0D01FE(m, r) < 0) return -1;
        break;
    case 1:
        push_long(m, r, 0x000D01A0u);
        if (sub_0D021A(m, r) < 0) return -1;
        break;
    case 2:
        push_long(m, r, 0x000D01A0u);
        if (sub_0D023A(m, r) < 0) return -1;
        break;
    case 3:
        push_long(m, r, 0x000D01A0u);
        if (sub_0D0256(m, r) < 0) return -1;
        break;
    default:
        return -1;
    }
    d0 = rd32(m, a6 + 0x26u);                                  /* 0x0D01A2 */
    r->d[0] = d0;
    if (d0 != rd32(m, a6 + 0x66u)) {                           /* 0x0D01A6-0x0D01AA */
        wr32(m, a6 + 0x26u, rd32(m, a6 + 0x66u));              /* 0x0D01AC */
        wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));              /* 0x0D01B2 */
        wr16(m, a6 + 0x2Eu, 0u);                               /* 0x0D01B8 */
    }
    w = (int16_t)rd16(m, a5 + 0x6EF0u);                        /* 0x0D01BC */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)w;
    if (w <= (int16_t)rd16(m, a0 + 0x60u))                     /* 0x0D01C0-0x0D01C4 */
        wr8(m, a6 + 0x0Eu, 0xAAu);                             /* 0x0D01CE */
    else
        wr8(m, a6 + 0x0Eu, 0xAEu);                             /* 0x0D01C6 */
    b = (int8_t)rd8(m, a0 + 0x6Fu);                            /* 0x0D01D4 */
    if (b <= 0) {                                              /* 0x0D01D8-0x0D01DA */
        wr8(m, a6, rd8(m, a6) | 0x04u);                        /* 0x0D01E8 */
    } else {
        wr8(m, a6, (uint8_t)(rd8(m, a6) ^ 0x04u));             /* 0x0D01DC */
        wr8(m, a6 + 0x0Eu, 0x78u);                             /* 0x0D01E0 */
    }
    r->a[7] += 4u;                                             /* 0x0D01EC rts */
    return 0;
}
