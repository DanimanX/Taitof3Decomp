/* ROM 0x0CE61E: phase-2 boss tick: dispatch A6+0x6C via 0x0CE63E, then run
 * Fixed (stack pass 2): angle kept in d0 for the Bb_0BDD3E frame.
 * motion 0x0CEA1A (0x0CEA36 for sub-state 0), and reset A6+0x6C when
 * A5+0x6EFD reaches 3. */
#include "bb_auto.h"

/* 0x0CEA36: fly toward (0xA0, 0x70) at speed 0x40; snap and advance A6+0x6C within 5 px. */
static void h_0CEA36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t ang, w;
    uint32_t dx, dy;

    r->a[7] -= 4u; wr32(m, r->a[7], 0x00A00000u); /* 0x0CEA36 */
    r->a[7] -= 4u; wr32(m, r->a[7], 0x00700000u); /* 0x0CEA3C */
    r->a[7] -= 4u; wr32(m, r->a[7], rd32(m, a6 + 6u)); /* 0x0CEA42 */
    r->a[7] -= 4u; wr32(m, r->a[7], rd32(m, a6 + 0x0Au)); /* 0x0CEA46 */
    r->a[7] -= 2u; wr16(m, r->a[7], 0u);          /* 0x0CEA4A */
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);          /* 0x0CEA4E */
    push_long(m, r, 0x000CEA5Au);                 /* 0x0CEA54 jsr $bdc16.l */
    Bb_0BDC16(m, r);
    ang = (uint16_t)((rd16(m, r->a[7] + 4u) >> 8) & 0x00FFu); /* 0x0CEA5A..0x0CEA64 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ang;      /* Whalefix: d0 carries the angle into 0BDD3E */
    r->a[7] += 0x16u;                             /* 0x0CEA5E adda.w #$16,a7 */

    r->a[7] -= 2u; wr16(m, r->a[7], ang);         /* 0x0CEA68 */
    r->a[7] -= 2u; wr16(m, r->a[7], 0x0040u);     /* 0x0CEA6A */
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);          /* 0x0CEA6E */
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);          /* 0x0CEA74 */
    push_long(m, r, 0x000CEA80u);                 /* 0x0CEA7A jsr $bdd3e.l */
    Bb_0BDD3E(m, r);
    dx = rd32(m, r->a[7] + 4u);                   /* 0x0CEA80 */
    dy = rd32(m, r->a[7]);                        /* 0x0CEA84 */
    r->a[7] += 0x0Cu;                             /* 0x0CEA86 */
    r->d[0] = dx;
    r->d[1] = dy;
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + dx);      /* 0x0CEA8A */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + dy); /* 0x0CEA8E */

    w = (uint16_t)(rd16(m, a6 + 6u) - 0x00A0u);   /* 0x0CEA92..0x0CEA9C */
    if (w & 0x8000u)
        w = (uint16_t)(0u - w);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if ((int16_t)w <= 5) {                        /* 0x0CEA9E cmpi.w #$5,d0 ; bgt */
        w = (uint16_t)(rd16(m, a6 + 0x0Au) - 0x0070u); /* 0x0CEAA4..0x0CEAAE */
        if (w & 0x8000u)
            w = (uint16_t)(0u - w);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        if ((int16_t)w <= 5) {                    /* 0x0CEAB0 cmpi.w #$5,d0 ; bgt */
            wr16(m, a6 + 6u, 0x00A0u);            /* 0x0CEAB6 */
            wr16(m, a6 + 0x0Au, 0x0070u);         /* 0x0CEABC */
            wr8(m, a6 + 0x6Cu, (uint8_t)(rd8(m, a6 + 0x6Cu) + 1u)); /* 0x0CEAC2 */
        }
    }
    r->a[7] += 4u;                                /* 0x0CEAC6 rts */
}

int Bb_0CE61E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t d0 = rd8(m, a6 + 0x6Cu);

    r->d[0] = d0;                               /* 0x0CE61E moveq #0,d0 ; move.b $6c(a6),d0 */
    push_long(m, r, 0x000CE62Au);               /* 0x0CE624 jsr ([$ce63e,pc,d0.w*4]) */
    switch (d0) {
    case 0:                                     /* 0x0CE83E rts */
    case 2:                                     /* 0x0CE852 rts */
        r->a[7] += 4u;
        break;
    case 1:                                     /* 0x0CE840 */
        if (rd8(m, a5 + 0x6F01u) == 0xFFu) {
            wr8(m, a6 + 0x6Cu, 0u);
            wr8(m, a5 + 0x6EFDu, (uint8_t)(rd8(m, a5 + 0x6EFDu) + 1u));
        }
        r->a[7] += 4u;
        break;
    default:
        r->a[7] += 4u;
        break;
    }

    push_long(m, r, 0x000CE630u);               /* 0x0CE62C bsr.w $cea1a */
    d0 = rd8(m, a6 + 0x6Cu);                    /* 0x0CEA1A */
    r->d[0] = d0;
    push_long(m, r, 0x000CEA26u);               /* 0x0CEA20 jsr ([$cea2a,pc,d0.w*4]) */
    if (d0 == 0u)
        h_0CEA36(m, r);
    else
        r->a[7] += 4u;                          /* 0x0CEAC8 / 0x0CEACA rts */
    r->a[7] += 4u;                              /* 0x0CEA28 rts */

    if (rd8(m, a5 + 0x6EFDu) == 3u)             /* 0x0CE630 cmpi.b #$3,$6efd(a5) ; bne */
        wr8(m, a6 + 0x6Cu, 0u);                 /* 0x0CE638 clr.b $6c(a6) */
    r->a[7] += 4u;                              /* 0x0CE63C rts */
    return 0;
}
