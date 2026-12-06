/* ROM 0x0CFEC8: chase target (A0+6/+0xA + A6+0x62/+0x64) via 0x0D15D2 and snap/switch script to 0x0CDE40 when within 10 px.
 * Fix (stack check): the inlined 0x0D15D2 left D0/D1 stale for the Bb_0BDC16/Bb_0BDD3E calls; set D1/D2 before the first call and D0/D1 after it.
 * Fixed (stack compare): fixed stale D0/D1 in the inlined 0x0D15D2 (D1/D2 before the 0BDC16 call, D0/D1 after it: the callees' movem saves showed entry values); only Bb_0BDC16's own movem frame is left wrong (src 0/8, batch3)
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

int Bb_0CFEC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0], a5 = r->a[5];
    uint16_t d0, d1, d2;

    wr8(m, a6, rd8(m, a6) | 0x04u);                            /* 0x0CFEC8 bset #2, (a6) */
    push_long(m, r, 0x000CFED0u);                              /* 0x0CFECC bsr.w 0x0D15D2 */
    if (sBb_0D15D2(m, r) < 0) return -1;
    d1 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u));   /* 0x0CFED0-0x0CFED4 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    d2 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0CFED8-0x0CFEDC */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    d0 = (uint16_t)(rd16(m, a6 + 6u) - d1);                    /* 0x0CFEE0-0x0CFEE4 */
    if (d0 & 0x8000u) d0 = (uint16_t)-d0;                      /* 0x0CFEE6-0x0CFEE8 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 > 10) {                                    /* 0x0CFEEA-0x0CFEEE */
        r->a[7] += 4u;
        return 0;
    }
    d0 = (uint16_t)(rd16(m, a6 + 0x0Au) - d2);                 /* 0x0CFEF0-0x0CFEF4 */
    if (d0 & 0x8000u) d0 = (uint16_t)-d0;                      /* 0x0CFEF6-0x0CFEF8 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 > 10) {                                    /* 0x0CFEFA-0x0CFEFE */
        r->a[7] += 4u;
        return 0;
    }
    wr8(m, a5 + 0x6F01u, rd8(m, a5 + 0x6F01u) | 0x08u);        /* 0x0CFF00 bset #3, 0x6F01(a5) */
    wr16(m, a6 + 6u, d1);                                      /* 0x0CFF06 */
    wr16(m, a6 + 0x0Au, d2);                                   /* 0x0CFF0A */
    wr32(m, a6 + 0x26u, 0x000CDE40u);                          /* 0x0CFF0E */
    wr32(m, a6 + 0x2Au, 0x000CDE40u);                          /* 0x0CFF16 */
    wr16(m, a6 + 0x2Eu, 0u);                                   /* 0x0CFF1E */
    wr32(m, a6 + 0x66u, rd32(m, a6 + 0x26u));                  /* 0x0CFF22 */
    r->a[7] += 4u;                                             /* 0x0CFF28 rts */
    return 0;
}
