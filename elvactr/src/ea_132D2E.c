/* ROM 0x132D2E: clear the whole playfield/text tile map for the current
 * screen layout. Twenty-four blocks each fill one rectangle of tile RAM with a
 * constant word; the word at A5-0x7EC2 (0x40013E) picks the ascending or the
 * descending variant of every block, and the stage number at A5-0x6104
 * (0x401EFC) skips to the block-9 or block-13 row sequence for stages 3 and 4.
 * After the last fill the routine posts seven TRAP #8 requests, suspends once
 * (TRAP #5) and posts seven TRAP #10 requests.
 *
 * Verified bit-exact against a within-frame segment capture 0x132D2E..0x133230
 * (the post dump is taken at the first TRAP #8 request, so the TRAP #8/#10
 * service calls and the TRAP #5 suspension are not part of this translation).
 *
 *   132D2E  tst.w A5-0x7EC2 / bne -> 0x132D4E, else lea A0=up, D0=count,
 *           D1=value, move.w D1,(A0)+ / dbra / bra next
 *   132D4E  the descending half: lea A0=down, move.w D1,-(A0) / dbra
 *   ...     the same shape for every block (A5-0x7EC2 is re-read each time)
 *   132E32  cmpi.w #3,A5-0x6104 / beq 0x132F1A   (stage 3 -> block 9)
 *   132E3C  cmpi.w #4,A5-0x6104 / beq 0x132FEE   (stage 4 -> block 13)
 *   13322A  move.l #8,-(SP) / trap #8 ...        (not translated)
 */
#include "ea_auto.h"

/* One fill block: 0x132D44 move.w D1,(A0)+ / dbra D0 (ascending) or
 * 0x132D5C move.w D1,-(A0) / dbra D0 (descending): D0+1 words of V starting at
 * UP or DOWN. Returns the A0 the dbf loop leaves (advanced by one more word
 * than it wrote). */
static uint32_t s_fill(const f3mem_t *m, uint32_t up, uint32_t down, uint16_t n, uint16_t v, int desc)
{
    uint32_t i;

    if (!desc)
        for (i = 0; i <= (uint32_t)n; i++)
            wr16(m, up + 2u * i, v);
    else
        for (i = 0; i <= (uint32_t)n; i++)
            wr16(m, down - 2u * (i + 1u), v);
    return desc ? down - 2u * ((uint32_t)n + 1u) : up + 2u * ((uint32_t)n + 1u);
}

typedef struct {
    uint32_t up, down;      /* ascending / descending base address */
    uint16_t n, v;          /* dbf count (writes n+1 words) and fill word */
} fill_t;

static const fill_t s_fills[24] = {
    /*  0: 0x132D2E */ { 0x626030u, 0x6260C0u, 0x0000u, 0x00FDu },
    /*  1: 0x132D62 */ { 0x6260F0u, 0x6261D0u, 0x0000u, 0x00FDu },
    /*  2: 0x132D96 */ { 0x626230u, 0x6262C0u, 0x0000u, 0xFFF7u },
    /*  3: 0x132DCA */ { 0x6262F0u, 0x6263D0u, 0x0000u, 0xFFF7u },
    /*  4: 0x132DFE */ { 0x627430u, 0x6275D0u, 0x0000u, 0xE300u },
    /*  5: 0x132E46 */ { 0x62B030u, 0x62B1D0u, 0x0000u, 0x1002u },
    /*  6: 0x132E7A */ { 0x62B230u, 0x62B3D0u, 0x0000u, 0x1004u },
    /*  7: 0x132EAE */ { 0x62B430u, 0x62B5D0u, 0x0000u, 0x1008u },
    /*  8: 0x132EE2 */ { 0x62B630u, 0x62B7D0u, 0x0000u, 0x100Cu },
    /*  9: 0x132F1A */ { 0x62B030u, 0x62B1D0u, 0x0000u, 0x1002u },
    /* 10: 0x132F4E */ { 0x62B230u, 0x62B3D0u, 0x0000u, 0x1004u },
    /* 11: 0x132F82 */ { 0x62B430u, 0x62B5D0u, 0x0000u, 0x100Du },
    /* 12: 0x132FB6 */ { 0x62B630u, 0x62B7D0u, 0x0000u, 0x100Bu },
    /* 13: 0x132FEE */ { 0x62B030u, 0x62B1D0u, 0x0000u, 0x1001u },
    /* 14: 0x133022 */ { 0x62B230u, 0x62B3D0u, 0x0000u, 0x1004u },
    /* 15: 0x133056 */ { 0x62B430u, 0x62B5D0u, 0x0000u, 0x1008u },
    /* 16: 0x13308A */ { 0x62B630u, 0x62B7D0u, 0x0000u, 0x100Cu },
    /* 17: 0x1330BE */ { 0x620432u, 0x6204BEu, 0x005Eu, 0x1800u },
    /* 18: 0x1330F2 */ { 0x6204F2u, 0x6205CEu, 0x0086u, 0x1800u },
    /* 19: 0x133126 */ { 0x620632u, 0x6207CEu, 0x00E6u, 0x1C00u },
    /* 20: 0x13315A */ { 0x620832u, 0x6209CEu, 0x00E6u, 0x2000u },
    /* 21: 0x13318E */ { 0x620A32u, 0x620BCEu, 0x00E6u, 0x2400u },
    /* 22: 0x1331C2 */ { 0x620C32u, 0x620DCEu, 0x00E6u, 0x2800u },
    /* 23: 0x1331F6 */ { 0x620E32u, 0x620FCEu, 0x00E6u, 0x2C00u },
};

int Ea_132D2E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    int desc, k, first;

    /* 0x132D2E tst.w A5-0x7EC2 ; bne: 0x40013E != 0 selects the descending
     * halves, which walk A0 downwards from the mirror address. */
    desc = rd16(m, 0x40013Eu) != 0u;

    /* 0x132D2E, 0x132D62, 0x132D96, 0x132DCA, 0x132DFE: five fills */
    for (k = 0; k < 5; k++) {
        a0 = s_fill(m, s_fills[k].up, s_fills[k].down, s_fills[k].n, s_fills[k].v, desc);
        d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;                 /* dbra leaves -1 */
        d1 = (d1 & 0xFFFF0000u) | s_fills[k].v;
    }

    /* 0x132E32 cmpi.w #3,A5-0x6104 ; beq 0x132F1A
     * 0x132E3C cmpi.w #4,A5-0x6104 ; beq 0x132FEE */
    first = 5;
    {
        uint16_t stage = rd16(m, 0x401EFCu);

        if (stage == 3u)
            first = 9;
        else if (stage == 4u)
            first = 13;
    }

    /* 0x132E46 / 0x132F1A / 0x132FEE: four fills, then 0x132F16 / 0x132FEA /
     * fall-through all continue at 0x1330BE */
    for (k = first; k < first + 4; k++) {
        a0 = s_fill(m, s_fills[k].up, s_fills[k].down, s_fills[k].n, s_fills[k].v, desc);
        d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;
        d1 = (d1 & 0xFFFF0000u) | s_fills[k].v;
    }

    /* 0x1330BE .. 0x1331F6: the seven tile-map rows, ending at 0x13322A */
    for (k = 17; k < 24; k++) {
        a0 = s_fill(m, s_fills[k].up, s_fills[k].down, s_fills[k].n, s_fills[k].v, desc);
        d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;
        d1 = (d1 & 0xFFFF0000u) | s_fills[k].v;
    }

    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 8u);                   /* 0x13322A move.l #$8,-(a7); stops at 0x133230 trap #$8 */
    return 0;
}
