/* ROM 0x0AF266: one tick of the elevator-platform rider at A4 while it is in
 * the "falling" phase: probe the floor under it (0x4466), drain the A4+0x64
 * fall (A4+0x1800 per tick) into the A4+0x46 position, ask 0x4512/0x4540 how
 * far the body overlaps the surface and, when it is deep enough, clamp A4+0x46
 * against the hit box the probe returned. It then re-enters the object's own
 * task body through the two A4+0x14/A4+0x18 dispatch words (which land in the
 * 0x0AF456 walker, ending in the shared 0x3FEA epilogue). */
#include "ea_auto.h"
static inline int16_t sig(uint32_t v) { return (int16_t)(uint16_t)v; }

static inline uint16_t w16(const f3mem_t *m, uint32_t base, uint32_t off)
{
    return rd16(m, base + off);
}

/* CMP2.w: the branch's BCS means "outside" the SIGNED, inclusive bounds
 * {lo.w, hi.w} read at the operand (same rule as src/enemy/obj_119BBE.c). */
static int cmp2_inside(uint16_t v, uint16_t lo, uint16_t hi)
{
    return !((int16_t)v < (int16_t)lo || (int16_t)v > (int16_t)hi);
}


/* ---- callee 0x0BD8A4 (entry with D3 = 0) ------------------------------ */
/* Tile map A5+0x98C probe, then the object list at 0x41B81C; D0.w = hit
 * value (0x8000 when out of range) and A0 = hit record (0xBD5AE default). */
static uint16_t h_BD8A4(const f3mem_t *m, uint32_t a5, uint16_t d0, uint16_t d1,
                        uint32_t *a0_out)
{
    uint16_t d2 = d0;                                   /* 0BD8AA */
    uint16_t d3, d4;
    uint32_t a0, a1, a2;

    d4 = (uint16_t)(d1 - w16(m, a5, 0x998u));           /* 0BD8AC */
    d4 = (uint16_t)(sig(d4) >> 2);                      /* 0BD8B2 */
    if (d4 >= w16(m, a5, 0x99Cu))                       /* 0BD8B4 bcc */
        goto oob;
    d4 = (uint16_t)(d0 - w16(m, a5, 0x99Au));           /* 0BD8BA */
    d4 = (uint16_t)(sig(d4) >> 1);                      /* 0BD8C0 */
    if (d4 >= w16(m, a5, 0x99Eu))                       /* 0BD8C2 bcc */
        goto oob;

    a0 = rd32(m, a5 + 0x98Cu);                          /* 0BD8C8 */
    d4 = rd16(m, a0 + (uint32_t)(int32_t)sig(d4) * 2u); /* 0BD8F6 (a0,d4.w*2) */
    d4 = (uint16_t)-(int16_t)d4;                        /* 0BD8FA neg.w */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)(int32_t)sig(d4) * 2u - 2u); /* 0BD8FC adda.w */
    a0 -= 4u;                                           /* 0BD900 subq.w #4,a0 */
    goto scan;

oob:
    d0 = 0x8000u;                                       /* 0BD896 */
    a0 = 0xBD5AEu;                                      /* 0BD89A */
    goto objects;                                       /* 0BD8A0 bra.w $bd90c */
scan:
    a0 += 4u;                                           /* 0BD902 */
    while (sig(d1) < sig(rd16(m, a0)))                   /* 0BD904 blt */
        a0 += 4u;
    d0 = rd16(m, a0);                                    /* 0BD908 move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)sig(rd16(m, a0));            /* 0BD90A adda.w (a0),a0 */

objects:
    a2 = 0x41B81Cu;                                      /* 0BD90C */
    if (sig(rd16(m, 0x41B818u)) >= 0) {                  /* 0BD916/0BD91C bmi */
        d3 = rd16(m, 0x41B818u);
        for (;;) {
            a1 = rd32(m, a2);                            /* 0BD920 */
            a2 += 4u;
            if (rd32(m, a1 + 0x24u) != 0                     /* 0BD922 beq */
                && cmp2_inside(d2, w16(m, a1, 0x2Cu), w16(m, a1, 0x2Eu))
                && sig(d0) < sig(w16(m, a1, 0x26u))          /* 0BD930 bge */
                && sig(d1) >= sig(w16(m, a1, 0x26u))) {      /* 0BD936 blt */
                d0 = w16(m, a1, 0x26u);                      /* 0BD93C */
                a0 = a1 + 0x2Cu;                             /* 0BD940 */
            }
            if (cmp2_inside(d2, w16(m, a1, 0x3Cu), w16(m, a1, 0x3Eu))  /* 0BD944 */
                && sig(d0) < sig(w16(m, a1, 0x36u))                /* 0BD94C */
                && sig(d1) >= sig(w16(m, a1, 0x36u))) {            /* 0BD952 */
                d0 = w16(m, a1, 0x36u);                            /* 0BD958 */
                a0 = a1 + 0x3Cu;                                   /* 0BD95C */
            }
            if ((uint16_t)--d3 == 0xFFFFu)                         /* 0BD960 dbra */
                break;
        }
    }
    *a0_out = a0;                                        /* 0BD964 movem + rts */
    return d0;
}

