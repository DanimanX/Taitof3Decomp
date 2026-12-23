/* ROM 0x0023CC: debug display: a gauge of the free time of the frame (if A5-0x1E32 is set) and the state of the 48 tasks at 0x408162
 * (if 0x40E1CF is set). Nothing known calls it. Entries: 0x0023CC, 0x0023F2 (68020 cache on: not used by the game) */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

static inline uint32_t set_byte(uint32_t reg, uint32_t b) { return (reg & 0xFFFFFF00u) | (b & 0xFFu); }

/* ROM 0x0022B2: print the string after the jsr as words, backwards from A0, and return after it. */
static void print_inline(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = rd32(m, r->a[7]);
    do {
        r->d[6] = set_byte(r->d[6], rd8(m, r->a[1]));
        r->a[1] += 1u;
        if ((r->d[6] & 0xFFu) != 0u) {
            r->a[0] -= 2u;
            wr16(m, r->a[0], (uint16_t)r->d[6]);
        }
    } while ((r->d[6] & 0xFFu) != 0u);
    r->a[1] = (r->a[1] + 1u) & ~1u;
    wr32(m, r->a[7], r->a[1]);
    r->a[7] += 4u;
}

/* ROM 0x0022F8: print D0.b as 3 decimal digits with the attribute of D6, backwards from A0 (blank for leading zeros). */
static void print_dec3(const f3mem_t *m, f3regs_t *r)
{
    uint32_t v = r->d[0] & 0xFFu, d6 = r->d[6], div;                 /* 0x0022FC move.l d0, d4 ; 0x0022FE andi.l #$ff, d4 */
    uint8_t blank = 0x20u;                                           /* 0x002304 move.w #$20, d5 ; 0x002308 bra.b $232c */

    push_long(m, r, r->d[7]);                                        /* 0x0022F8 movem.l d4-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    for (div = 100u; ; div /= 10u) {                                 /* 0x00232C moveq #$64, d7 ; 0x002330 moveq #$a, d7 */
        uint32_t q = v / div;
        push_long(m, r, div == 100u ? 0x002330u : div == 10u ? 0x002334u : 0x002336u);
        r->a[7] += 4u;
        if (q != 0u || div == 1u) {                                  /* 0x00233E bne.b $2344 */
            blank = 0x30u;                                           /* 0x002344 move.w #$30, d5 */
            d6 = set_word(d6, (uint16_t)(set_byte(d6, q) + blank));  /* 0x002348 move.b d4, d6 ; 0x00234A add.w d5, d6 */
        } else {
            d6 = set_byte(d6, blank);                                /* 0x002340 move.b d5, d6 */
        }
        r->a[0] -= 2u;                                               /* 0x00234C move.w d6, -(a0) */
        wr16(m, r->a[0], (uint16_t)d6);
        v %= div;                                                    /* 0x00234E swap d4 ; 0x002350 ext.l d4 */
        if (div == 1u) break;
    }
    r->a[7] += 16u;                                                  /* 0x002336 movem.l (a7)+, d4-d7 */
    r->a[7] += 4u;                                                   /* 0x00233A rts */
}

int Kk_0023CC(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x0023F2u) goto L_0023F2;
    if (rd8(m, r->a[5] - 0x1E32u) == 0u) goto L_002434;              /* 0x0023CC tst.b -$1e32(a5) ; 0x0023D0 beq.b $2434 */
    r->d[0] = 0u;                                                    /* 0x0023D2 movec cacr, d0 (0x0000F8 clears it and nothing else writes it) ;
                                                                      * 0x0023D6 andi.w #$1, d0 ; 0x0023DA bne.b $23f2 */
    r->d[0] = 0x1622u - rd32(m, r->a[5] - 0x7F00u);                  /* 0x0023DC move.l #$1622, d0 ; 0x0023E2 sub.l -$7f00(a5), d0 */
    if (rd32(m, r->a[5] - 0x7F00u) > 0x1622u) goto L_002434;         /* 0x0023E6 bcs.b $2434 */
    r->d[0] = (uint16_t)r->d[0] * 100u;                              /* 0x0023E8 mulu.w #$64, d0 */
    r->d[0] = ((r->d[0] % 0x1622u) << 16) | (r->d[0] / 0x1622u);     /* 0x0023EC divu.w #$1622, d0 */
    goto L_002406;                                                   /* 0x0023F0 bra.b $2406 */
L_0023F2:
    r->d[0] = 0x1CE7u - rd32(m, r->a[5] - 0x7F00u);                  /* 0x0023F2 move.l #$1ce7, d0 ; 0x0023F8 sub.l -$7f00(a5), d0 */
    if (rd32(m, r->a[5] - 0x7F00u) > 0x1CE7u) goto L_002434;         /* 0x0023FC bcs.b $2434 */
    r->d[0] = (uint16_t)r->d[0] * 100u;                              /* 0x0023FE mulu.w #$64, d0 */
    r->d[0] = ((r->d[0] % 0x1CE7u) << 16) | (r->d[0] / 0x1CE7u);     /* 0x002402 divu.w #$1ce7, d0 */
