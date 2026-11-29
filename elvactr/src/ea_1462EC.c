/* ROM 0x1462EC: full stage background initialisation.  It stamps the eleven
 * 0x140-word text/tile row tables (forward or backward, depending on the
 * A5-0x7EC2 flip flag), clears the five 0x2000-byte playfield planes and
 * uploads the nine packed tile planes through the 0x6814 decoder, then fills
 * the 0x6080-byte scroll/effect context at A5-0x6070 and runs the
 * 0x146FEA chain (parallax bands, scroll words, effect list) followed by the
 * 0x132BDA scroll-rate setup.  Every register is restored. */
#include "ea_auto.h"

/* ---- 0x006C0E..0x006D94: playfield plane clears ------------------------- */

static void s_6c0e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x61C000u;

    for (unsigned i = 0; i < 0x800u; ++i, a0 += 4u)  /* move.l d1,(a0)+ */
        wr32(m, a0, 0u);
    wr16(m, a5 - 0x7EF2u, 0u);                       /* 0x006C24 */
    wr16(m, a5 - 0x7EEEu, 0u);
    wr32(m, a5 - 0x7ECAu, 0u);
    wr16(m, a5 - 0x7EC6u, 0u);
}

static void s_6c66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;

    for (a0 = 0x610000u; a0 != 0x612000u; a0 += 4u)  /* 0x006C6A */
        wr32(m, a0, 0u);
    for (a0 = 0x62A000u; a0 != 0x62A200u; a0 += 2u)  /* 0x006C7C */
        wr16(m, a0, 0u);
    wr16(m, a5 - 0x7F12u, 0u);                       /* 0x006C8C */
    wr16(m, a5 - 0x7F0Eu, 0u);
    wr16(m, a5 - 0x7EEAu, 0u);
    wr16(m, a5 - 0x7EE6u, 0u);
}

static void s_6ca2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;

    for (a0 = 0x612000u; a0 != 0x614000u; a0 += 4u)  /* 0x006CA6 */
        wr32(m, a0, 0u);
    for (a0 = 0x62A200u; a0 != 0x62A400u; a0 += 2u)  /* 0x006CB8 */
        wr16(m, a0, 0u);
    wr16(m, a5 - 0x7F0Au, 0u);                       /* 0x006CC8 */
    wr16(m, a5 - 0x7F06u, 0u);
    wr16(m, a5 - 0x7EE2u, 0u);
    wr16(m, a5 - 0x7EDEu, 0u);
}

static void s_6cde(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;

    for (a0 = 0x614000u; a0 != 0x616000u; a0 += 4u)  /* 0x006CE2 */
        wr32(m, a0, 0u);
    for (a0 = 0x62A400u; a0 != 0x62A600u; a0 += 2u)  /* 0x006CF4 */
        wr16(m, a0, 0u);
    for (unsigned i = 0; i < 0x100u; ++i) {          /* 0x006D04 */
        wr16(m, 0x628400u + 2u * i, 0x0080u);
        wr16(m, 0x624400u + 2u * i, 0u);
    }
    wr16(m, a5 - 0x7F02u, 0u);                       /* 0x006D24 */
    wr16(m, a5 - 0x7EFEu, 0u);
    wr16(m, a5 - 0x7EDAu, 0u);
    wr16(m, a5 - 0x7ED6u, 0u);
}

static void s_6d3a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;

    for (a0 = 0x616000u; a0 != 0x618000u; a0 += 4u)  /* 0x006D3E */
        wr32(m, a0, 0u);
    for (a0 = 0x62A600u; a0 != 0x62A800u; a0 += 2u)  /* 0x006D50 */
        wr16(m, a0, 0u);
    for (unsigned i = 0; i < 0x100u; ++i) {          /* 0x006D60 */
        wr16(m, 0x628600u + 2u * i, 0x0080u);
        wr16(m, 0x624600u + 2u * i, 0u);
    }
    wr16(m, a5 - 0x7EFAu, 0u);                       /* 0x006D80 */
    wr16(m, a5 - 0x7EF6u, 0u);
    wr16(m, a5 - 0x7ED2u, 0u);
    wr16(m, a5 - 0x7ECEu, 0u);
}

/* ---- 0x146FEA chain: parallax / scroll / effect state -------------------- */