/* ---- callee 0x0BD9C8 (entry with D3 = 0) ------------------------------ */
/* Same walk on the A5+0x990 map, mirrored comparisons; 0x7FFF default. */
static uint16_t h_BD9C8(const f3mem_t *m, uint32_t a5, uint16_t d0, uint16_t d1,
                        uint32_t *a0_out)
{
    uint16_t d2 = d0;                                   /* 0BD9CE */
    uint16_t d3, d4;
    uint32_t a0, a1, a2;

    d4 = (uint16_t)(d1 - w16(m, a5, 0x998u));           /* 0BD9D0 */
    d4 = (uint16_t)(sig(d4) >> 2);                      /* 0BD9D6 */
    if (d4 >= w16(m, a5, 0x99Cu))                       /* 0BD9D8 bcc */
        goto oob;
    d4 = (uint16_t)(d0 - w16(m, a5, 0x99Au));           /* 0BD9DE */
    d4 = (uint16_t)(sig(d4) >> 1);                      /* 0BD9E4 */
    if (d4 >= w16(m, a5, 0x99Eu))                       /* 0BD9E6 bcc */
        goto oob;

    a0 = rd32(m, a5 + 0x990u);                          /* 0BD9EC */
    d4 = rd16(m, a0 + (uint32_t)(int32_t)sig(d4) * 2u); /* 0BDA1A */
    d4 = (uint16_t)-(int16_t)d4;                        /* 0BDA1E neg.w */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)(int32_t)sig(d4) * 2u - 2u); /* 0BDA20 adda.w */
    a0 -= 4u;                                           /* 0BDA24 */
    goto scan;

oob:
    d0 = 0x7FFFu;                                       /* 0BD9BC */
    a0 = 0xBD5AEu;                                      /* 0BD9C0 */
    goto objects;                                       /* 0BD9C6 bra.b $bda30 */
scan:
    a0 += 4u;                                           /* 0BDA26 */
    while (sig(d1) > sig(rd16(m, a0)))                   /* 0BDA28 bgt */
        a0 += 4u;
    d0 = rd16(m, a0);                                    /* 0BDA2C move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)sig(rd16(m, a0));            /* 0BDA2E adda.w (a0),a0 */

objects:
    a2 = 0x41B81Cu;                                      /* 0BDA30 */
    if (sig(rd16(m, 0x41B818u)) >= 0) {                  /* 0BDA3A/0BDA40 bmi */
        d3 = rd16(m, 0x41B818u);
        for (;;) {
            a1 = rd32(m, a2);                            /* 0BDA44 */
            a2 += 4u;
            if (rd32(m, a1 + 0x24u) != 0                     /* 0BDA46 beq */
                && cmp2_inside(d2, w16(m, a1, 0x2Cu), w16(m, a1, 0x2Eu))
                && sig(d0) > sig(w16(m, a1, 0x24u))          /* 0BDA54 ble */
                && sig(d1) <= sig(w16(m, a1, 0x24u))) {      /* 0BDA5A bgt */
                d0 = w16(m, a1, 0x24u);                      /* 0BDA60 */
                a0 = a1 + 0x2Cu;                             /* 0BDA64 */
            }
            if (cmp2_inside(d2, w16(m, a1, 0x3Cu), w16(m, a1, 0x3Eu))  /* 0BDA68 */
                && sig(d0) > sig(w16(m, a1, 0x34u))                /* 0BDA70 */
                && sig(d1) <= sig(w16(m, a1, 0x34u))) {            /* 0BDA76 */
                d0 = w16(m, a1, 0x34u);                            /* 0BDA7C */
                a0 = a1 + 0x3Cu;                                   /* 0BDA80 */
            }
            if ((uint16_t)--d3 == 0xFFFFu)                         /* 0BDA84 dbra */
                break;
        }
    }
    *a0_out = a0;                                        /* 0BDA88 movem + rts */
    return d0;
}

