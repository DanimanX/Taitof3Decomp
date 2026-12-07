/* ROM 0x025632: compute object AABB (D2..D5) from A4+8/0xC +/- A4+0x28/0x2C, run enemy/hitbox collision loop 0x0256AA, then tail-call player collision check 0x025930. */
#include "gl_auto.h"

static uint16_t hitbox_accum_flags(const f3mem_t *m, uint32_t a5, uint32_t a0_val_addr, uint16_t d1w, uint16_t *d0w_out)
{
    uint16_t d3w = 0x3FFFu;                                     /* 0x025712 / 0x025762 / 0x0257AA */
    uint16_t d2w = rd16(m, a0_val_addr) & d3w;                  /* 0x025716..0x02571A */
    uint16_t d0w = (uint16_t)((d1w & d3w) + d2w);               /* 0x025718..0x02571E */

    if (d0w >= d3w) {                                           /* 0x025720..0x025722 cmp.w d3, d0 ; bcs */
        d0w = d3w;                                              /* 0x025724 */
    }
    d1w |= rd16(m, a0_val_addr);                                /* 0x025726 / 0x025776 / 0x0257BE */
    d1w = (uint16_t)((d1w & 0xC000u) + d0w);                    /* 0x025728..0x02572C */
    if (rd8(m, a5 - 0x34EEu) == 0u) {                           /* 0x02572E / 0x02578A / 0x0257D2 */
        d1w = 0u;
    }
    *d0w_out = d0w;
    return d1w;
}

/* ROM 0x0256AA: check AABB (D2..D5) against active collision entries at A5-0x3CF0 (count *(A5-0x3CF8)+1), updating target status bytes and accumulating hit flags in D1.w. */
static int sGl_0256AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t saved_d7 = r->d[7];
    int32_t d2 = (int32_t)r->d[2], d3 = (int32_t)r->d[3];
    int32_t d4 = (int32_t)r->d[4], d5 = (int32_t)r->d[5];
    uint16_t d1w = 0u;                                          /* 0x0256AC clr.w d1 */
    int16_t cnt = (int16_t)rd16(m, a5 - 0x3CF8u);               /* 0x0256AE move.w -$3cf8(a5), d7 */

    push_long(m, r, saved_d7);                                  /* 0x0256AA move.l d7, -(a7) */
    if (cnt >= 0) {                                             /* 0x0256B2 bpl.b $256b8 */
        uint32_t a0 = a5 - 0x3CF0u;                             /* 0x0256B8 lea.l -$3cf0(a5), a0 */
        uint16_t d7w = (uint16_t)cnt;
        uint16_t d0w = (uint16_t)r->d[0];
        uint32_t a1 = r->a[1];

        do {
            uint32_t entry = a0;
            a0 += 4u;
            if (d5 <= (int32_t)rd32(m, entry + 0u)) {           /* 0x0256BC..0x0256BE */
                a0 += 0x1Cu;                                    /* 0x0256D8 */
                continue;
            }
            a0 += 4u;
            if (d4 > (int32_t)rd32(m, entry + 4u)) {            /* 0x0256C0..0x0256C2 */
                a0 += 0x18u;                                    /* 0x0256E4 */
                continue;
            }
            a0 += 4u;
            if (d3 <= (int32_t)rd32(m, entry + 8u)) {           /* 0x0256C4..0x0256C6 */
                a0 += 0x14u;                                    /* 0x0256F0 */
                continue;
            }
            a0 += 4u;
            if (d2 > (int32_t)rd32(m, entry + 12u)) {           /* 0x0256C8..0x0256CA */
                a0 += 0x10u;                                    /* 0x0256CC */
                continue;
            }
            {
                uint16_t w = rd16(m, a0);                       /* 0x0256FC tst.w (a0)+ */
                a0 += 2u;
                if (w == 0u) {                                  /* 0x0256FE bne.b $2574e */
                    uint8_t b = rd8(m, rd32(m, a0 + 0x0Au));    /* 0x025700 */
                    d0w = (uint16_t)(b & 3u);                   /* 0x025706 */
                    if (d0w != 0u) {                            /* 0x02570A */
                        push_long(m, r, r->d[3]);               /* 0x02570E movem.l d2-d3, -(a7) */
                        push_long(m, r, r->d[2]);
                        d1w = hitbox_accum_flags(m, a5, a0, d1w, &d0w);
                        a0 += 2u;                               /* 0x025726 or.w (a0)+, d1 */
                        r->a[7] += 8u;                          /* 0x025736 movem.l (a7)+, d2-d3 */
                        a0 += 8u;                               /* 0x02573A addq.l #$8, a0 */
                        a1 = rd32(m, a0);                       /* 0x02573C movea.l (a0)+, a1 */
                        a0 += 4u;
                        wr8(m, a1, (uint8_t)((rd8(m, a1) & 0xFCu) | 0x0Cu)); /* 0x02573E..0x025742 */
                        continue;
                    }
                } else {                                        /* 0x02574E */
                    if (d2 <= (int32_t)rd32(m, a0 + 2u) && (rd8(m, rd32(m, a0 + 0x0Au)) & 1u) != 0u) { /* 0x02574E..0x02575C */
                        push_long(m, r, r->d[3]);               /* 0x02575E movem.l d2-d3, -(a7) */
                        push_long(m, r, r->d[2]);
                        d1w = hitbox_accum_flags(m, a5, a0, d1w, &d0w);
                        a1 = rd32(m, a0 + 0x0Au);               /* 0x02577E */
                        wr8(m, a1, (uint8_t)((rd8(m, a1) & 0xFEu) | 0x04u)); /* 0x025782..0x025786 */
                        r->a[7] += 8u;                          /* 0x025792 */
                    }
                    if (d3 > (int32_t)rd32(m, a0 + 6u) && (rd8(m, rd32(m, a0 + 0x0Au)) & 2u) != 0u) { /* 0x025796..0x0257A4 */
                        push_long(m, r, r->d[3]);               /* 0x0257A6 movem.l d2-d3, -(a7) */
                        push_long(m, r, r->d[2]);
                        d1w = hitbox_accum_flags(m, a5, a0, d1w, &d0w);
                        a1 = rd32(m, a0 + 0x0Au);               /* 0x0257C6 */
                        wr8(m, a1, (uint8_t)((rd8(m, a1) & 0xFDu) | 0x08u)); /* 0x0257CA..0x0257CE */
                        r->a[7] += 8u;                          /* 0x0257DA */
                    }
                }
                a0 += 0x0Eu;                                    /* 0x0257DE lea.l $e(a0), a0 */
            }
        } while (d7w-- != 0u);                                  /* dbra d7, $256bc */

        r->d[0] = set_word(r->d[0], d0w);
        r->a[0] = a0;
        r->a[1] = a1;
    }

    r->d[1] = set_word(r->d[1], d1w);
    r->d[7] = rd32(m, r->a[7]);                                 /* 0x0256B4 / 0x0256D4 / 0x02574A / 0x0257E6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                              /* rts */
    return 0;
}