L_002406:
    r->a[0] = 0x61CC20u;                                             /* 0x002406 lea.l $61cc20.l, a0 */
    r->d[6] = set_word(r->d[6], 0x8300u);                            /* 0x00240C move.w #$8300, d6 */
    push_long(m, r, 0x002416u);                                      /* 0x002410 jsr $22b2.l */
    print_inline(m, r);
    /* DATA 0x002416-0x002423: inline string of the jsr at 0x002410 (scale tiles 0x10-0x12, ends in 0) */
    r->a[0] = 0x61CBA0u;                                             /* 0x002424 lea.l $61cba0.l, a0 */
    r->d[6] = set_word(r->d[6], 0x8700u);                            /* 0x00242A move.w #$8700, d6 */
    r->d[1] = 0xCu;                                                  /* 0x00242E moveq #$c, d1 */
    push_long(m, r, 0x002434u);                                      /* 0x002430 jsr $24b8(pc) */
    if (Kk_0024B8(m, r) < 0) return -1;
L_002434:
    if (rd8(m, 0x40E1CFu) == 0u) goto L_0024B6;                      /* 0x002434 nop ; 0x002436 tst.b $40e1cf.l ; 0x00243C beq.b $24b6 */
    r->a[0] = 0x61C842u;                                             /* 0x00243E lea.l $61c842.l, a0 */
    r->a[6] = 0x408162u;                                             /* 0x002444 lea.l $408162.l, a6 */
    r->d[2] = set_word(r->d[2], 0x2Fu);                              /* 0x00244A move.w #$2f, d2 */
    r->d[3] = set_word(r->d[3], 9u);                                 /* 0x00244E move.w #$9, d3 */
    do {
        push_long(m, r, r->a[0]);                                    /* 0x002452 move.l a0, -(a7) */
        if (rd16(m, r->a[6]) == 0u) {                                /* 0x002454 tst.w (a6) ; 0x002456 beq.b $248e */
            r->d[6] = set_word(r->d[6], 0x8300u);                    /* 0x00248E move.w #$8300, d6 */
            push_long(m, r, 0x002496u);                              /* 0x002492 jsr $22b2.w */
            print_inline(m, r);
            /* DATA 0x002496-0x00249B: "----", inline string of the jsr at 0x002492 */
        } else {
            if ((int16_t)rd16(m, r->a[6]) < 0) {                     /* 0x002458 bpl.b $2462 */
                push_long(m, r, 0x00245Eu);                          /* 0x00245A jsr $22b2.w ; 0x002460 bra.b $246c */
                print_inline(m, r);
                /* DATA 0x00245E-0x00245F: " ", inline string of the jsr at 0x00245A */
            } else {
                r->d[6] = set_word(r->d[6], 0x8500u);                /* 0x002462 move.w #$8500, d6 */
                push_long(m, r, 0x00246Au);                          /* 0x002466 jsr $22b2.w */
                print_inline(m, r);
                /* DATA 0x00246A-0x00246B: "W", inline string of the jsr at 0x002466 */
            }
            r->d[6] = set_word(r->d[6], 0x8700u);                    /* 0x00246C move.w #$8700, d6 */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 6u));      /* 0x002470 move.w $6(a6), d0 */
            push_long(m, r, 0x00247Au);                              /* 0x002474 jsr $22f8.l */
            print_dec3(m, r);
            if (rd32(m, r->a[6] + 8u) != 0u) {                       /* 0x00247A tst.l $8(a6) ; 0x00247E beq.b $249c */
                r->d[6] = set_word(r->d[6], 0x8545u);                /* 0x002480 move.w #$8500, d6 ; 0x002484 move.b #$45, d6 */
                wr16(m, r->a[0] + 4u, (uint16_t)r->d[6]);            /* 0x002488 move.w d6, $4(a0) ; 0x00248C bra.b $249c */
            }
        }
        r->a[0] = rd32(m, r->a[7]);                                  /* 0x00249C movea.l (a7)+, a0 */
        r->a[7] += 4u;
        r->a[0] -= 0x80u;                                            /* 0x00249E lea.l -$80(a0), a0 */
        r->a[6] += 0x200u;                                           /* 0x0024A2 lea.l $200(a6), a6 */
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));       /* 0x0024A6 dbra d3, $24b2 */
        if ((uint16_t)r->d[3] == 0xFFFFu) {
            r->a[0] += 0x4F6u;                                       /* 0x0024AA lea.l $4f6(a0), a0 */
            r->d[3] = set_word(r->d[3], 9u);                         /* 0x0024AE move.w #$9, d3 */
        }
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));       /* 0x0024B2 dbra d2, $2452 */
    } while ((uint16_t)r->d[2] != 0xFFFFu);
L_0024B6:
    return rts(m, r);                                                /* 0x0024B6 rts */
}