/* 0x14700C: clamp the band scale at A4+0x14 to 0x80, then look the vertical
 * offset table up at 0x14702C. */
static void s_14700c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0;

    if (rd16(m, a4 + 0x14u) > 0x0080u)               /* 0x14700C cmpi/bls */
        wr16(m, a4 + 0x14u, 0x0080u);
    d0 = rd16(m, a4 + 0x14u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr16(m, a4 + 0x18u, rd16(m, 0x14702Cu + (uint32_t)d0 * 2u));
}

/* 0x14712E: single-word band fill of the 0x80|(scale<<8) value. */
static void s_14712e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0;

    d0 = (uint16_t)((uint16_t)rd16(m, a4 + 0x18u) << 8);
    d0 = (uint16_t)(d0 | 0x0080u);                   /* 0x147132 lsl.w ; move.b */
    if (rd16(m, a5 - 0x7EC2u) == 0u) {
        wr16(m, 0x628630u, d0);                      /* 0x147140 */
        wr16(m, 0x628430u, d0);                      /* 0x147170 */
    } else {
        wr16(m, 0x6287D0u - 2u, d0);                 /* 0x147156 -(a0) */
        wr16(m, 0x6285D0u - 2u, d0);                 /* 0x147186 */
    }
}

/* 0x14719A: the two 0x62A4xx/0x62A6xx band words from the view offset. */
static void s_14719a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    int32_t d0;
    int16_t d1;

    if (rd16(m, a5 - 0x7EC2u) == 0u) {               /* 0x14719A */
        d0 = (int16_t)(uint16_t)(rd16(m, a4 + 0xCu) + 0x10u -
                                 rd16(m, a4 + 0x4u));
    } else {
        d0 = (int16_t)(uint16_t)(rd16(m, a4 + 0x4u) + 0x147u -
                                 rd16(m, a4 + 0xCu));
    }
    d1 = (int16_t)rd16(m, a4 + 0x18u);
    d0 = (int32_t)(int16_t)d0 * d1;                  /* muls.w d1,d0 */
    d0 >>= 2;                                        /* asr.l #2 */
    d0 += 0x20;
    if ((uint16_t)d0 >= 0x003Fu)                     /* cmpi/bcs */
        d0 = (int32_t)((uint16_t)d0 ^ 0x003Fu);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
    if (rd16(m, a5 - 0x7EC2u) == 0u) {
        wr16(m, 0x62A630u, (uint16_t)d0);            /* 0x1471D0 */
        wr16(m, 0x62A430u, (uint16_t)d0);            /* 0x147200 */
    } else {
        wr16(m, 0x62A7D0u - 2u, (uint16_t)d0);       /* 0x1471E6 */
        wr16(m, 0x62A5D0u - 2u, (uint16_t)d0);       /* 0x147216 */
    }
}

/* 0x1472B2: 0xE8-step vertical band gradient over the 0x6244xx ring. */
static void s_1472b2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1, d2, a2, a3;
    int16_t d1w;

    if (rd16(m, a5 - 0x7EC2u) == 0u) {               /* 0x1472B2 */
        uint16_t t = (uint16_t)(rd16(m, a4 + 0x10u) - rd16(m, a4 + 0x8u));
        d1w = (int16_t)rd16(m, a4 + 0x18u);
        d0 = (uint32_t)((int32_t)(int16_t)t * d1w) << 8;
        d1 = rd32(m, a4 + 0x18u) >> 8;
        a3 = 0x624630u;
        a2 = 0x624430u;
        for (unsigned i = 0; i < 0xE8u; ++i) {       /* 0x1472E0 */
            d2 = d0 << 16 | d0 >> 16;                /* swap d2 */
            d2 &= 0x1FFu;
            wr16(m, a3, (uint16_t)d2); a3 += 2u;     /* (a3)+ */
            wr16(m, a2, (uint16_t)d2); a2 += 2u;
            d0 -= d1;
        }
    } else {                                         /* 0x1472F4 */
        uint16_t t = (uint16_t)(rd16(m, a4 + 0x8u) + 0xE8u -
                                rd16(m, a4 + 0x10u));
        d1w = (int16_t)rd16(m, a4 + 0x18u);
        d0 = (uint32_t)((int32_t)(int16_t)t * d1w) << 8;
        d1 = rd32(m, a4 + 0x18u) >> 8;
        a3 = 0x6247D0u;
        a2 = 0x6245D0u;
        for (unsigned i = 0; i < 0xE8u; ++i) {       /* 0x14731E */
            d2 = d0 << 16 | d0 >> 16;
            d2 &= 0x1FFu;
            a3 -= 2u; wr16(m, a3, (uint16_t)d2);     /* -(a3) */
            a2 -= 2u; wr16(m, a2, (uint16_t)d2);
            d0 -= d1;
        }
    }
}

