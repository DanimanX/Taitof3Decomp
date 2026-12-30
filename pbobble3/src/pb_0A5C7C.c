/* ROM 0x0A5C7C: copy 13 descriptor entries from ROM 0x0A5CE4 to 0x41CDF0 and compute Bresenham step vectors via 0x0B4F60. */
#include "pb_auto.h"

/* ROM 0x0B4F60: compute 2D Bresenham step vector (D1.b, D2.b with sign bit 7) between (D1.w, D2.w) and (D3.w, D4.w) over D0.w steps. */
static int sub_0B4F60(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    uint16_t d4w = (uint16_t)r->d[4];

    if (d3w < d1w) {                                /* 0x0B4F60..0x0B4F62 cmp.w d1, d3 ; bcc.b $b4f76 */
        d1w = (uint16_t)(d1w - d3w);                /* 0x0B4F64 sub.w d3, d1 */
        wr16(m, 0x0041F880u, d1w);                  /* 0x0B4F66 move.w d1, $41f880.l */
        wr8(m, 0x0041F888u, 1u);                    /* 0x0B4F6C move.b #$1, $41f888.l */
    } else {
        d3w = (uint16_t)(d3w - d1w);                /* 0x0B4F76 sub.w d1, d3 */
        wr16(m, 0x0041F880u, d3w);                  /* 0x0B4F78 move.w d3, $41f880.l */
        wr8(m, 0x0041F888u, 0u);                    /* 0x0B4F7E move.b #$0, $41f888.l */
    }

    if (d4w < d2w) {                                /* 0x0B4F86..0x0B4F88 cmp.w d2, d4 ; bcc.b $b4f9c */
        d2w = (uint16_t)(d2w - d4w);                /* 0x0B4F8A sub.w d4, d2 */
        wr16(m, 0x0041F882u, d2w);                  /* 0x0B4F8C move.w d2, $41f882.l */
        wr8(m, 0x0041F889u, 1u);                    /* 0x0B4F92 move.b #$1, $41f889.l */
    } else {
        d4w = (uint16_t)(d4w - d2w);                /* 0x0B4F9C sub.w d2, d4 */
        wr16(m, 0x0041F882u, d4w);                  /* 0x0B4F9E move.w d4, $41f882.l */
        wr8(m, 0x0041F889u, 0u);                    /* 0x0B4FA4 move.b #$0, $41f889.l */
    }

    wr16(m, 0x0041F884u, 0u);                       /* 0x0B4FAC clr.w $41f884.l */
    wr16(m, 0x0041F886u, 0u);                       /* 0x0B4FB2 clr.w $41f886.l */
    d1w = rd16(m, 0x0041F880u);                     /* 0x0B4FB8 move.w $41f880.l, d1 */
    d2w = rd16(m, 0x0041F882u);                     /* 0x0B4FBE move.w $41f882.l, d2 */

    if (d2w < d1w) {                                /* 0x0B4FC4..0x0B4FC6 cmp.w d1, d2 ; bcc.b $b4ffa */
        for (;;) {
            if (d0w == 0u) {                        /* 0x0B4FC8..0x0B4FCC subi.w #$1, d0 ; bcs.b $b502c */
                d0w = 0xFFFFu;
                break;
            }
            d0w = (uint16_t)(d0w - 1u);
            wr16(m, 0x0041F884u, (uint16_t)(rd16(m, 0x0041F884u) + 1u)); /* 0x0B4FCE */
            d1w = (uint16_t)(d1w - rd16(m, 0x0041F882u)); /* 0x0B4FD6 */
            d1w = (uint16_t)(d1w - rd16(m, 0x0041F882u)); /* 0x0B4FDC */
            if ((int16_t)d1w < 0) {                 /* 0x0B4FE2 bpl.b $b4fc8 */
                wr16(m, 0x0041F886u, (uint16_t)(rd16(m, 0x0041F886u) + 1u)); /* 0x0B4FE4 */
                d1w = (uint16_t)(d1w + rd16(m, 0x0041F880u)); /* 0x0B4FEC */
                d1w = (uint16_t)(d1w + rd16(m, 0x0041F880u)); /* 0x0B4FF2 */
            }
        }
    } else {
        for (;;) {
            if (d0w == 0u) {                        /* 0x0B4FFA..0x0B4FFE subi.w #$1, d0 ; bcs.b $b502c */
                d0w = 0xFFFFu;
                break;
            }
            d0w = (uint16_t)(d0w - 1u);
            wr16(m, 0x0041F886u, (uint16_t)(rd16(m, 0x0041F886u) + 1u)); /* 0x0B5000 */
            d2w = (uint16_t)(d2w - rd16(m, 0x0041F880u)); /* 0x0B5008 */
            d2w = (uint16_t)(d2w - rd16(m, 0x0041F880u)); /* 0x0B500E */
            if ((int16_t)d2w < 0) {                 /* 0x0B5014 bpl.b $b4ffa */
                wr16(m, 0x0041F884u, (uint16_t)(rd16(m, 0x0041F884u) + 1u)); /* 0x0B5016 */
                d2w = (uint16_t)(d2w + rd16(m, 0x0041F882u)); /* 0x0B501E */
                d2w = (uint16_t)(d2w + rd16(m, 0x0041F882u)); /* 0x0B5024 */
            }
        }
    }

    {
        uint8_t d1b = rd8(m, 0x0041F885u);          /* 0x0B502C..0x0B5040 */
        uint8_t d2b = rd8(m, 0x0041F887u);          /* 0x0B5046..0x0B505A */
        if (rd8(m, 0x0041F888u) != 0u) {
            d1b |= 0x80u;
        }
        if (rd8(m, 0x0041F889u) != 0u) {
            d2b |= 0x80u;
        }
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = (set_word(r->d[1], d1w) & 0xFFFFFF00u) | d1b;
        r->d[2] = (set_word(r->d[2], d2w) & 0xFFFFFF00u) | d2b;
        r->d[3] = set_word(r->d[3], d3w);
        r->d[4] = set_word(r->d[4], d4w);
    }

    r->a[7] += 4u;                                  /* 0x0B5060 rts */
    return 0;
}