/* cmp2: C set when the value is outside [lo,hi] (range reversed when
 * lo > hi); Z set when it equals either bound. */
static int cmp2_w_out(int16_t v, int16_t lo, int16_t hi)
{
    return (lo <= hi) ? !(v >= lo && v <= hi) : !(v > hi || v < lo);
}

/* bftst on the bitfield window at a4+0x5E, bit n counted from the MSB. */
static int bftst_5e(const f3mem_t *m, uint32_t a4, unsigned n)
{
    return (rd8(m, a4 + 0x5Eu + (n >> 3)) >> (7u - (n & 7u))) & 1u;
}

static void bfset_5e(const f3mem_t *m, uint32_t a4, unsigned n)
{
    uint32_t a = a4 + 0x5Eu + (n >> 3);
    wr8(m, a, (uint8_t)(rd8(m, a) | (0x80u >> (n & 7u))));
}

/* ---- 0x000049F2: sector gate ------------------------------------------
 * D0.w = 0 inside the sector (and sets bit 1 of a4+0x5E), 1 when the actor
 * may move (D1.w = signed distance), -1 when the vertical test fails. */
static void h_49F2(const f3mem_t *m, uint32_t a4, uint32_t *d0io, uint32_t *d1io)
{
    uint32_t a5 = F3_A5;
    uint16_t v;

    /* 0x0049F2 move.w $4a(a4),d0 ; sub.w $1bc6(a5),d0 ; cmp2.w (8,0x11f) */
    v = (uint16_t)(rd16(m, a4 + 0x4Au) - rd16(m, a5 + 0x1BC6u));
    if (cmp2_w_out((int16_t)v, 8, 0x11F)) {
        /* 0x004A02 move.w #$ffff,d0 ; rts */
        *d0io = set_word(*d0io, 0xFFFFu);
        return;
    }
    /* 0x004A08 move.w $46(a4),d0 ; add.w $52(a4),d0 ; sub.w $1bc4(a5),d0 */
    v = (uint16_t)(rd16(m, a4 + 0x46u) + rd16(m, a4 + 0x52u));
    v = (uint16_t)(v - rd16(m, a5 + 0x1BC4u));
    /* 0x004A14 move.w d0,d1 ; sub.w #$147,d1 ; bgt $4a26 */
    {
        int16_t d1 = (int16_t)((int16_t)v - 0x0147);
        if (d1 > 0) {
            *d0io = set_word(*d0io, 1u);           /* 0x004A26 */
            *d1io = set_word(*d1io, (uint16_t)d1);
            return;
        }
        /* 0x004A1C move.w d0,d1 (d1 reloaded from D0) ; sub.w #$fff8,d1 ;
         * bge $4a2c */
        d1 = (int16_t)((int16_t)v - (int16_t)0xFFF8);
        if (d1 >= 0) {
            bfset_5e(m, a4, 1);                    /* 0x004A2C */
            *d0io = set_word(*d0io, 0u);           /* 0x004A32 clr.w d0 */
            *d1io = set_word(*d1io, (uint16_t)d1);
            return;
        }
        /* 0x004A24 neg.w d1 ; falls through to the "1" return */
        *d0io = set_word(*d0io, 1u);
        *d1io = set_word(*d1io, (uint16_t)(-(int16_t)d1));
    }
}