/* 0x147332: publish the view delta and the 3-bit-shifted screen anchors. */
static void s_147332(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1, d2, d3;

    d0 = rd32(m, a4 + 0x4u) - rd32(m, a4 + 0x22u);   /* 0x147332 */
    d1 = rd32(m, a4 + 0x8u) - rd32(m, a4 + 0x26u);
    d0 = d0 << 16 | d0 >> 16;                        /* swap */
    d1 = d1 << 16 | d1 >> 16;
    wr16(m, a5 - 0x7EFAu, (uint16_t)d0);             /* 0x147346 */
    wr16(m, a5 - 0x7EF6u, (uint16_t)d1);
    wr16(m, a5 - 0x7F02u, (uint16_t)d0);             /* 0x14734E */
    wr16(m, a5 - 0x7EFEu, (uint16_t)d1);

    d0 = rd32(m, a4 + 0x4u);                         /* 0x147356 */
    d1 = rd32(m, a4 + 0x8u);
    d0 = (uint32_t)((int32_t)d0 >> 3);               /* asr.l #3 */
    d1 = (uint32_t)((int32_t)d1 >> 3);
    d2 = d0; d3 = d1;
    d0 += 0x408000u; d1 += 0x8000u;
    d2 += 0x418000u; d3 += 0x18000u;
    d0 = d0 << 16 | d0 >> 16;
    d1 = d1 << 16 | d1 >> 16;
    d2 = d2 << 16 | d2 >> 16;
    d3 = d3 << 16 | d3 >> 16;
    wr16(m, a5 - 0x7F0Au, (uint16_t)d0);             /* 0x147386 */
    wr16(m, a5 - 0x7F06u, (uint16_t)d1);
    wr16(m, a5 - 0x7F12u, (uint16_t)d2);             /* 0x14738E */
    wr16(m, a5 - 0x7F0Eu, (uint16_t)d3);
}

/* 0x1479B2: one entry of the 0x20-byte list at A4+0x2444 on a 7-frame
 * cadence, cycling through the 8 ring slots. */
static void s_1479b2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3, d3, d4;

    if ((int16_t)(uint16_t)(rd16(m, a4 + 0x3Au) - 1u) <= 0) {
        wr16(m, a4 + 0x3Au, 7u);                     /* 0x1479BA */
        a3 = rd32(m, a4 + 0x40u);
        wr32(m, a3, 0x20u);                          /* 0x1479C4 move.l #$20 */
        d3 = rd32(m, a4 + 0x22u) + 0x1200000u;       /* 0x1479CA */
        d4 = rd32(m, a4 + 0x26u) + 0x1500000u;
        wr32(m, a3 + 0x4u, d3);
        wr32(m, a3 + 0x8u, d4);
        wr32(m, a3 + 0x14u, 4u);                     /* 0x1479E6 */
        wr16(m, a3 + 0x18u, rd16(m, a4 + 0x3Cu));
        wr32(m, a3 + 0x1Cu, 0u);                     /* 0x1479F4 */
        wr16(m, a4 + 0x3Cu, (uint16_t)(rd16(m, a4 + 0x3Cu) + 1u));
        wr16(m, a4 + 0x3Cu, (uint16_t)(rd16(m, a4 + 0x3Cu) & 7u));
        wr32(m, a4 + 0x40u, rd32(m, a4 + 0x40u) + 0x20u);
        /* 0x147A0E subq.w #1,$3e(a4) ; 0x147A12 bpl */
        wr16(m, a4 + 0x3Eu, (uint16_t)(rd16(m, a4 + 0x3Eu) - 1u));
        if ((int16_t)rd16(m, a4 + 0x3Eu) < 0) {
            wr16(m, a4 + 0x3Eu, 0x1Fu);              /* 0x147A16 */
            wr32(m, a4 + 0x40u, a4 + 0x2444u);       /* 0x147A1C */
        }
    } else {
        wr16(m, a4 + 0x3Au, (uint16_t)(rd16(m, a4 + 0x3Au) - 1u));
    }
}

