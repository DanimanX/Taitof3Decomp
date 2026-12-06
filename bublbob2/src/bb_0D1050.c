/* ROM 0x0D1050: steer child A6 toward A0 + (+0x62, +0x64); on snap within 10 px, set bit 7 of A5+0x6F01 and init anim 0x000CDE64.
 * Fixed: the inner 0D15D2 sets D1/D2 to the shifted target before the 0BDC16 call and D0/D1
 * to its results before the 0BDD3E call (both callees' movem frames save them). */
#include "bb_auto.h"

/* ROM 0x0D15D2: steer object A6 at speed 0x60 toward A0 + (+0x62(A6), +0x64(A6)). */
static void h_0D15D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a6 = r->a[6];
    uint32_t d1 = (uint32_t)(uint16_t)(rd16(m, a0 + 0x06u) + rd16(m, a6 + 0x62u)) << 16; /* 0x0D15D2-0x0D15E4 */
    uint32_t d2 = (uint32_t)(uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)) << 16; /* 0x0D15DA-0x0D15E8 */
    uint16_t d0;

    r->d[1] = d1;                                                /* 0x0D15E2-0x0D15E4 */
    r->d[2] = d2;                                                /* 0x0D15E6-0x0D15E8 */
    push_long(m, r, d1);                                         /* 0x0D15EA */
    push_long(m, r, d2);                                         /* 0x0D15EC */
    push_long(m, r, rd32(m, a6 + 0x06u));                        /* 0x0D15EE */
    push_long(m, r, rd32(m, a6 + 0x0Au));                        /* 0x0D15F2 */
    push_word(m, r, 0u);                                         /* 0x0D15F6 */
    push_long(m, r, 0u);                                         /* 0x0D15FA */
    push_long(m, r, 0x000D1606u);                                /* 0x0D1600 jsr 0BDC16 */
    Bb_0BDC16(m, r);
    d0 = rd16(m, r->a[7] + 4u);                                  /* 0x0D1606 */
    d1 = rd32(m, r->a[7]);                                       /* 0x0D160A */
    r->a[7] += 0x16u;                                            /* 0x0D160C */
    d0 = (uint16_t)((d0 >> 8) & 0x00FFu);                        /* 0x0D1610-0x0D1612 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;                      /* 0x0D1606 move.w 4(a7),d0 */
    r->d[1] = d1;                                                /* 0x0D160A move.l (a7),d1 */
    push_word(m, r, d0);                                         /* 0x0D1616 */
    push_word(m, r, 0x0060u);                                    /* 0x0D1618 */
    push_long(m, r, 0u);                                         /* 0x0D161C */
    push_long(m, r, 0u);                                         /* 0x0D1622 */
    push_long(m, r, 0x000D162Eu);                                /* 0x0D1628 jsr 0BDD3E */
    Bb_0BDD3E(m, r);
    r->d[0] = rd32(m, r->a[7] + 4u);                             /* 0x0D162E */
    r->d[1] = rd32(m, r->a[7]);                                  /* 0x0D1632 */
    r->d[2] = d2;                                                /* 0x0D15E8 */
    r->a[7] += 0x0Cu;                                            /* 0x0D1634 */
    wr32(m, a6 + 0x06u, rd32(m, a6 + 0x06u) + r->d[0]);          /* 0x0D1638 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + r->d[1]);          /* 0x0D163C */
    r->a[7] += 4u;                                               /* 0x0D1640 rts */
}

int Bb_0D1050(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a5 = r->a[5], a6 = r->a[6];
    uint16_t d0, d1, d2;

    wr8(m, a6, (uint8_t)(rd8(m, a6) | 0x04u));                   /* 0x0D1050 bset.b #2,(a6) */
    push_long(m, r, 0x000D1058u);                                /* 0x0D1054 bsr 0D15D2 */
    h_0D15D2(m, r);

    d1 = (uint16_t)(rd16(m, a0 + 0x06u) + rd16(m, a6 + 0x62u)); /* 0x0D1058-0x0D105C */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    d2 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0D1060-0x0D1064 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;

    d0 = (uint16_t)(rd16(m, a6 + 0x06u) - d1);                   /* 0x0D1068-0x0D106C */
    if (d0 & 0x8000u)                                            /* 0x0D106E-0x0D1070 */
        d0 = (uint16_t)(0u - d0);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 > 10) {                                      /* 0x0D1072-0x0D1076 */
        r->a[7] += 4u;                                           /* 0x0D10B0 rts */
        return 0;
    }

    d0 = (uint16_t)(rd16(m, a6 + 0x0Au) - d2);                   /* 0x0D1078-0x0D107C */
    if (d0 & 0x8000u)                                            /* 0x0D107E-0x0D1080 */
        d0 = (uint16_t)(0u - d0);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 > 10) {                                      /* 0x0D1082-0x0D1086 */
        r->a[7] += 4u;                                           /* 0x0D10B0 rts */
        return 0;
    }

    wr8(m, a5 + 0x6F01u, (uint8_t)(rd8(m, a5 + 0x6F01u) | 0x80u)); /* 0x0D1088 bset.b #7,$6f01(a5) */
    wr16(m, a6 + 0x06u, d1);                                     /* 0x0D108E */
    wr16(m, a6 + 0x0Au, d2);                                     /* 0x0D1092 */
    wr32(m, a6 + 0x26u, 0x000CDE64u);                            /* 0x0D1096 */
    wr32(m, a6 + 0x2Au, 0x000CDE64u);                            /* 0x0D109E */
    wr16(m, a6 + 0x2Eu, 0u);                                     /* 0x0D10A6 */
    wr32(m, a6 + 0x66u, rd32(m, a6 + 0x26u));                    /* 0x0D10AA */
    r->a[7] += 4u;                                               /* 0x0D10B0 rts */
    return 0;
}
