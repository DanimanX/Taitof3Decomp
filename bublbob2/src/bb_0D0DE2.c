/* ROM 0x0D0DE2: steer child A6 toward A0 + (+0x62, +0x64); on snap within 10 px, set bit +0x71(A6) in A5+0x6F01.
 * Fix (stack check): the inlined 0x0D15D2 left D0/D1 stale for the Bb_0BDC16/Bb_0BDD3E calls; set D1/D2 before the first call and D0/D1 after it.
 * Fixed (stack compare): same inlined 0x0D15D2 D0/D1 fix; residual bytes are Bb_0BDC16's movem frame
 */
#include "bb_auto.h"

/* ROM 0x0D15D2: steer object A6 at speed 0x60 toward A0 + (+0x62(A6), +0x64(A6)). */
static void h_0D15D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a6 = r->a[6];
    uint32_t d1 = (uint32_t)(uint16_t)(rd16(m, a0 + 0x06u) + rd16(m, a6 + 0x62u)) << 16; /* 0x0D15D2-0x0D15E4 */
    uint32_t d2 = (uint32_t)(uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)) << 16; /* 0x0D15DA-0x0D15E8 */
    uint16_t d0;

    r->d[1] = d1;
    r->d[2] = d2;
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
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = d1;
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

int Bb_0D0DE2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a5 = r->a[5], a6 = r->a[6];
    uint16_t d0;

    push_long(m, r, 0x000D0DE6u);                                /* 0x0D0DE2 bsr 0D15D2 */
    h_0D15D2(m, r);

    d0 = (uint16_t)(rd16(m, a0 + 0x06u) + rd16(m, a6 + 0x62u) - rd16(m, a6 + 0x06u)); /* 0x0D0DE6-0x0D0DEE */
    if (d0 & 0x8000u)                                            /* 0x0D0DF2-0x0D0DF4 */
        d0 = (uint16_t)(0u - d0);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 > 10) {                                      /* 0x0D0DF6-0x0D0DFA */
        r->a[7] += 4u;                                           /* 0x0D0E34 rts */
        return 0;
    }

    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u) - rd16(m, a6 + 0x0Au)); /* 0x0D0DFC-0x0D0E04 */
    if (d0 & 0x8000u)                                            /* 0x0D0E08-0x0D0E0A */
        d0 = (uint16_t)(0u - d0);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 > 10) {                                      /* 0x0D0E0C-0x0D0E10 */
        r->a[7] += 4u;                                           /* 0x0D0E34 rts */
        return 0;
    }

    d0 = (uint16_t)(rd16(m, a0 + 0x06u) + rd16(m, a6 + 0x62u)); /* 0x0D0E12-0x0D0E16 */
    wr16(m, a6 + 0x06u, d0);                                     /* 0x0D0E1A */
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0D0E1E-0x0D0E22 */
    wr16(m, a6 + 0x0Au, d0);                                     /* 0x0D0E26 */
    r->d[0] = (uint32_t)rd8(m, a6 + 0x71u);                      /* 0x0D0E2A-0x0D0E2C */
    wr8(m, a5 + 0x6F01u, (uint8_t)(rd8(m, a5 + 0x6F01u) | (1u << (r->d[0] & 7u)))); /* 0x0D0E30 */
    r->a[7] += 4u;                                               /* 0x0D0E34 rts */
    return 0;
}