/* 0x147620: append one 0x20-byte effect record at A4+0x36 from the 32-byte
 * table at 0x147D30 (indexed by the D2 byte) and advance D0/D1 by the table
 * deltas. */
static void s_147620(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint16_t d2 = (uint16_t)(r->d[2] - 0x20u);
    uint32_t a2 = 0x147D30u + (uint32_t)(uint16_t)(d2 << 5);
    uint32_t a3 = rd32(m, a4 + 0x36u);

    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    if (d2 != 0u) {                                  /* 0x147630 */
        uint32_t d3, d4;

        wr32(m, a3, rd32(m, a2));                     /* 0x147636 */
        wr32(m, a3 + 0x4u, d0);
        wr32(m, a3 + 0x8u, d1);
        wr32(m, a3 + 0xCu, rd32(m, a2 + 0x4u));
        wr32(m, a3 + 0x10u, rd32(m, a2 + 0x8u));
        wr16(m, a3 + 0x14u, 0x140u);
        wr16(m, a3 + 0x18u, rd16(m, a4 + 0x2Au));
        wr32(m, a3 + 0x1Cu, rd32(m, a2 + 0x14u));
        d3 = rd32(m, a2 + 0x18u);
        d4 = rd32(m, a2 + 0x1Cu);
        wr32(m, a3 + 0x4u, d0 + d3);                  /* 0x147666 */
        wr32(m, a3 + 0x8u, d1 + d4);
        wr16(m, a4 + 0x2Au, (uint16_t)(rd16(m, a4 + 0x2Au) + 1u));
        wr16(m, a4 + 0x2Au, (uint16_t)(rd16(m, a4 + 0x2Au) & 7u));
        wr32(m, a4 + 0x36u, a3 + 0x20u);
        if ((int16_t)(uint16_t)(rd16(m, a4 + 0x34u) - 1u) < 0) {
            wr16(m, a4 + 0x34u, 0x11Fu);              /* 0x147688 */
            wr32(m, a4 + 0x36u, a4 + 0x44u);
        }
    }
    d0 += rd32(m, a2 + 0xCu);                         /* 0x147696 */
    d1 += rd32(m, a2 + 0x10u);
    r->d[0] = d0;
    r->d[1] = d1;
}

/* 0x147398: step the intro text stream one byte per invocation. */
static void s_147398(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    if (rd32(m, a4 + 0x30u) != 0u) {                 /* 0x147398 */
        wr32(m, a4 + 0x2Cu, rd32(m, a4 + 0x2Cu) + 0x600u);
        if ((int16_t)rd16(m, a4 + 0x2Cu) > 0) {
            wr16(m, a4 + 0x2Cu, (uint16_t)(rd16(m, a4 + 0x2Cu) - 1u));
            a0 = rd32(m, a4 + 0x30u);
            r->d[0] = 0x007E0000u;                   /* 0x1473B8 */
            r->d[1] = 0x01380000u;
            for (;;) {
                uint16_t c = rd8(m, a0);
                a0++;
                r->d[2] = (r->d[2] & 0xFFFF0000u) | c;
                if (c == 0u)
                    break;
                s_147620(m, r);                      /* 0x1473CC bsr */
            }
            wr32(m, a4 + 0x30u, a0);                 /* 0x1473D2 */
            if (rd8(m, a0) == 0u)                    /* 0x1473D6 tst.b */
                wr32(m, a4 + 0x30u, 0u);
        }
    }
    s_1479b2(m, r);                                  /* 0x1473E0 bsr */
}

/* 0x1473E6 / 0x1476A0: clear the first long of every 0x20-byte entry. */
static void s_1473e6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[4] + 0x44u;

    for (unsigned i = 0; i < 0x120u; ++i, a3 += 0x20u)
        wr32(m, a3, 0u);
}

static void s_1476a0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[4] + 0x2444u;

    for (unsigned i = 0; i < 0x120u; ++i, a3 += 0x20u)
        wr32(m, a3, 0u);
}