int Pb_0A5C7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0041CDF0u;                      /* 0x0A5C7C lea.l $41cdf0.l, a0 */
    uint32_t a1 = 0x000A5CE4u;                      /* 0x0A5C82 lea.l $a5ce4.l, a1 */
    uint16_t d0w = 0x000Cu;                         /* 0x0A5C88 move.w #$c, d0 */
    int rc;

    r->d[0] = set_word(r->d[0], d0w);
    for (;;) {
        push_long(m, r, r->d[0]);                   /* 0x0A5C8C movem.l d0, -(a7) */
        wr32(m, a0 + 0u, rd32(m, a1 + 0u));         /* 0x0A5C90 move.l (a1), (a0) */
        wr32(m, a0 + 4u, rd32(m, a1 + 4u));         /* 0x0A5C92 move.l $4(a1), $4(a0) */
        wr32(m, a0 + 8u, rd32(m, a1 + 8u));         /* 0x0A5C98 move.l $8(a1), $8(a0) */
        wr32(m, a0 + 12u, rd32(m, a1 + 12u));       /* 0x0A5C9E move.l $c(a1), $c(a0) */

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x70u;  /* 0x0A5CA4 move.b #$70, d0 */
        r->d[1] = set_word(r->d[1], rd16(m, a0 + 12u)); /* 0x0A5CA8 move.w $c(a0), d1 */
        r->d[2] = set_word(r->d[2], rd16(m, a0 + 14u)); /* 0x0A5CAC move.w $e(a0), d2 */
        r->d[3] = set_word(r->d[3], rd16(m, a0 + 8u));  /* 0x0A5CB0 move.w $8(a0), d3 */
        r->d[4] = set_word(r->d[4], rd16(m, a0 + 10u)); /* 0x0A5CB4 move.w $a(a0), d4 */
        r->a[0] = a0;
        r->a[1] = a1;

        push_long(m, r, 0x000A5CBEu);               /* 0x0A5CB8 jsr $b4f60.l */
        if ((rc = sub_0B4F60(m, r)) < 0) return rc;

        wr8(m, a0 + 8u, (uint8_t)r->d[1]);          /* 0x0A5CBE move.b d1, $8(a0) */
        wr8(m, a0 + 9u, 0u);                        /* 0x0A5CC2 clr.b $9(a0) */
        wr8(m, a0 + 10u, (uint8_t)r->d[2]);         /* 0x0A5CC6 move.b d2, $a(a0) */
        wr8(m, a0 + 11u, 0u);                       /* 0x0A5CCA clr.b $b(a0) */

        r->d[0] = rd32(m, r->a[7]);                 /* 0x0A5CCE movem.l (a7)+, d0 */
        r->a[7] += 4u;
        a0 += 0x10u;                                /* 0x0A5CD2 adda.l #$10, a0 */
        a1 += 0x10u;                                /* 0x0A5CD8 adda.l #$10, a1 */

        d0w = (uint16_t)((uint16_t)r->d[0] - 1u);   /* 0x0A5CDE dbra d0, $a5c8c */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x0A5CE2 rts */
    return 0;
}
