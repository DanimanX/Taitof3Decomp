/* ROM 0x0EEA78: text-script block blitter: read the two signed byte
 * parameters at A6+0x0C (D2 = count-1, D3 = rows-1), build the destination
 * A6+0x12 << 8 | A6+0x14 << 2 plus the bitplane base 0xEEAC4[(A6+0x10 >> 12) & 3]
 * (0x610000, 0x612000, 0x614000, 0x616000) and run the writer selected by the
 * top two bits of A6+0x10 (table 0x0EEAD4) on the pixel words that follow:
 * 0x0EEAE4 forward, 0x0EEB22 rows walked down, 0x0EEAFC reversed pairs,
 * 0x0EEB46 reversed with a 5-word stride.  D0 = (A6+0x10 & 0xFFF) | the
 * writer's 0x4000/0x8000/0xC000 tag.
 * Fixed: the jsr (a1) at 0x0EEABC pushes its return address 0x0EEABE at SP-24. */
#include "bb_auto.h"

/* ROM 0x0EEAE4: D3+1 rows of D2+1 (D0, packed) word pairs forward, the row
 * address 0x100 further on each time. */
static void blit_fwd(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1, d1;
    uint16_t d3, d4;

    d1 = r->d[1];
    d3 = (uint16_t)r->d[3];
    for (;;) {
        a1 = d1;                                       /* 0x0EEAE4 movea.l d1,a1 */
        d1 += 0x100u;                                  /* 0x0EEAE6 */
        d4 = (uint16_t)r->d[2];                        /* 0x0EEAEC */
        for (;;) {
            wr16(m, a1, (uint16_t)r->d[0]);            /* 0x0EEAEE */
            a1 += 2u;
            wr16(m, a1, rd16(m, r->a[0]));             /* 0x0EEAF0 */
            a1 += 2u;
            r->a[0] += 2u;
            d4 = (uint16_t)(d4 - 1u);
            if (d4 == 0xFFFFu)
                break;
        }
        d3 = (uint16_t)(d3 - 1u);                      /* 0x0EEAF6 dbra d3 */
        if (d3 == 0xFFFFu)
            break;
    }
    r->a[1] = a1;
    r->d[1] = d1;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
}

/* ROM 0x0EEAFC: D3+1 rows of D2+1 reversed pairs (data word, D0|0x4000),
 * the row start D2*4+4 past the row address and 0x100 further per row. */
static void blit_rev_pairs(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1, d1;
    uint16_t d3, d4;

    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | 0x4000u)); /* 0x0EEAFC */
    d1 = r->d[1];
    d4 = (uint16_t)r->d[2];                            /* 0x0EEB00 */
    d4 = (uint16_t)(d4 << 2);                          /* 0x0EEB02 asl.w #2 */
    d1 += (uint32_t)(int32_t)(int16_t)d4;              /* 0x0EEB04 ext.l / 0x0EEB06 */
    d1 += 4u;                                          /* 0x0EEB08 addq.l */
    d3 = (uint16_t)r->d[3];
    for (;;) {
        a1 = d1;                                       /* 0x0EEB0A movea.l d1,a1 */
        d1 += 0x100u;                                  /* 0x0EEB0C */
        d4 = (uint16_t)r->d[2];                        /* 0x0EEB12 */
        for (;;) {
            uint16_t w = rd16(m, r->a[0]);             /* 0x0EEB14 */
            r->a[0] += 2u;
            a1 -= 2u;
            wr16(m, a1, w);
            a1 -= 2u;
            wr16(m, a1, (uint16_t)r->d[0]);            /* 0x0EEB16 */
            d4 = (uint16_t)(d4 - 1u);
            if (d4 == 0xFFFFu)
                break;
        }
        d3 = (uint16_t)(d3 - 1u);                      /* 0x0EEB1C dbra d3 */
        if (d3 == 0xFFFFu)
            break;
    }
    r->a[1] = a1;
    r->d[1] = d1;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
}

/* ROM 0x0EEB22: D3+1 rows of D2+1 (D0|0x8000, packed) pairs forward; the row
 * address is D3 << 8 into the plane and walks down one 0x100 row at a time. */
static void blit_fwd_down(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1, d1;
    uint16_t d3, d4;

    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | 0x8000u)); /* 0x0EEB22 */
    d3 = (uint16_t)r->d[3];
    d1 = r->d[1] + ((uint32_t)d3 << 8);                /* 0x0EEB26-0x0EEB2C */
    d3 = (uint16_t)r->d[3];
    for (;;) {
        a1 = d1;                                       /* 0x0EEB2E movea.l d1,a1 */
        d1 -= 0x100u;                                  /* 0x0EEB30 */
        d4 = (uint16_t)r->d[2];                        /* 0x0EEB36 */
        for (;;) {
            wr16(m, a1, (uint16_t)r->d[0]);            /* 0x0EEB38 */
            a1 += 2u;
            wr16(m, a1, rd16(m, r->a[0]));             /* 0x0EEB3A */
            a1 += 2u;
            r->a[0] += 2u;
            d4 = (uint16_t)(d4 - 1u);
            if (d4 == 0xFFFFu)
                break;
        }
        d3 = (uint16_t)(d3 - 1u);                      /* 0x0EEB40 dbra d3 */
        if (d3 == 0xFFFFu)
            break;
    }
    r->a[1] = a1;
    r->d[1] = d1;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
}