/* 0x1474D0..0x1475DA: the eight ring emitters (ring n count/pointer). */
static void s_ring8(const f3mem_t *m, uint32_t a5, unsigned ring, uint16_t d0,
                    uint16_t d1, uint16_t d4, uint32_t glyph)
{
    uint32_t cnt = a5 + 0x1CF0u + 2u * ring;
    uint32_t ptr = a5 + 0x1D00u + 4u * ring;
    uint32_t a0;

    if (rd16(m, cnt) == 0u)
        return;
    a0 = rd32(m, ptr);
    a0 -= 2u; wr16(m, a0, 0u);
    a0 -= 2u; wr16(m, a0, 0u);
    a0 -= 2u; wr16(m, a0, 0x0080u);
    a0 -= 2u; wr16(m, a0, d1);
    a0 -= 2u; wr16(m, a0, d0);
    a0 -= 2u; wr16(m, a0, d4);
    a0 -= 2u; wr16(m, a0, d4);
    a0 -= 4u; wr32(m, a0, glyph);
    wr16(m, cnt, (uint16_t)(rd16(m, cnt) - 1u));
    wr32(m, ptr, a0);
}

/* 0x1473FA: rotate/scale the 0x120 effect entries into sprite records. */
static void s_1473fa(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a3 = a4 + 0x44u;

    for (unsigned i = 0; i < 0x120u; ++i, a3 += 0x20u) {  /* dbra #$11f */
        uint32_t d0, d1, d2, d3, d4, d6;
        uint16_t d4w;

        d6 = rd32(m, a3);                            /* 0x147402 */
        if (d6 == 0u)
            goto next;
        d0 = rd32(m, a3 + 0x4u);
        d1 = rd32(m, a3 + 0x8u);
        d0 += rd32(m, a4 + 0x22u);                   /* 0x147410 */
        d1 += rd32(m, a4 + 0x26u);
        d2 = d0; d3 = d1;
        d4w = rd16(m, a4 + 0x14u);
        d0 -= rd32(m, a4 + 0x4u);
        d1 -= rd32(m, a4 + 0x8u);
        d2 -= rd32(m, a4 + 0xCu);
        d3 -= rd32(m, a4 + 0x10u);
        d4 = (uint32_t)(int32_t)(int16_t)d4w;        /* ext.l d4 */
        d2 = (uint32_t)((int32_t)d2 * (int32_t)d4);  /* muls.l d4,d2 */
        d3 = (uint32_t)((int32_t)d3 * (int32_t)d4);
        d2 = (uint32_t)((int32_t)d2 >> 7);
        d3 = (uint32_t)((int32_t)d3 >> 7);
        d0 += d2; d1 += d3;
        d2 = rd32(m, a3 + 0xCu);                     /* 0x147442 */
        d3 = rd32(m, a3 + 0x10u);
        d0 += d2; d1 += d3;
        d2 = (uint32_t)((int32_t)d2 * (int32_t)d4);
        d3 = (uint32_t)((int32_t)d3 * (int32_t)d4);
        d2 = (uint32_t)((int32_t)d2 >> 7);
        d3 = (uint32_t)((int32_t)d3 >> 7);
        d0 += d2; d1 += d3;
        d0 += 0x8000u;                               /* 0x14745E */
        d1 += 0x8000u;
        d0 = d0 << 16 | d0 >> 16;                    /* swap */
        d1 = d1 << 16 | d1 >> 16;
        d4w = (uint16_t)(d4w - 0x80u);               /* subi.w #$80 */
        d4w = (uint16_t)-d4w;                        /* neg.w */
        d2 = (uint32_t)(rd16(m, a3 + 0x18u) & 7u);   /* 0x147474 */
        s_ring8(m, a5, (unsigned)d2, (uint16_t)d0, (uint16_t)d1, d4w, d6);
        wr32(m, a3 + 0x4u, rd32(m, a3 + 0x4u) - 0x2000u);
        wr32(m, a3 + 0x8u, rd32(m, a3 + 0x8u) - 0x6000u);
        /* 0x1474BC subq.w #1,$14(a3) ; 0x1474C0 bgt */
        wr16(m, a3 + 0x14u, (uint16_t)(rd16(m, a3 + 0x14u) - 1u));
        if ((int16_t)rd16(m, a3 + 0x14u) <= 0)
            wr32(m, a3, 0u);                         /* 0x1474C4 clr.l */
next:
        ;
    }
}