/* ---- 0x00004856: place the actor's 8-point box from its offset table ---- */
static void h_4856(const f3mem_t *m, uint32_t a4, uint32_t *d0io, uint32_t *d1io)
{
    uint32_t a0 = rd32(m, a4 + 4u);                /* 0x004856 move.l $4(a4),d0 */
    uint16_t d0w, d1w;

    *d0io = a0;                                    /* the long load sets all of D0 */
    if (a0 == 0u)
        return;                                    /* 0x00485A beq $48f4 */
    /* 0x004860 tst.w $ac(a4) ; bne $4876 */
    if (rd16(m, a4 + 0xACu) == 0u) {
        wr16(m, a4 + 0xA8u, rd16(m, a4 + 0x86u));  /* 0x004866 */
        d0w = rd16(m, a4 + 0x70u);                 /* 0x00486C */
        d1w = rd16(m, a4 + 0x7Au);                 /* 0x004870 */
    } else {
        wr16(m, a4 + 0xA8u, rd16(m, a4 + 0x88u));  /* 0x004876 */
        d0w = rd16(m, a4 + 0x72u);                 /* 0x00487C */
        d1w = rd16(m, a4 + 0x7Cu);                 /* 0x004880 */
    }
    wr16(m, a0 + 0x0u, d0w);                       /* 0x004884 */
    wr16(m, a0 + 0x2u, (uint16_t)(d0w + rd16(m, a4 + 0x76u))); /* 0x004886 */
    d0w = rd16(m, a4 + 0x74u);                     /* 0x00488E */
    wr16(m, a0 + 0x4u, d0w);                       /* 0x004892 */
    wr16(m, a0 + 0x6u, (uint16_t)(d0w + rd16(m, a4 + 0x78u))); /* 0x004896 */
    wr16(m, a0 + 0x8u, d1w);                       /* 0x00489E */
    wr16(m, a0 + 0xAu, (uint16_t)(d1w + rd16(m, a4 + 0x80u))); /* 0x0048A2 */
    d0w = rd16(m, a4 + 0x7Eu);                     /* 0x0048AA */
    wr16(m, a0 + 0xCu, d0w);                       /* 0x0048AE */
    wr16(m, a0 + 0xEu, (uint16_t)(d0w + rd16(m, a4 + 0x82u))); /* 0x0048B2 */
    wr16(m, a4 + 0xAAu, rd16(m, a4 + 0x8Au));      /* 0x0048BA */
    /* 0x0048C0 move.w $46(a4),d0 ; move.w $4a(a4),d1 ;
     * add.w $52(a4),d0 ; add.w $54(a4),d1 */
    d0w = (uint16_t)(rd16(m, a4 + 0x46u) + rd16(m, a4 + 0x52u));
    d1w = (uint16_t)(rd16(m, a4 + 0x4Au) + rd16(m, a4 + 0x54u));
    /* 0x0048D0..0x0048EA: the 8 box words become their relative corners */
    wr16(m, a0 + 0x0u, (uint16_t)(rd16(m, a0 + 0x0u) + d0w));
    wr16(m, a0 + 0x2u, (uint16_t)(rd16(m, a0 + 0x2u) + d0w));
    wr16(m, a0 + 0x4u, (uint16_t)(rd16(m, a0 + 0x4u) + d1w));
    wr16(m, a0 + 0x6u, (uint16_t)(rd16(m, a0 + 0x6u) + d1w));
    wr16(m, a0 + 0x8u, (uint16_t)(rd16(m, a0 + 0x8u) + d0w));
    wr16(m, a0 + 0xAu, (uint16_t)(rd16(m, a0 + 0xAu) + d0w));
    wr16(m, a0 + 0xCu, (uint16_t)(rd16(m, a0 + 0xCu) + d1w));
    wr16(m, a0 + 0xEu, (uint16_t)(rd16(m, a0 + 0xEu) + d1w));
    wr8(m, a0 + 0x13u, 1u);                        /* 0x0048EE */
    *d0io = set_word(*d0io, d0w);
    *d1io = set_word(*d1io, d1w);
}