/* ROM 0x025930: test AABB (D2..D5) against player 1 (A5-0x34AC) and player 2 (A5-0x33AC) hitboxes; set hit bit 7 and return D0=-1 if hit, 0 otherwise. */
static int sGl_025930(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int32_t d2 = (int32_t)r->d[2], d3 = (int32_t)r->d[3];
    int32_t d4 = (int32_t)r->d[4], d5 = (int32_t)r->d[5];
    uint32_t d0 = 0u;                                           /* 0x025930 moveq #$0, d0 */
    uint32_t a0 = r->a[0];

    if ((rd8(m, a5 - 0x34EEu) & 1u) != 0u) {                    /* 0x025932..0x025938 */
        a0 = a5 - 0x34ACu;                                      /* 0x02593A lea.l -$34ac(a5), a0 */
        if (d3 > (int32_t)rd32(m, a0) && (a0 += 4u, d2 <= (int32_t)rd32(m, a0)) &&
            (a0 += 4u, d5 > (int32_t)rd32(m, a0)) && (a0 += 4u, d4 <= (int32_t)rd32(m, a0))) {
            a0 += 4u;
            wr8(m, a5 - 0x34C4u, rd8(m, a5 - 0x34C4u) | 0x80u); /* 0x02594E bset.b #$7, -$34c4(a5) */
            d0 = 0xFFFFFFFFu;                                   /* 0x025954 moveq #$ff, d0 */
        } else {
            a0 += 4u;
        }
    }

    if ((rd8(m, a5 - 0x34EEu) & 2u) != 0u) {                    /* 0x025956..0x02595C */
        a0 = a5 - 0x33ACu;                                      /* 0x02595E lea.l -$33ac(a5), a0 */
        if (d3 > (int32_t)rd32(m, a0) && (a0 += 4u, d2 <= (int32_t)rd32(m, a0)) &&
            (a0 += 4u, d5 > (int32_t)rd32(m, a0)) && (a0 += 4u, d4 <= (int32_t)rd32(m, a0))) {
            a0 += 4u;
            wr8(m, a5 - 0x33C4u, rd8(m, a5 - 0x33C4u) | 0x80u); /* 0x025972 bset.b #$7, -$33c4(a5) */
            d0 = 0xFFFFFFFFu;                                   /* 0x025978 moveq #$ff, d0 */
        } else {
            a0 += 4u;
        }
    }

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;                                              /* 0x02597C rts */
    return 0;
}

int Gl_025632(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 0x28u);                          /* 0x025632 */
    uint32_t x = rd32(m, a4 + 8u);                              /* 0x025636 */
    uint32_t d2 = x - d0;                                       /* 0x02563C */
    uint32_t d3 = x + d0;                                       /* 0x02563E */
    uint32_t y;

    d0 = rd32(m, a4 + 0x2Cu);                                   /* 0x025640 */
    y = rd32(m, a4 + 0x0Cu);                                    /* 0x025644 */
    r->d[0] = d0;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = y - d0;                                           /* 0x02564A */
    r->d[5] = y + d0;                                           /* 0x02564C */

    push_long(m, r, 0x00025652u);                               /* 0x02564E jsr $256aa(pc) */
    sGl_0256AA(m, r);
    return sGl_025930(m, r);                                    /* 0x025652 bra.w $25930 */
}
