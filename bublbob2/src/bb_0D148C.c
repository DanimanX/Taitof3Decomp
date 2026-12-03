/* ROM 0x0D148C: toggle bit 2 of (A6), steer A6 toward A0+offset via 0x0D15D2, snap within 10 px, and return +0x71 in D0. */
#include "bb_auto.h"

/* ROM 0x0D15D2: steer A6 toward (A0+6 + A6+0x62, A0+0xA + A6+0x64) at speed 0x60. */
static int sub_0D15D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a6 = r->a[6];
    uint16_t d1 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u)); /* 0x0D15D2-0x0D15D6 */
    uint16_t d2 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0D15DA-0x0D15DE */
    uint32_t tx = (uint32_t)d1 << 16;          /* 0x0D15E2-0x0D15E4 lsl.l #8,d1 x2 */
    uint32_t ty = (uint32_t)d2 << 16;          /* 0x0D15E6-0x0D15E8 lsl.l #8,d2 x2 */
    uint16_t ang;
    uint32_t dx, dy;

    r->d[1] = tx;
    r->d[2] = ty;
    push_long(m, r, tx);                       /* 0x0D15EA */
    push_long(m, r, ty);                       /* 0x0D15EC */
    push_long(m, r, rd32(m, a6 + 6u));         /* 0x0D15EE */
    push_long(m, r, rd32(m, a6 + 0x0Au));      /* 0x0D15F2 */
    push_word(m, r, 0u);                       /* 0x0D15F6 */
    push_long(m, r, 0u);                       /* 0x0D15FA */
    push_long(m, r, 0x0D1606u);                /* 0x0D1600 jsr $bdc16.l */
    if (Bb_0BDC16(m, r) < 0)
        return -1;
    ang = (uint16_t)(rd16(m, r->a[7] + 4u) >> 8) & 0x00FFu; /* 0x0D1606, 0x0D1610-0x0D1612 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ang;
    r->d[1] = rd32(m, r->a[7]);                /* 0x0D160A */
    r->a[7] += 0x16u;                          /* 0x0D160C */
    push_word(m, r, ang);                      /* 0x0D1616 */
    push_word(m, r, 0x0060u);                  /* 0x0D1618 */
    push_long(m, r, 0u);                       /* 0x0D161C */
    push_long(m, r, 0u);                       /* 0x0D1622 */
    push_long(m, r, 0x0D162Eu);                /* 0x0D1628 jsr $bdd3e.l */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    dx = rd32(m, r->a[7] + 4u);                /* 0x0D162E */
    dy = rd32(m, r->a[7]);                     /* 0x0D1632 */
    r->d[0] = dx;
    r->d[1] = dy;
    r->a[7] += 0x0Cu;                          /* 0x0D1634 */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + dx);   /* 0x0D1638 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + dy); /* 0x0D163C */
    r->a[7] += 4u;                             /* 0x0D1640 rts */
    return 0;
}

int Bb_0D148C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a6 = r->a[6];
    uint16_t d0;

    wr8(m, a6, rd8(m, a6) ^ 0x04u);            /* 0x0D148C bchg.b #$2,(a6) */
    push_long(m, r, 0x0D1494u);                /* 0x0D1490 bsr.w $d15d2 */
    if (sub_0D15D2(m, r) < 0)
        return -1;
    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u) - rd16(m, a6 + 6u)); /* 0x0D1494-0x0D149C */
    if (d0 & 0x8000u)                          /* 0x0D14A0 */
        d0 = (uint16_t)(0u - d0);              /* 0x0D14A2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 <= 0x000A) {               /* 0x0D14A4-0x0D14A8 */
        d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u) - rd16(m, a6 + 0x0Au)); /* 0x0D14AA-0x0D14B2 */
        if (d0 & 0x8000u)                      /* 0x0D14B6 */
            d0 = (uint16_t)(0u - d0);          /* 0x0D14B8 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if ((int16_t)d0 <= 0x000A) {           /* 0x0D14BA-0x0D14BE */
            d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u)); /* 0x0D14C0-0x0D14C4 */
            wr16(m, a6 + 6u, d0);              /* 0x0D14C8 */
            d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0D14CC-0x0D14D0 */
            wr16(m, a6 + 0x0Au, d0);           /* 0x0D14D4 */
            r->d[0] = (uint32_t)rd8(m, a6 + 0x71u); /* 0x0D14D8-0x0D14DA */
        }
    }
    r->a[7] += 4u;                             /* 0x0D14DE rts */
    return 0;
}