/* 0x1476B4: the same rotation over the 0x120-entry list at A4+0x2444, with a
 * 16-byte record table at 0x1477A2 and per-entry animation. */
static void s_1476b4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a3 = a4 + 0x2444u;

    for (unsigned i = 0; i < 0x20u; ++i, a3 += 0x20u) {   /* dbra #$1f */
        uint32_t d0, d1, d2, d3, d4, d6, a1;
        uint16_t d4w;

        if (rd32(m, a3 + 0x1Cu) != 0u) {             /* 0x1476C0 */
            d6 = rd32(m, a3);
            if (d6 != 0u) {
                d6 <<= 4;
                a1 = 0x1477A2u + d6;                 /* 0x1476D0 */
                d0 = rd32(m, a3 + 0x4u);
                d1 = rd32(m, a3 + 0x8u);
                d2 = d0; d3 = d1;
                d4w = rd16(m, a4 + 0x14u);
                d0 -= rd32(m, a4 + 0x4u);
                d1 -= rd32(m, a4 + 0x8u);
                d2 -= rd32(m, a4 + 0xCu);
                d3 -= rd32(m, a4 + 0x10u);
                d4 = (uint32_t)(int32_t)(int16_t)d4w;
                d2 = (uint32_t)((int32_t)d2 * (int32_t)d4);
                d3 = (uint32_t)((int32_t)d3 * (int32_t)d4);
                d2 = (uint32_t)((int32_t)d2 >> 7);
                d3 = (uint32_t)((int32_t)d3 >> 7);
                d0 += d2; d1 += d3;
                d2 = rd32(m, a1 + 0x4u);             /* 0x147706 */
                d3 = rd32(m, a1 + 0x8u);
                d0 += d2; d1 += d3;
                d2 = (uint32_t)((int32_t)d2 * (int32_t)d4);
                d3 = (uint32_t)((int32_t)d3 * (int32_t)d4);
                d2 = (uint32_t)((int32_t)d2 >> 7);
                d3 = (uint32_t)((int32_t)d3 >> 7);
                d0 += d2; d1 += d3;
                d0 += 0x8000u;
                d1 += 0x8000u;
                d0 = d0 << 16 | d0 >> 16;
                d1 = d1 << 16 | d1 >> 16;
                d4w = (uint16_t)(d4w - 0x80u);
                d4w = (uint16_t)-d4w;
                d2 = (uint32_t)(rd16(m, a3 + 0x18u) & 7u);
                s_ring8(m, a5, (unsigned)d2, (uint16_t)d0, (uint16_t)d1, d4w,
                        rd32(m, a1));
                wr32(m, a3 + 0x8u, rd32(m, a3 + 0x8u) - 0x10000u);
            }
        }
        wr32(m, a3 + 0x1Cu, rd32(m, a3 + 0x1Cu) ^ 1u);    /* 0x147778 */
        if (rd32(m, a3) != 0u) {                     /* 0x147780 */
            if ((int32_t)(rd32(m, a3 + 0x14u) - 1u) <= 0) {
                wr32(m, a3 + 0x14u, 4u);             /* 0x14778E */
                wr32(m, a3, rd32(m, a3) - 1u);
            } else {
                wr32(m, a3 + 0x14u, rd32(m, a3 + 0x14u) - 1u);
            }
        }
    }
}

/* 0x146FEA: the eight-step background updater. */
static void s_146fea(const f3mem_t *m, f3regs_t *r)
{
    s_14700c(m, r);                                  /* 0x146FEA bsr */
    s_14712e(m, r);
    s_14719a(m, r);
    s_1472b2(m, r);
    s_147332(m, r);
    s_147398(m, r);
    s_1473fa(m, r);
    s_1476b4(m, r);
}

/* 0x132BDA: program the scroll band limits/rates (only when the A5+0x3612
 * enable word is clear) and pass the two start values to the 0x342E queue. */