/* ---- 0x00003FF4: queue the draw record into the A5+0x1D08 ring ------- */
static void h_3FF4(const f3mem_t *m, uint32_t a4, uint32_t *d0io, uint32_t *d1io,
                   uint32_t *d2io, uint32_t *d3io, uint32_t *a2io)
{
    uint32_t a5 = F3_A5;
    uint32_t d0, d1, d2, d3, a1, a2;
    uint16_t d0w;

    /* 0x003FF4 tst.w $b4(a4) ; bne $406e (rts) */
    if (rd16(m, a4 + 0xB4u) != 0u)
        return;
    /* 0x003FFA move.w $46(a4),d0 ; move.w $4a(a4),d1 ;
     * add.w $52(a4),d0 ; add.w $54(a4),d1 ;
     * sub.w $1bc4(a5),d0 ; sub.w $1bc6(a5),d1 */
    d0 = set_word(*d0io, rd16(m, a4 + 0x46u));
    d1 = set_word(*d1io, rd16(m, a4 + 0x4Au));
    d0 = set_word(d0, (uint16_t)((d0 & 0xFFFFu) + rd16(m, a4 + 0x52u)));
    d1 = set_word(d1, (uint16_t)((d1 & 0xFFFFu) + rd16(m, a4 + 0x54u)));
    d0 = set_word(d0, (uint16_t)((d0 & 0xFFFFu) - rd16(m, a5 + 0x1BC4u)));
    d1 = set_word(d1, (uint16_t)((d1 & 0xFFFFu) - rd16(m, a5 + 0x1BC6u)));
    /* 0x004012 movea.l $8(a4),a1 ; d3 = ((a1)+1)<<4 ; d2 = ((a1+2)+1)<<3 */
    a1 = rd32(m, a4 + 8u);
    d3 = set_word(*d3io, rd16(m, a1));
    d2 = set_word(*d2io, rd16(m, a1 + 2u));
    d2 = set_word(d2, (uint16_t)((d2 & 0xFFFFu) + 1u));
    d3 = set_word(d3, (uint16_t)((d3 & 0xFFFFu) + 1u));
    d2 = set_word(d2, (uint16_t)((d2 & 0xFFFFu) << 3));
    d3 = set_word(d3, (uint16_t)((d3 & 0xFFFFu) << 4));
    d0 = set_word(d0, (uint16_t)((d0 & 0xFFFFu) - (d2 & 0xFFFFu)));
    d1 = set_word(d1, (uint16_t)((d1 & 0xFFFFu) - (d3 & 0xFFFFu)));
    /* 0x004028 move.w $4e(a4),d2 ; andi.w #7,d2 */
    d2 = set_word(d2, (uint16_t)(rd16(m, a4 + 0x4Eu) & 7u));
    /* 0x004030 lea $1cf0(a5),a2 ; lea (a2,d2.w*2),a2 ; tst.w (a2) */
    a2 = a5 + 0x1CF0u + 2u * (uint16_t)(d2 & 0xFFFFu);
    if (rd16(m, a2) != 0u) {
        /* 0x00403C subq.w #1,(a2) */
        wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u));
        /* 0x00403E lea $1d00(a5),a2 ; lea (a2,d2.w*4),a2 ;
         * 0x004046 move.l a2,d2 ; 0x004048 movea.l (a2),a2 */
        a2 = a5 + 0x1D00u + 4u * (uint16_t)(d2 & 0xFFFFu);
        d2 = a2;
        a2 = rd32(m, a2);
        /* 0x00404A..0x004062: 7 words + the long A1, predecrementing */
        a2 -= 2u; wr16(m, a2, 0x0000u);
        a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0xACu));
        a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x96u));
        a2 -= 2u; wr16(m, a2, (uint16_t)d1);
        a2 -= 2u; wr16(m, a2, (uint16_t)d0);
        a2 -= 2u; wr16(m, a2, 0x0000u);
        a2 -= 2u; wr16(m, a2, 0x0000u);
        a2 -= 4u; wr32(m, a2, a1);
        wr32(m, d2, a2);                           /* 0x004064 move.l a2,(d2.l) */
        *a2io = a2;
    }
    /* 0x004068 jsr $4856 */
    h_4856(m, a4, d0io, d1io);
    (void)d0w;
    *d2io = d2;
    *d3io = d3;
}


/* 0x004512: the "ceiling" overlap probe for the step (D0.w, D1.w); returns
 * D0.w = the hit box gap and A0 = the box. Saves D2/D3, leaks D1. */
static void h_4512(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3], t, a0;

    push_movem(m, r, 0x000Cu);                            /* 0x004512 d2-d3 */
    d2 = set_word(d2, (uint16_t)d0);                      /* 0x004516 */
    d3 = set_word(d3, (uint16_t)d1);                      /* 0x004518 */
    d0 = set_word(d0, rd16(m, a4 + 0x0046u));             /* 0x00451A */
    d1 = set_word(d1, rd16(m, a4 + 0x004Au));             /* 0x00451E */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));     /* 0x004522 subq.w #$1 */
    t = d0; d0 = d1; d1 = t;                              /* 0x004524 exg.l d1,d0 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d2)); /* 0x004526 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d3)); /* 0x004528 */
    d0 = set_word(d0, h_BD8A4(m, r->a[5], (uint16_t)d0, (uint16_t)d1, &a0)); /* 0x00452A */
    d0 = set_word(d0, rd16(m, a0 + 0x0002u));             /* 0x004530 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a0))); /* 0x004534 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x7FFFu)); /* 0x004536 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = rd32(m, r->a[7] + 0u);                      /* 0x00453A movem.l (a7)+,d2-d3 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[0] = a0;
    r->a[7] += 8u;
    r->a[7] += 4u;                                        /* 0x00453E rts */
}

