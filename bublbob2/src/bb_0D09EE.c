/* ROM 0x0D09EE: step A6 toward parent (A0+6, A0+0xA) + offset and snap/set bit +0x71 of A5+0x6F01 when within 10 px.
 * Fix (stack check): the inlined 0x0D15D2 left D0/D1 stale for the Bb_0BDC16/Bb_0BDD3E calls; set D1/D2 before the first call and D0/D1 after it.
 * Fixed (stack compare): same inlined 0x0D15D2 D0/D1 fix; residual bytes are Bb_0BDC16's movem frame
 */
#include "bb_auto.h"

/* ROM 0x0D15D2: move A6 toward (A0+6/+0xA) + (+0x62/+0x64) at speed 0x60. */
static int h_0D15D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0];
    uint32_t d0, d1, d2;
    uint16_t w1 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u)); /* 0x0D15D2-0x0D15D6 */
    uint16_t w2 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0D15DA-0x0D15DE */

    d1 = set_word(r->d[1], w1) << 16;                          /* 0x0D15E2-0x0D15E4 */
    d2 = set_word(r->d[2], w2) << 16;                          /* 0x0D15E6-0x0D15E8 */
    r->d[1] = d1;
    r->d[2] = d2;
    push_long(m, r, d1);                                       /* 0x0D15EA */
    push_long(m, r, d2);                                       /* 0x0D15EC */
    push_long(m, r, rd32(m, a6 + 6u));                         /* 0x0D15EE */
    push_long(m, r, rd32(m, a6 + 0x0Au));                      /* 0x0D15F2 */
    push_word(m, r, 0u);                                       /* 0x0D15F6 */
    push_long(m, r, 0u);                                       /* 0x0D15FA */
    push_long(m, r, 0x000D1606u);                              /* 0x0D1600 jsr 0x0BDC16 */
    if (Bb_0BDC16(m, r) < 0)
        return -1;
    d0 = set_word(r->d[0], rd16(m, r->a[7] + 4u));             /* 0x0D1606 */
    d1 = rd32(m, r->a[7]);                                     /* 0x0D160A */
    r->a[7] += 0x16u;                                          /* 0x0D160C */
    d0 = set_word(d0, (uint16_t)(((uint16_t)d0 >> 8) & 0x00FFu)); /* 0x0D1610-0x0D1612 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_word(m, r, (uint16_t)d0);                             /* 0x0D1616 */
    push_word(m, r, 0x0060u);                                  /* 0x0D1618 */
    push_long(m, r, 0u);                                       /* 0x0D161C */
    push_long(m, r, 0u);                                       /* 0x0D1622 */
    push_long(m, r, 0x000D162Eu);                              /* 0x0D1628 jsr 0x0BDD3E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    d0 = rd32(m, r->a[7] + 4u);                                /* 0x0D162E */
    d1 = rd32(m, r->a[7]);                                     /* 0x0D1632 */
    r->a[7] += 0x0Cu;                                          /* 0x0D1634 */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d0);                   /* 0x0D1638 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d1);             /* 0x0D163C */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] += 4u;                                             /* 0x0D1640 rts */
    return 0;
}

int Bb_0D09EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0], a5 = r->a[5];
    uint16_t d0;
    uint32_t bit;

    push_long(m, r, 0x000D09F2u);                              /* 0x0D09EE bsr.w 0x0D15D2 */
    if (h_0D15D2(m, r) < 0)
        return -1;
    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u) - rd16(m, a6 + 6u)); /* 0x0D09F2-0x0D09FA */
    if (d0 & 0x8000u)                                          /* 0x0D09FE-0x0D0A00 */
        d0 = (uint16_t)-d0;
    r->d[0] = set_word(r->d[0], d0);
    if ((int16_t)d0 > 0x000A) {                                /* 0x0D0A02-0x0D0A06 */
        r->a[7] += 4u;
        return 0;
    }
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u) - rd16(m, a6 + 0x0Au)); /* 0x0D0A08-0x0D0A10 */
    if (d0 & 0x8000u)                                          /* 0x0D0A14-0x0D0A16 */
        d0 = (uint16_t)-d0;
    r->d[0] = set_word(r->d[0], d0);
    if ((int16_t)d0 > 0x000A) {                                /* 0x0D0A18-0x0D0A1C */
        r->a[7] += 4u;
        return 0;
    }
    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u));   /* 0x0D0A1E-0x0D0A22 */
    wr16(m, a6 + 6u, d0);                                      /* 0x0D0A26 */
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0D0A2A-0x0D0A2E */
    wr16(m, a6 + 0x0Au, d0);                                   /* 0x0D0A32 */
    bit = (uint32_t)rd8(m, a6 + 0x71u);                        /* 0x0D0A36-0x0D0A38 */
    r->d[0] = bit;
    wr8(m, a5 + 0x6F01u, (uint8_t)(rd8(m, a5 + 0x6F01u) | (1u << (bit & 7u)))); /* 0x0D0A3C */
    wr32(m, a6 + 0x26u, 0x000CDE54u);                          /* 0x0D0A40 */
    wr32(m, a6 + 0x2Au, 0x000CDE54u);                          /* 0x0D0A48 */
    wr16(m, a6 + 0x2Eu, 0u);                                   /* 0x0D0A4E */
    wr32(m, a6 + 0x66u, 0x000CDE54u);                          /* 0x0D0A52 */
    r->a[7] += 4u;                                             /* 0x0D0A58 rts */
    return 0;
}
