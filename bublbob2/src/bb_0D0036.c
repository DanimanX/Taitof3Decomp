/* ROM 0x0D0036: chase target (A0+6/+0xA + A6+0x62/+0x64) via 0x0D15D2 and snap/set bit A6+0x71 of A5+0x6F01 when within 10 px.
 * Fix (stack check): the inlined 0x0D15D2 left D0/D1 stale for the Bb_0BDC16/Bb_0BDD3E calls; set D1/D2 before the first call and D0/D1 after it.
 * Fixed (stack compare): same inlined 0x0D15D2 D0/D1 fix (register values in the callee frames); residual bytes are Bb_0BDC16's movem frame (src 0/8)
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

int Bb_0D0036(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0], a5 = r->a[5];
    uint16_t d0;

    push_long(m, r, 0x000D003Au);                              /* 0x0D0036 bsr.w 0x0D15D2 */
    if (sBb_0D15D2(m, r) < 0) return -1;
    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u) - rd16(m, a6 + 6u)); /* 0x0D003A-0x0D0042 */
    if (d0 & 0x8000u) d0 = (uint16_t)-d0;                      /* 0x0D0046-0x0D0048 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 > 10) {                                    /* 0x0D004A-0x0D004E */
        r->a[7] += 4u;
        return 0;
    }
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u) - rd16(m, a6 + 0x0Au)); /* 0x0D0050-0x0D0058 */
    if (d0 & 0x8000u) d0 = (uint16_t)-d0;                      /* 0x0D005C-0x0D005E */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 > 10) {                                    /* 0x0D0060-0x0D0064 */
        r->a[7] += 4u;
        return 0;
    }
    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u));   /* 0x0D0066-0x0D006A */
    wr16(m, a6 + 6u, d0);                                      /* 0x0D006E */
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0D0072-0x0D0076 */
    wr16(m, a6 + 0x0Au, d0);                                   /* 0x0D007A */
    d0 = rd8(m, a6 + 0x71u);                                   /* 0x0D007E-0x0D0080 */
    r->d[0] = d0;
    wr8(m, a5 + 0x6F01u, (uint8_t)(rd8(m, a5 + 0x6F01u) | (1u << (d0 & 7u)))); /* 0x0D0084 */
    r->a[7] += 4u;                                             /* 0x0D0088 rts */
    return 0;
}
