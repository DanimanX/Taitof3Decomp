/* ROM 0x14DDDC: clear the ten tile-map windows of the "how to play" screen and
 * set their border/attribute words. Every block fills one rectangle with a
 * constant word; the word at A5-0x7EC2 (0x40013E) selects the ascending or the
 * descending (mirrored) variant. After the tenth block the routine suspends
 * (TRAP #5) and then clears the two text strips at 0x624470/0x625070.
 *
 * Verified bit-exact against a within-frame segment capture 0x14DDDC..0x14DFE8:
 * the capture ends at the first TRAP #5, so this translation covers the whole
 * ten-block clear and stops before the suspension.
 *
 *   14DDDC  movem.l D0-D7/A0-A4,-(SP)
 *   14DDE0  tst.w A5-0x7EC2 / bne -> descending half ...
 *   14DFE8  trap #5                       (suspension, not translated)
 */
#include "ea_auto.h"

/* 0x14DDF6 move.w D1,(A0)+ / dbra D0 (ascending) or 0x14DE0E move.w D1,-(A0)
 * / dbra D0 (descending): D0+1 words of V. Returns the A0 the dbf loop leaves
 * (advanced one word past the last write). */
static uint32_t s_fill(const f3mem_t *m, uint32_t up, uint32_t down, uint16_t n, uint16_t v, int desc)
{
    uint32_t i;

    if (!desc)
        for (i = 0; i <= (uint32_t)n; i++)
            wr16(m, up + 2u * i, v);
    else
        for (i = 0; i <= (uint32_t)n; i++)
            wr16(m, down - 2u * i, v);
    return desc ? down - 2u * ((uint32_t)n + 1u) : up + 2u * ((uint32_t)n + 1u);
}

typedef struct {
    uint32_t up, down;
    uint16_t n, v;
} fill_t;

static const fill_t s_fills[10] = {
    /* 0: 0x14DDE0 */ { 0x627230u, 0x6272A0u, 0x0000u, 0x100Fu },
    /* 1: 0x14DE14 */ { 0x6272D0u, 0x6272B0u, 0x0000u, 0x100Fu },
    /* 2: 0x14DE48 */ { 0x6272E0u, 0x6273D0u, 0x0000u, 0x100Fu },
    /* 3: 0x14DE7C */ { 0x627430u, 0x6274A0u, 0x0000u, 0x0100u },
    /* 4: 0x14DEB0 */ { 0x6274D0u, 0x6274B0u, 0x0000u, 0x0100u },
    /* 5: 0x14DEE4 */ { 0x6274E0u, 0x6275D0u, 0x0000u, 0x0100u },
    /* 6: 0x14DF18 */ { 0x62B030u, 0x62B1D0u, 0x0000u, 0x1002u },
    /* 7: 0x14DF4C */ { 0x62B230u, 0x62B3D0u, 0x0000u, 0x1004u },
    /* 8: 0x14DF80 */ { 0x62B430u, 0x62B5D0u, 0x0000u, 0x1008u },
    /* 9: 0x14DFB4 */ { 0x62B630u, 0x62B7D0u, 0x0000u, 0x111Cu },
};

int Ea_14DDDC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    int desc, k;

    /* 0x14DDDC movem.l D0-D7/A0-A4,-(SP): 13 longs */
    r->a[7] -= 52u;
    wr32(m, r->a[7] + 0u, r->a[4]);            /* A4 A3 A2 A1 A0 */
    wr32(m, r->a[7] + 4u, r->a[3]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[0]);
    wr32(m, r->a[7] + 20u, r->d[7]);           /* D7 .. D0 */
    wr32(m, r->a[7] + 24u, r->d[6]);
    wr32(m, r->a[7] + 28u, r->d[5]);
    wr32(m, r->a[7] + 32u, r->d[4]);
    wr32(m, r->a[7] + 36u, r->d[3]);
    wr32(m, r->a[7] + 40u, r->d[2]);
    wr32(m, r->a[7] + 44u, r->d[1]);
    wr32(m, r->a[7] + 48u, r->d[0]);

    /* 0x14DDE0 tst.w A5-0x7EC2 ; bne: non-zero selects the mirrored blocks */
    desc = rd16(m, 0x40013Eu) != 0u;

    for (k = 0; k < 10; k++) {
        a0 = s_fill(m, s_fills[k].up, s_fills[k].down, s_fills[k].n, s_fills[k].v, desc);
        d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;     /* dbra leaves -1 */
        d1 = (d1 & 0xFFFF0000u) | s_fills[k].v;
    }

    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    return 0;                                  /* 0x14DFE8 trap #5: suspends here */
}