/* ROM 0x0EEB46: like 0x0EEAFC but with a 5-word stride (D2*4+4) and D0|0xC000. */
static void blit_rev_wide(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1, d1;
    uint16_t d3, d4;
    int32_t off;

    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | 0xC000u)); /* 0x0EEB46 */
    d3 = (uint16_t)r->d[3];
    d1 = r->d[1] + ((uint32_t)d3 << 8);                /* 0x0EEB4A-0x0EEB50 */
    d4 = (uint16_t)r->d[2];                            /* 0x0EEB52 */
    off = (int32_t)(int16_t)d4;                        /* 0x0EEB54 ext.l */
    d1 += (uint32_t)off;                               /* 0x0EEB56-0x0EEB5C */
    d1 += (uint32_t)off;
    d1 += (uint32_t)off;
    d1 += (uint32_t)off;
    d1 += 4u;                                          /* 0x0EEB5E */
    for (;;) {
        a1 = d1;                                       /* 0x0EEB60 movea.l d1,a1 */
        d1 -= 0x100u;                                  /* 0x0EEB62 */
        d4 = (uint16_t)r->d[2];                        /* 0x0EEB68 */
        for (;;) {
            uint16_t w = rd16(m, r->a[0]);             /* 0x0EEB6A */
            r->a[0] += 2u;
            a1 -= 2u;
            wr16(m, a1, w);
            a1 -= 2u;
            wr16(m, a1, (uint16_t)r->d[0]);            /* 0x0EEB6C */
            d4 = (uint16_t)(d4 - 1u);
            if (d4 == 0xFFFFu)
                break;
        }
        d3 = (uint16_t)(d3 - 1u);                      /* 0x0EEB72 dbra d3 */
        if (d3 == 0xFFFFu)
            break;
    }
    r->a[1] = a1;
    r->d[1] = d1;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
}

int Bb_0EEA78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, a6 = r->a[6], d0, d1, d4, plane;
    uint16_t idx;

    /* 0x0EEA78 movem.l d1-d4/a1,-(a7) */
    r->a[7] -= 20u;
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->d[3]);
    wr32(m, r->a[7] + 12u, r->d[4]);
    wr32(m, r->a[7] + 16u, r->a[1]);

    a0 = rd32(m, a6 + 0x0Cu);                          /* 0x0EEA7C */
    r->d[1] = 0u;                                      /* 0x0EEA80 clr.l d1 */
    d1 = rd16(m, a6 + 0x12u);                          /* 0x0EEA82 */
    d1 = (uint16_t)(d1 << 8);                          /* 0x0EEA86 */
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a6 + 0x14u); /* 0x0EEA88 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d0)); /* 0x0EEA8C */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d0)); /* 0x0EEA8E */
    d1 = (uint16_t)((uint16_t)d1 + (uint16_t)d0);      /* 0x0EEA90 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a6 + 0x10u);     /* 0x0EEA92 */

    d4 = set_word(d0, (uint16_t)((((uint16_t)d0 << 6) | ((uint16_t)d0 >> 10)) & 0xCu)); /* 0x0EEA96-0x0EEA9A rol.w #6 */
    plane = rd32(m, 0x000EEAC4u + (uint32_t)(uint16_t)d4); /* 0x0EEA9E */
    d1 += plane;
    d4 = plane;

    r->d[2] = (r->d[2] & 0xFFFF0000u) |
              (uint32_t)(uint16_t)(int16_t)(int8_t)rd8(m, a0); /* 0x0EEAA4 */
    a0 += 1u;
    r->d[3] = (r->d[3] & 0xFFFF0000u) |
              (uint32_t)(uint16_t)(int16_t)(int8_t)rd8(m, a0); /* 0x0EEAA8 */
    a0 += 1u;

    d4 = d0;                                           /* 0x0EEAAC move.w d0,d4 */
    d0 = (d0 & 0xFFFF0000u) | ((uint16_t)d0 & 0xFFFu); /* 0x0EEAAE andi.w */
    d4 = set_word(d4, (uint16_t)((((uint16_t)d4 << 4) | ((uint16_t)d4 >> 12)) & 0xCu)); /* 0x0EEAB2-0x0EEAB4 rol.w #4 */
    idx = (uint16_t)d4;

    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[4] = d4;
    switch (rd32(m, 0x000EEAD4u + (uint32_t)idx)) {    /* 0x0EEAB8 movea.l / 0x0EEABC jsr (a1) */
    case 0x000EEAE4u:
        push_long(m, r, 0x000EEABEu);                  /* 0x0EEABC jsr (a1) */
        blit_fwd(m, r);
        r->a[7] += 4u;                                 /* the blit's rts */
        break;
    case 0x000EEB22u:
        push_long(m, r, 0x000EEABEu);
        blit_fwd_down(m, r);
        r->a[7] += 4u;
        break;
    case 0x000EEAFCu:
        push_long(m, r, 0x000EEABEu);
        blit_rev_pairs(m, r);
        r->a[7] += 4u;
        break;
    case 0x000EEB46u:
        push_long(m, r, 0x000EEABEu);
        blit_rev_wide(m, r);
        r->a[7] += 4u;
        break;
    default: return -1;
    }

    /* 0x0EEABE movem.l (a7)+,d1-d4/a1 */
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->d[4] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] += 24u;                                    /* 0x0EEAC2 rts */
    return 0;
}