static void s_132bda(const f3mem_t *m, f3regs_t *r, uint16_t d0v, uint16_t d1v,
                     uint16_t d2v, uint16_t d3v, uint16_t d4v)
{
    uint32_t a5 = r->a[5];
    uint32_t sp;
    uint32_t d1, d2, d3, d4;

    if (rd16(m, a5 + 0x3612u) != 0u)                 /* 0x132BE2 */
        return;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0v;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1v;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2v;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3v;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4v;
    wr16(m, a5 + 0x3612u, d0v);                      /* 0x132BFE */
    wr16(m, a5 + 0x3614u, d0v);

    /* 0x132C06: movem d1-d4, then the two words, then jsr 0x342E */
    sp = r->a[7];
    push_movem(m, r, 0x001Eu);
    push_word(m, r, d2v);
    push_word(m, r, d0v);
    push_long(m, r, 0x132C14u);
    Ea_00342E(m, r);
    r->a[7] += 4u;                                   /* 0x132C14 addq.l #4,a7 */
    d1 = rd32(m, r->a[7] + 0u);                      /* movem.l (a7)+,d1-d4 */
    d2 = rd32(m, r->a[7] + 4u);
    d3 = rd32(m, r->a[7] + 8u);
    d4 = rd32(m, r->a[7] + 12u);
    r->a[7] = sp;
    r->d[1] = d1; r->d[2] = d2; r->d[3] = d3; r->d[4] = d4;

    wr16(m, a5 + 0x3616u, (uint16_t)d1);             /* 0x132C1A */
    if ((uint16_t)d1 == 0u)
        d1 = 1u;                                     /* 0x132C22 moveq #1,d1 */
    r->d[1] = d1;
    wr16(m, a5 + 0x361Au, (uint16_t)d2);             /* 0x132C24 */
    wr16(m, a5 + 0x3618u, (uint16_t)d3);
    wr16(m, a5 + 0x3622u, (uint16_t)d4);
    d3 = (uint16_t)((uint16_t)d3 - (uint16_t)d2);    /* sub.w d2,d3 */
    d3 = d3 << 16;                                   /* swap d3 ; clr.w d3 */
    d1 = (uint32_t)(int32_t)(int16_t)d1;             /* ext.l d1 */
    if (d1 != 0u)
        d3 = (uint32_t)((int32_t)d3 / (int32_t)d1);  /* divs.l d1,d3 */
    wr32(m, a5 + 0x361Eu, d3);
    r->d[3] = d3;
}