/* 0x004540: the "floor" overlap probe, same shape on the A5+0x990 map. */
static void h_4540(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3], t, a0;

    push_movem(m, r, 0x000Cu);                            /* 0x004540 d2-d3 */
    d2 = set_word(d2, (uint16_t)d0);
    d3 = set_word(d3, (uint16_t)d1);
    d0 = set_word(d0, rd16(m, a4 + 0x0046u));
    d1 = set_word(d1, rd16(m, a4 + 0x004Au));
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));
    t = d0; d0 = d1; d1 = t;                              /* exg.l d1,d0 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d2));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d3));
    d0 = set_word(d0, h_BD9C8(m, r->a[5], (uint16_t)d0, (uint16_t)d1, &a0)); /* 0x004558 */
    d0 = set_word(d0, rd16(m, a0 + 0x0002u));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a0)));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x7FFFu));
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[0] = a0;
    r->a[7] += 8u;
    r->a[7] += 4u;                                        /* 0x00456C rts */
}

/* 0x00456E: column probe at (A4+0x46, A4+0x4A-2 .. A4+0x4A-0x28); the callee
 * hands D0.w and A0 back through the pushed words. */
static void h_456E(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t *d0p,
                   uint32_t *a0p)
{
    uint16_t x = rd16(m, a4 + 0x0046u);                   /* 0x00456E */
    uint16_t y = rd16(m, a4 + 0x004Au);                   /* 0x004572 */

    push_word(m, r, (uint16_t)(y - 2u));                  /* 0x00457E d2 = d1-2 */
    push_word(m, r, (uint16_t)(y - 0x28u));               /* 0x004580 d1 = d1-0x28 */
    push_word(m, r, x);                                   /* 0x004582 */
    push_long(m, r, 0x0000458Au);                         /* 0x004584 jsr $bdb38 */
    Ea_0BDB38(m, r);
    *d0p = set_word(*d0p, rd16(m, r->a[7] + 0u));         /* 0x00458A move.w (a7)+,d0 */
    *a0p = rd32(m, r->a[7] + 2u);                         /* 0x00458C movea.l (a7)+,a0 */
    r->a[7] += 6u;
    r->a[7] += 4u;                                        /* 0x00458E rts */
}

/* 0x004590: the same probe on the mirrored map. */
static void h_4590(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t *d0p,
                   uint32_t *a0p)
{
    uint16_t x = rd16(m, a4 + 0x0046u);
    uint16_t y = rd16(m, a4 + 0x004Au);

    push_word(m, r, (uint16_t)(y - 2u));
    push_word(m, r, (uint16_t)(y - 0x28u));
    push_word(m, r, x);
    push_long(m, r, 0x000045ACu);                         /* 0x0045A6 jsr $bdd0e */
    Ea_0BDD0E(m, r);
    *d0p = set_word(*d0p, rd16(m, r->a[7] + 0u));         /* 0x0045AC */
    *a0p = rd32(m, r->a[7] + 2u);                         /* 0x0045AE */
    r->a[7] += 6u;
    r->a[7] += 4u;                                        /* 0x0045B0 rts */
}

/* 0x004466: refresh the platform's ground state; A4+0xBE gets the surface
 * value, A4+0xC0..+0xC6 the 8-byte box, then both probes widen the box. */