int Ea_1462EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4;
    uint32_t sp = r->a[7];
    uint32_t a0;

    /* 0x1462EC movem.l d0-d7/a0-a4,-(a7) */
    push_movem(m, r, 0x1FFFu);                       /* d0-d7/a0-a4 */

    /* 0x1462F0..0x14652A: eleven row tables, forward or reversed */
    {
        static const struct { uint32_t fwd, rev; uint16_t value; } rows[] = {
            { 0x624430u, 0x6245D0u, 0x0000u },       /* 0x1462F8 */
            { 0x624630u, 0x6247D0u, 0x0000u },       /* 0x14632C */
            { 0x626030u, 0x6261D0u, 0x00FFu },       /* 0x146360 */
            { 0x626230u, 0x6263D0u, 0xBBBBu },       /* 0x146394 */
            { 0x627230u, 0x6273D0u, 0x300Fu },       /* 0x1463C8 */
            { 0x627430u, 0x6275D0u, 0x0100u },       /* 0x1463FC */
            { 0x627630u, 0x6277D0u, 0xEBA1u },       /* 0x146430 */
            { 0x62B030u, 0x62B1D0u, 0x1002u },       /* 0x146464 */
            { 0x62B230u, 0x62B3D0u, 0x1004u },       /* 0x146498 */
            { 0x62B430u, 0x62B5D0u, 0x1008u },       /* 0x1464CC */
            { 0x62B630u, 0x62B7D0u, 0x100Cu },       /* 0x146500 */
        };
        int backwards = rd16(m, a5 - 0x7EC2u) != 0u;

        for (unsigned i = 0; i < sizeof rows / sizeof rows[0]; ++i) {
            if (!backwards) {
                wr16(m, rows[i].fwd, rows[i].value);       /* move.w d1,(a0)+ */
            } else {
                wr16(m, rows[i].rev - 2u, rows[i].value);  /* move.w d1,-(a0) */
            }
        }
    }

    s_6c0e(m, r);                                    /* 0x14652C */
    s_6c66(m, r);                                    /* 0x146532 */
    s_6ca2(m, r);                                    /* 0x146538 */
    s_6cde(m, r);                                    /* 0x14653E */
    s_6d3a(m, r);                                    /* 0x146544 */

    /* 0x14654A..0x146654: nine packed tile planes through 0x6814 */
    {
        static const struct { uint32_t src, dst; uint16_t key; } planes[] = {
            { 0x5C1F6u, 0x616000u, 0x00D0u },        /* 0x14654A */
            { 0x5C8DAu, 0x616050u, 0x00D0u },        /* 0x146568 */
            { 0x5CE06u, 0x61480Cu, 0x00D4u },        /* 0x146586 */
            { 0x6B032u, 0x612000u, 0x00C0u },        /* 0x1465A4 */
            { 0x6B032u, 0x6120B0u, 0x00C0u },        /* 0x1465C2 */
            { 0x6B032u, 0x612060u, 0x00C0u },        /* 0x1465E0 */
            { 0x6B032u, 0x610000u, 0x00C0u },        /* 0x1465FE */
            { 0x6B032u, 0x6100B0u, 0x00C0u },        /* 0x14661C */
            { 0x6B032u, 0x610060u, 0x00C0u },        /* 0x14663A */
        };

        for (unsigned i = 0; i < sizeof planes / sizeof planes[0]; ++i) {
            uint32_t save = r->a[7];

            push_word(m, r, 0u);                     /* move.w #0,-(a7) */
            push_word(m, r, planes[i].key);
            push_long(m, r, planes[i].dst);          /* pea.l */
            push_long(m, r, planes[i].src);
            push_long(m, r, 0x146654u);              /* jsr 0x6814 */
            Ea_006814(m, r);
            r->a[7] = save;                          /* lea.l $c(a7),a7 */
        }
    }

    wr16(m, a5 + 0x3726u, 1u);                       /* 0x146658 */
    a4 = a5 - 0x6070u;                               /* 0x14665E lea -$6070(a5),a4 */
    r->a[4] = a4;
    wr16(m, a4 + 0x00u, 0u);                         /* 0x146662 */
    wr16(m, a4 + 0x02u, 0u);
    wr32(m, a4 + 0x04u, 0u);
    wr32(m, a4 + 0x08u, 0u);
    wr32(m, a4 + 0x0Cu, 0x00A00000u);
    wr32(m, a4 + 0x10u, 0x00740000u);
    wr32(m, a4 + 0x14u, 0x00800000u);
    wr32(m, a4 + 0x18u, 0x00800000u);
    wr16(m, a4 + 0x1Cu, 0u);                         /* 0x14669C */
    wr16(m, a4 + 0x1Eu, 0u);
    wr16(m, a4 + 0x20u, 0u);
    wr32(m, a4 + 0x22u, 0xFFF80000u);                /* 0x1466AE */
    wr32(m, a4 + 0x26u, 0xFF8C0000u);
    wr16(m, a4 + 0x2Au, 0u);
    wr32(m, a4 + 0x2Cu, 0u);
    wr32(m, a4 + 0x30u, 0x00148AD0u);                /* 0x1466CC */
    wr16(m, a4 + 0x34u, 0x011Fu);
    a0 = a4 + 0x44u;                                 /* 0x1466DA */
    wr32(m, a4 + 0x36u, a0);
    wr16(m, a4 + 0x3Au, 0u);
    wr16(m, a4 + 0x3Cu, 0u);
    wr16(m, a4 + 0x3Eu, 0x001Fu);
    a0 = a4 + 0x2444u;                               /* 0x1466F4 */
    wr32(m, a4 + 0x40u, a0);

    s_1473e6(m, r);                                  /* 0x1466FC bsr */
    s_1476a0(m, r);                                  /* 0x146700 bsr */
    s_146fea(m, r);                                  /* 0x146704 bsr */

    s_132bda(m, r, 0x0068u, 0x0080u, 0x007Fu, 0x0010u, 0x007Fu); /* 0x146708 */

    /* 0x146726 movem.l (a7)+,d0-d7/a0-a4 ; 0x14672A rts */
    {
        uint32_t p = sp - 52u;
        for (unsigned i = 0; i < 8; ++i)
            r->d[i] = rd32(m, p + 4u * i);
        for (unsigned i = 0; i < 5; ++i)
            r->a[i] = rd32(m, p + 32u + 4u * i);
    }
    r->a[7] = sp + 4u;
    return 0;
}