static void h_4466(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    uint32_t d0 = r->d[0], d1 = r->d[1], a0 = r->a[0];

    d0 = set_word(d0, rd16(m, a4 + 0x0046u));             /* 0x004466 */
    d1 = set_word(d1, rd16(m, a4 + 0x004Au));             /* 0x00446A */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0u));     /* 0x00446E addi.w #$0 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 8u));     /* 0x004472 addi.w #$fff8 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x0000447Cu);                         /* 0x004476 jsr $bd9f2 */
    Ea_0BD9F2(m, r);
    d0 = r->d[0];
    a0 = r->a[0];
    wr16(m, a4 + 0x00BEu, (uint16_t)d0);                  /* 0x00447C */
    wr16(m, a4 + 0x00C0u, rd16(m, a0 + 0u));              /* 0x004480 */
    wr16(m, a4 + 0x00C2u, rd16(m, a0 + 2u));              /* 0x004484 */
    wr16(m, a4 + 0x00C4u, rd16(m, a0 + 4u));              /* 0x00448A */
    wr16(m, a4 + 0x00C6u, rd16(m, a0 + 6u));              /* 0x004490 */
    if ((uint16_t)d0 != rd16(m, a4 + 0x004Au)) {          /* 0x004496 beq */
        if ((int16_t)(uint16_t)d0 < (int16_t)rd16(m, a4 + 0x004Au)) {
            wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) - 0x00010000u); /* 0x0044A8 */
        } else {
            wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) + 0x00018000u); /* 0x00449E */
        }
    }
    push_long(m, r, d0);                                  /* 0x0044B0 movem.l d0,-(a7) */
    push_long(m, r, 0x000044B8u);                         /* 0x0044B4 bsr $456e */
    h_456E(m, r, a4, &d0, &a0);
    if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a4 + 0x00C0u)) /* 0x0044B8 ble */
        wr16(m, a4 + 0x00C0u, (uint16_t)d0);              /* 0x0044BE */
    push_long(m, r, 0x000044C6u);                         /* 0x0044C2 bsr $4590 */
    h_4590(m, r, a4, &d0, &a0);
    if ((int16_t)(uint16_t)d0 < (int16_t)rd16(m, a4 + 0x00C2u)) /* 0x0044C6 bge */
        wr16(m, a4 + 0x00C2u, (uint16_t)d0);              /* 0x0044CC */
    d0 = rd32(m, r->a[7] + 0u);                           /* 0x0044D0 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->d[0] = d0;
    r->a[0] = a0;
}

/* 0x0AF456: the walker body the object's dispatch words land in: sector gate
 * (0x49F2) selects the next task body or the ground-contact block, and every
 * exit finishes through the shared 0x3FEA epilogue. */
static int h_AF456(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0, a2 = r->a[2];

    if (rd16(m, a4 + 0x00CCu) != 0u)                      /* 0x0AF456 */
        wr16(m, a4 + 0x00CCu, (uint16_t)(rd16(m, a4 + 0x00CCu) - 1u));
    h_49F2(m, a4, &d0, &d1);                              /* 0x0AF460 jsr $49f2 */
    if ((uint16_t)d0 == 0u)                               /* 0x0AF466 beq */
        goto L_AF498;
    if ((int16_t)(uint16_t)d0 < 0)                        /* 0x0AF468 blt */
        goto L_AF470;
    if ((int16_t)(uint16_t)d1 < 0x20)                     /* 0x0AF46E blt */
        goto L_AF498;

L_AF470:
    /* 0x0AF470 bftst $5e(a4){11:1} ; beq $af480 ; bftst {1:1} ; beq $af498 */
    if (bftst_5e(m, a4, 11) && !bftst_5e(m, a4, 1))
        goto L_AF498;
    wr32(m, a4 + 0x001Cu, 0x000AF880u);                   /* 0x0AF480 */
    a0 = a4 + 0x0034u;                                    /* 0x0AF488 */
    wr32(m, a4 + 0x0020u, a0);                            /* 0x0AF48C */
    wr16(m, a4 + 0x0044u, 0u);                            /* 0x0AF490 */
    goto L_AF51C;

L_AF498:
    if ((int16_t)rd16(m, a4 + 0x0056u) < 0)               /* 0x0AF498 blt */
        goto L_AF51C;
    a0 = rd32(m, a4 + 0x0004u);                           /* 0x0AF4A0 */
    if (rd16(m, a0 + 0x0010u) == 0u)                      /* 0x0AF4A4 beq */
        goto L_AF51C;

    /* 0x0AF4AC: the pad is pressed -- run the ground-contact hand-off. */
    return -1;   /* 0x004A50 / 0x004CB0 hand-off not translated yet */

L_AF51C:
    /* 0x0AF51C jmp $3fea: bsr $3ff4 ; bra $3fb6 */
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->a[2] = a2;
    h_3FF4(m, a4, &d0, &d1, &d2, &d3, &a2);               /* 0x003FEA */
    wr32(m, a4 + 0x0000u, 0x00003FBEu);                   /* 0x003FB6 */
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->a[0] = rd32(m, a4 + 0x0004u);                      /* 0x004856's A0 */
    r->a[1] = rd32(m, a4 + 0x0008u);                      /* 0x004012's A1 */
    r->a[2] = a2;
    r->a[6] = 0x00003FBEu;                                /* 0x003FB6 lea $3fbe(pc),a6 */
    return 0;
}

int Ea_0AF266(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], sp = r->a[7];
    uint32_t d0, d1, d2, d7, a0;

    d0 = r->d[0];
    d1 = r->d[1];
    d2 = r->d[2];
    d7 = set_word(r->d[7], 0x0018u);                      /* 0x0AF266 move.w #$18,d7 */
    a0 = r->a[0];

    h_4466(m, r, a4);                                     /* 0x0AF27A jsr $4466 */
    d0 = 0u;                                              /* 0x0AF27E moveq #0,d0 */
    d1 = 0u;                                              /* 0x0AF280 moveq #0,d1 */
    d2 = rd32(m, a4 + 0x0064u);                           /* 0x0AF282 move.l $64(a4),d2 */
    wr32(m, a4 + 0x0064u, rd32(m, a4 + 0x0064u) - 0x1800u); /* 0x0AF286 subi.l */
    if ((int32_t)rd32(m, a4 + 0x0064u) < 0)               /* 0x0AF28E bge */
        wr32(m, a4 + 0x0064u, 0u);                        /* 0x0AF290 clr.l */
    if ((rd8(m, a4 + 0x0063u) & 1u) != 0u) {              /* 0x0AF294 btst.b #0 */
        d2 = (uint32_t)(-(int32_t)d2);                    /* 0x0AF29C neg.l d2 */
        wr32(m, a4 + 0x0046u, rd32(m, a4 + 0x0046u) + d2); /* 0x0AF29E add.l */
        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
        push_long(m, r, 0x000AF2A6u);                     /* 0x0AF2A2 jsr $4512 */
        h_4512(m, r, a4);
        d0 = r->d[0];
    } else {
        wr32(m, a4 + 0x0046u, rd32(m, a4 + 0x0046u) + d2); /* 0x0AF2A8 add.l */
        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
        push_long(m, r, 0x000AF2B0u);                     /* 0x0AF2AC jsr $4540 */
        h_4540(m, r, a4);
        d0 = r->d[0];
    }

    if ((int16_t)(uint16_t)d0 >= 8) {                     /* 0x0AF2B0 cmpi.w #$8 ; blt */
        d0 = set_word(d0, rd16(m, a4 + 0x0046u));         /* 0x0AF2B6 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0052u))); /* 0x0AF2BA */
        if ((rd8(m, a4 + 0x0063u) & 1u) != 0u) {          /* 0x0AF2BE btst.b #0 */
            if ((int16_t)rd16(m, a4 + 0x00C4u) < 0) {     /* 0x0AF2C6 bge */
                d7 = set_word(d7, (uint16_t)(-(int16_t)(uint16_t)d7)); /* 0x0AF2CC neg.w */
                d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d7)); /* 0x0AF2CE */
                d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x00C0u))); /* 0x0AF2D0 */
                if ((int16_t)(uint16_t)d0 < 0) {          /* 0x0AF2D4 bge */
                    d0 = set_word(d0, (uint16_t)(-(int16_t)(uint16_t)d0)); /* 0x0AF2D6 neg.w */
                    wr16(m, a4 + 0x0046u,                /* 0x0AF2D8 */
                         (uint16_t)(rd16(m, a4 + 0x0046u) + (uint16_t)d0));
                }
            }
        } else {
            if ((int16_t)rd16(m, a4 + 0x00C6u) < 0) {     /* 0x0AF2DE bge */
                d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d7)); /* 0x0AF2E4 */
                d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x00C2u))); /* 0x0AF2E6 */
                if ((int16_t)(uint16_t)d0 > 0)            /* 0x0AF2EA ble */
                    wr16(m, a4 + 0x0046u,                /* 0x0AF2EC */
                         (uint16_t)(rd16(m, a4 + 0x0046u) - (uint16_t)d0));
            }
        }
    }

    /* 0x0AF2F0 jmp $3fde: jmp ([$14,a4]) -> 0x3fe4: jmp ([$18,a4]) */
    r->d[0] = d0;
    r->d[7] = d7;
    r->a[0] = a0;
    {
        uint32_t t = rd32(m, a4 + 0x0014u);
        if (t == 0x00003FE4u) {
            uint32_t t2 = rd32(m, a4 + 0x0018u);
            if (t2 == 0x000AF456u) {
                int rc = h_AF456(m, r, a4);
                r->a[7] = sp + 4u;
                return rc;
            }
        }
    }
    r->a[7] = sp + 4u;
    return -1;
}
