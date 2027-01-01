/* ROM 0x0AA012: draw phase-specific HUD overlays (READY/stage banners,
 * clear/continue/countdown/ranking-bonus messages) based on 0x41F772. */
#include "pb_auto.h"

/* Local helper for tail at 0x0AA980..0x0AAB30 (counted in Pb_0A9F80). */
static int tail_0AA980(const f3mem_t *m, f3regs_t *r)
{
    int rc;
    int do_bonus = 0;

    if (rd16(m, 0x0041F76Eu) == 2u) {
        do_bonus = 1;
    } else if (rd16(m, 0x0041F76Cu) == 2u) {
        do_bonus = 0;
    } else if (rd16(m, 0x0041F76Cu) != 3u) {
        do_bonus = 1;
    } else if (rd8(m, 0x0041F85Eu) == 1u) {
        do_bonus = ((rd8(m, 0x0041F83Cu) & 0x10u) != 0u);
    } else {
        do_bonus = ((rd8(m, 0x0041F83Du) & 0x10u) != 0u);
    }

    if (do_bonus) {
        r->d[1] = set_word(r->d[1], 0x006Cu);
        r->d[2] = set_word(r->d[2], 0x0050u);
        r->a[1] = 0x000AAB34u;
        push_long(m, r, 0x000AA9DAu);
        if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;

        r->d[0] = set_word(r->d[0], 0x0074u);
        r->d[1] = set_word(r->d[1], 0x0060u);
        r->d[2] = set_word(r->d[2], 0x0126u);
        r->a[2] = 0x0041F6C4u;
        push_long(m, r, 0x000AA9F0u);
        push_long(m, r, 0x000AB2CEu);
        if ((rc = Pb_0AB2D2(m, r)) < 0) return rc;
        if ((rc = Pb_0AB596(m, r)) < 0) return rc;

        r->d[1] = set_word(r->d[1], 0x00C4u);
        r->d[2] = set_word(r->d[2], 0x0060u);
        r->a[1] = 0x000AAB52u;
        push_long(m, r, 0x000AAA02u);
        if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;
    }

    r->d[1] = set_word(r->d[1], 0x0064u);
    r->d[2] = set_word(r->d[2], 0x0080u);
    r->a[1] = 0x000AAB42u;
    push_long(m, r, 0x000AAA14u);
    if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;

    {
        uint32_t d1 = rd32(m, 0x0041F6C0u);
        uint32_t a1 = 0x0041F6BCu;
        r->d[1] = d1;
        r->a[1] = a1;
        wr32(m, a1, 0u);

        if (d1 < 0x3Cu) {
            wr32(m, a1, 1u);
        } else {
            uint32_t d2 = 0u;
            while (d1 >= 0x3Cu) {
                d1 -= 0x3Cu;
                d2 += 1u;
            }
            if (d1 != 0u) {
                d2 += 1u;
            }
            r->d[1] = d1;
            r->d[2] = d2;

            if (d2 >= 0x05F5E0FFu) {
                wr32(m, a1, 0x99999999u);
            } else {
                static const uint32_t p10[7] = {
                    10000000u, 1000000u, 100000u, 10000u, 1000u, 100u, 10u
                };
                for (int i = 0; i < 7; i++) {
                    uint32_t off = (uint32_t)(i >> 1);
                    uint8_t step = (i & 1) ? 0x01u : 0x10u;
                    while (d2 >= p10[i]) {
                        d2 -= p10[i];
                        wr8(m, a1 + off, (uint8_t)(rd8(m, a1 + off) + step));
                    }
                }
                wr8(m, a1 + 3u, (uint8_t)(rd8(m, a1 + 3u) + (uint8_t)(d2 & 0xFFu)));
                r->d[2] = d2;
            }
        }
    }

    r->d[0] = set_word(r->d[0], 0x0064u);
    r->d[1] = set_word(r->d[1], 0x0090u);
    r->d[2] = set_word(r->d[2], 0x0126u);
    r->a[2] = 0x0041F6BCu;
    push_long(m, r, 0x000AAB18u);
    if ((rc = Pb_0AB2D2(m, r)) < 0) return rc;

    push_long(m, r, 0x000AAB1Eu);
    if ((rc = Pb_0A6B66(m, r)) < 0) return rc;

    r->d[1] = set_word(r->d[1], 0x00ACu);
    r->d[2] = set_word(r->d[2], 0x0090u);
    r->a[1] = 0x000AAB56u;
    push_long(m, r, 0x000AAB30u);
    if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;
    return 0;
}

int Pb_0AA012(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w76c = rd16(m, 0x41F76Cu);
    uint16_t w772 = rd16(m, 0x41F772u);
    int rc;

    switch (r->pc) {
    case 0x000AA13Cu:
        goto L_0AA13C;
    default:
        break;
    }

    r->a[7] -= 20u;                                 /* 0x0AA012 movem.l a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    if (w76c != 1u) {                               /* 0x0AA016 0x0AA01E */
        if (w772 == 8u) {                           /* 0x0AA020 0x0AA028 */
            uint16_t w774 = rd16(m, 0x41F774u);     /* 0x0AA02A */
            if (w774 != 0u) {                       /* 0x0AA030 */
                if (w774 >= 2u) {                   /* 0x0AA032 0x0AA03A cmpi.w #$2,$41f774.l ; bcc.b $aa00c */
                    goto L_0AA00C;
                }
                if ((rc = Pb_0AA93E(m, r)) < 0) return rc; /* 0x0AA03C bra.w $aa93e */
                goto L_0AA00C;
            }
        }
    }

    if (w772 == 0x21u) {                            /* 0x0AA040..0x0AA048 cmpi.w #$21,$41f772.l ; beq.w $aa0a0 */
        push_word(m, r, 0x0000u);                   /* 0x0AA0A0 move.w #$0,-(a7) */
        push_word(m, r, 0x0199u);                   /* 0x0AA0A4 move.w #$199,-(a7) */
        push_word(m, r, 0x0028u);                   /* 0x0AA0A8 move.w #$28,-(a7) */
        push_word(m, r, 0x0060u);                   /* 0x0AA0AC move.w #$60,-(a7) */
        push_word(m, r, 0x0000u);                   /* 0x0AA0B0 move.w #$0,-(a7) */
        push_long(m, r, 0x00023708u);               /* 0x0AA0B4 move.l #$23708,-(a7) */
        push_long(m, r, 0x000AA0C0u);               /* 0x0AA0BA jsr $2a70.l */
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 14u;                             /* 0x0AA0C0 lea.l $e(a7),a7 */

        r->a[1] = 0x000AA0ECu;                      /* 0x0AA0C4 lea.l $aa0ec.l,a1 */
        r->d[1] = set_word(r->d[1], 0x0080u);       /* 0x0AA0CA move.w #$80,d1 */
        r->d[2] = set_word(r->d[2], 0x0040u);       /* 0x0AA0CE move.w #$40,d2 */
        push_long(m, r, 0x000AA0D6u);               /* 0x0AA0D2 bsr.w $a9daa */
        if ((rc = Pb_0A9DAA(m, r)) < 0) return rc;

        r->a[1] = 0x000AA0F4u;                      /* 0x0AA0D6 lea.l $aa0f4.l,a1 */
        r->d[1] = set_word(r->d[1], 0x0008u);       /* 0x0AA0DC move.w #$8,d1 */
        r->d[2] = set_word(r->d[2], 0x0070u);       /* 0x0AA0E0 move.w #$70,d2 */
        push_long(m, r, 0x000AA0E8u);               /* 0x0AA0E4 bsr.w $a9daa */
        if ((rc = Pb_0A9DAA(m, r)) < 0) return rc;
        /* DATA 0x0AA0EC-0x0AA107: strings "GOOD\0" (+ 0xFFFFFF) and "TRY THE NEXT LEVEL.\0" read via Pb_0A9DAA at 0x0AA0C4 and 0x0AA0D6. */
        goto L_0AA00C;                              /* 0x0AA0E8 bra.w $aa00c */
    }

    if (w772 == 0x1Eu) {                            /* 0x0AA04C..0x0AA054 cmpi.w #$1e,$41f772.l ; beq.w $aad6c */
        if ((rc = Pb_0AAD6C(m, r)) < 0) return rc;
        goto L_0AA00C;
    }

    if (w772 == 1u) {                               /* 0x0AA058..0x0AA060 beq $aabd4 */
        uint16_t d0w = 5u;
        uint16_t d1w = 0u;
        uint8_t d0b;

        r->a[0] = 0x0041CDF0u;                      /* 0x0AABD4 lea $41cdf0,a0 */
        r->d[0] = set_word(r->d[0], d0w);           /* 0x0AABDA */
        r->d[1] = set_word(r->d[1], d1w);           /* 0x0AABDE */

        for (;;) {
            r->a[7] -= 8u;                          /* 0x0AABE0 movem.l d0-d1,-(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);

            if (d1w == 0u) {                        /* 0x0AABE4..0x0AABE6 */
                uint32_t ptr = rd32(m, r->a[0] + 8u); /* 0x0AABE8 */
                if (ptr != 0u) {                    /* 0x0AABEC */
                    r->a[1] = ptr;                  /* 0x0AABEE */
                    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 2u)); /* 0x0AABF2 */
                    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 4u)); /* 0x0AABF6 */
                    r->d[2] = set_word(r->d[2], rd16(m, r->a[0] + 6u)); /* 0x0AABFA */
                    push_word(m, r, 0x0000u);       /* 0x0AABFE */
                    push_word(m, r, (uint16_t)(r->d[2] & 0xFFFFu)); /* 0x0AAC02 */
                    push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu)); /* 0x0AAC04 */
                    push_word(m, r, (uint16_t)(r->d[0] & 0xFFFFu)); /* 0x0AAC06 */
                    push_word(m, r, 0x0000u);       /* 0x0AAC08 */
                    push_long(m, r, r->a[1]);       /* 0x0AAC0C */
                    push_long(m, r, 0x0AAC14u);     /* 0x0AAC0E jsr $2a70 */
                    if ((rc = Pb_002A70(m, r)) < 0) return rc;
                    r->a[7] += 14u;                 /* 0x0AAC14 lea $e(a7),a7 */
                }
            } else {                                /* 0x0AAC1A */
                r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 2u)); /* 0x0AAC1A */
                r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 4u)); /* 0x0AAC1E */
                r->d[2] = set_word(r->d[2], rd16(m, r->a[0] + 6u)); /* 0x0AAC22 */
                r->a[7] -= 12u;                     /* 0x0AAC26 movem.l d0-d2,-(a7) */
                wr32(m, r->a[7] + 0u, r->d[0]);
                wr32(m, r->a[7] + 4u, r->d[1]);
                wr32(m, r->a[7] + 8u, r->d[2]);
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0]); /* 0x0AAC2A */
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u; /* 0x0AAC2C */
                push_long(m, r, 0x0AAC34u);         /* 0x0AAC30 bsr.w $a9326 */
                if ((rc = Pb_0A9326(m, r)) < 0) return rc;
                r->d[0] = rd32(m, r->a[7] + 0u);    /* 0x0AAC34 movem.l (a7)+,d0-d2 */
                r->d[1] = rd32(m, r->a[7] + 4u);
                r->d[2] = rd32(m, r->a[7] + 8u);
                r->a[7] += 12u;

                push_word(m, r, 0x0000u);           /* 0x0AAC38 */
                push_word(m, r, (uint16_t)(r->d[2] & 0xFFFFu)); /* 0x0AAC3C */
                push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu)); /* 0x0AAC3E */
                push_word(m, r, (uint16_t)(r->d[0] & 0xFFFFu)); /* 0x0AAC40 */
                push_word(m, r, 0x0000u);           /* 0x0AAC42 */
                push_long(m, r, r->a[1]);           /* 0x0AAC46 */
                push_long(m, r, 0x0AAC4Eu);         /* 0x0AAC48 jsr $2a70 */
                if ((rc = Pb_002A70(m, r)) < 0) return rc;
                r->a[7] += 14u;                     /* 0x0AAC4E lea $e(a7),a7 */
            }

            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0AAC52 movem.l (a7)+,d0-d1 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            d1w = (uint16_t)((r->d[1] & 0xFFFFu) + 1u); /* 0x0AAC56 */
            r->d[1] = set_word(r->d[1], d1w);
            r->a[0] += 0x10u;                       /* 0x0AAC5A */
            if (d0w == 0u) {                        /* 0x0AAC60 dbra d0,$aabe0 */
                d0w = 0xFFFFu;
                r->d[0] = set_word(r->d[0], d0w);
                break;
            }
            d0w--;
            r->d[0] = set_word(r->d[0], d0w);
        }

        d0b = (uint8_t)(rd8(m, 0x41F877u) & 0xFCu); /* 0x0AAC64..0x0AAC6A */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b != 0u) {                            /* 0x0AAC6E */
            uint32_t cnt = (uint32_t)rd8(m, 0x41F878u); /* 0x0AAC70..0x0AAC72 moveq #$0,d0 ; move.b $41f878.l,d0 */
            r->d[0] = cnt;
            if (cnt != 0u) {                        /* 0x0AAC78 beq.b $aacae */
                uint16_t idx = (uint16_t)(cnt - 1u); /* 0x0AAC7A subi.w #$1,d0 */
                r->d[0] = set_word(r->d[0], idx);
                push_long(m, r, r->d[0]);           /* 0x0AAC7E movem.l d0,-(a7) */
                r->d[1] = set_word(r->d[1], rd16(m, 0x000AACB2u)); /* 0x0AAC82..0x0AAC88 lea $aacb2.l,a1 ; move.w (a1)+,d1 */
                r->d[2] = set_word(r->d[2], rd16(m, 0x000AACB4u)); /* 0x0AAC8A move.w (a1)+,d2 */
                r->a[1] = 0x000AACB6u;
                push_long(m, r, 0x000AAC90u);       /* 0x0AAC8C bsr.w $a9bf8 */
                if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;
                r->d[0] = rd32(m, r->a[7]);         /* 0x0AAC90 movem.l (a7)+,d0 */
                r->a[7] += 4u;

                r->a[0] = 0x000AACC0u;              /* 0x0AAC94 lea $aacc0.l,a0 */
                idx = (uint16_t)r->d[0];
                r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)idx * 2u)); /* 0x0AAC9A move.w (a0,d0.w*2),d1 */
                r->d[2] = set_word(r->d[2], 0x0098u); /* 0x0AAC9E move.w #$98,d2 */
                r->a[1] = 0x0041F550u;              /* 0x0AACA2 lea $41f550.l,a1 */
                r->d[3] = set_word(r->d[3], idx);   /* 0x0AACA8 move.w d0,d3 */
                push_long(m, r, 0x000AACAEu);       /* 0x0AACAA bsr.w $a9cd8 */
                if ((rc = Pb_0A9CD8(m, r)) < 0) return rc;
            }
        }
        goto L_0AA00C;                              /* 0x0AACAE bra.w $aa00c */
    }

    if (w772 == 0x0Cu) {                            /* 0x0AA064..0x0AA06C cmpi.w #$c,$41f772.l ; beq.w $aa910 */
        return Pb_0AA8E8(m, r);
    }

    if (w772 == 0x0Au) {                            /* 0x0AA070..0x0AA078 cmpi.w #$a,$41f772.l ; beq.w $aa108 */
        uint16_t d0w, d1w, d2w, d3w;

        if (w76c == 3u) {                           /* 0x0AA108..0x0AA110 cmpi.w #$3,$41f76c.l ; bne.b $aa124 */
            wr16(m, 0x0040AF9Cu, 0x0018u);          /* 0x0AA112 move.w #$18,$40af9c.l */
            push_long(m, r, 0x000AA120u);           /* 0x0AA11A jsr $8d282.l */
            if ((rc = Pb_08D282(m, r)) < 0) return rc;
            goto L_0AA00C;                          /* 0x0AA120 bra.w $aa00c */
        }

        wr16(m, 0x0040AF9Cu, 0x0028u);              /* 0x0AA124 move.w #$28,$40af9c.l */
        push_long(m, r, 0x000AA132u);               /* 0x0AA12C jsr $8d282.l */
        if ((rc = Pb_08D282(m, r)) < 0) return rc;

        if (rd16(m, 0x001FFFFEu) == 2u) {           /* 0x0AA132..0x0AA13A cmpi.w #$2,$1ffffe.l ; bne.b $aa150 */
L_0AA13C:
            /* Game never reaches here naturally (ROM 0x1FFFFE == 3); validated via PC=0x0AA13C..0x0AA1A0. */
            r->d[2] = set_word(r->d[2], 0x0070u);   /* 0x0AA13C */
            r->d[1] = set_word(r->d[1], 0x0090u);   /* 0x0AA140 */
            r->a[1] = 0x000AA38Au;                  /* 0x0AA144 */
            push_long(m, r, 0x000AA14Eu);           /* 0x0AA14A */
            if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;
            if (r->pc == 0x000AA13Cu) {             /* 0x0AA14E bra.b $aa1a0 */
                r->pc = 0x000AA1A0u;
                return 0;
            }
        } else {
            d0w = 0u;                               /* 0x0AA150 clr.w d0 */
            d1w = 0x0060u;                          /* 0x0AA152 move.w #$60,d1 */
            d2w = 0x0068u;                          /* 0x0AA156 move.w #$68,d2 */
            d3w = 0x0130u;                          /* 0x0AA15A move.w #$130,d3 */
            r->d[0] = set_word(r->d[0], d0w);
            r->d[1] = set_word(r->d[1], d1w);
            r->d[2] = set_word(r->d[2], d2w);
            r->d[3] = set_word(r->d[3], d3w);

            for (;;) {                              /* 0x0AA15E..0x0AA19E */
                r->a[7] -= 16u;                     /* 0x0AA15E movem.l d0-d3,-(a7) */
                wr32(m, r->a[7] + 0u, r->d[0]);
                wr32(m, r->a[7] + 4u, r->d[1]);
                wr32(m, r->a[7] + 8u, r->d[2]);
                wr32(m, r->a[7] + 12u, r->d[3]);

                r->a[1] = 0x000AA62Au;              /* 0x0AA162 lea.l $aa62a.l,a1 */
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0AA168 */
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u; /* 0x0AA16C move.b #$2,d1 */
                push_long(m, r, 0x000AA174u);       /* 0x0AA170 bsr.w $a9326 */
                if ((rc = Pb_0A9326(m, r)) < 0) return rc;

                r->d[0] = rd32(m, r->a[7] + 0u);    /* 0x0AA174 movem.l (a7)+,d0-d3 */
                r->d[1] = rd32(m, r->a[7] + 4u);
                r->d[2] = rd32(m, r->a[7] + 8u);
                r->d[3] = rd32(m, r->a[7] + 12u);
                r->a[7] += 16u;

                push_word(m, r, 0x0000u);           /* 0x0AA178 */
                push_word(m, r, d3w);               /* 0x0AA17C */
                push_word(m, r, d2w);               /* 0x0AA17E */
                push_word(m, r, d1w);               /* 0x0AA180 */
                push_word(m, r, 0x0000u);           /* 0x0AA182 */
                push_long(m, r, r->a[1]);           /* 0x0AA186 */
                push_long(m, r, 0x000AA18Eu);       /* 0x0AA188 jsr $2a70.l */
                if ((rc = Pb_002A70(m, r)) < 0) return rc;
                r->a[7] += 14u;                     /* 0x0AA18E lea.l $e(a7),a7 */

                d1w = (uint16_t)(d1w + 0x10u);      /* 0x0AA192 addi.w #$10,d1 */
                d0w = (uint16_t)(d0w + 1u);         /* 0x0AA196 addi.w #$1,d0 */
                r->d[1] = set_word(r->d[1], d1w);
                r->d[0] = set_word(r->d[0], d0w);
                if (d0w >= 8u) {                    /* 0x0AA19A..0x0AA19E cmpi.w #$8,d0 ; bcs.b $aa15e */
                    break;
                }
            }
        }

        d1w = 0x0090u;                              /* 0x0AA1A0 move.w #$90,d1 */
        d2w = 0x0090u;                              /* 0x0AA1A4 move.w #$90,d2 */
        d3w = 0x0124u;                              /* 0x0AA1A8 move.w #$124,d3 */
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], d3w);
        r->a[7] -= 12u;                             /* 0x0AA1AC movem.l d1-d3,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[1]);
        wr32(m, r->a[7] + 4u, r->d[2]);
        wr32(m, r->a[7] + 8u, r->d[3]);
        {
            int16_t cnt = (int8_t)rd8(m, 0x0041F85Bu); /* 0x0AA1B0..0x0AA1B6 move.b $41f85b.l,d0 ; ext.w d0 */
            r->a[1] = 0x000AA634u;                  /* 0x0AA1B8 lea.l $aa634.l,a1 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[1] + (uint32_t)(int32_t)cnt); /* 0x0AA1BE */
        }
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 3u;     /* 0x0AA1C2 move.b #$3,d1 */
        push_long(m, r, 0x000AA1CAu);               /* 0x0AA1C6 bsr.w $a9326 */
        if ((rc = Pb_0A9326(m, r)) < 0) return rc;
        r->d[1] = rd32(m, r->a[7] + 0u);            /* 0x0AA1CA movem.l (a7)+,d1-d3 */
        r->d[2] = rd32(m, r->a[7] + 4u);
        r->d[3] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;

        push_word(m, r, 0x0000u);                   /* 0x0AA1CE */
        push_word(m, r, d3w);                       /* 0x0AA1D2 */
        push_word(m, r, d2w);                       /* 0x0AA1D4 */
        push_word(m, r, d1w);                       /* 0x0AA1D6 */
        push_word(m, r, 0x0000u);                   /* 0x0AA1D8 */
        push_long(m, r, r->a[1]);                   /* 0x0AA1DC */
        push_long(m, r, 0x000AA1E4u);               /* 0x0AA1DE jsr $2a70.l */
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 14u;                             /* 0x0AA1E4 lea.l $e(a7),a7 */
        goto L_0AA00C;                              /* 0x0AA1E8 bra.w $aa00c */
    }

    if (w772 == 5u) {                               /* 0x0AA07C..0x0AA084 cmpi.w #$5,$41f772.l ; beq.w $aa980 */
        if ((rc = tail_0AA980(m, r)) < 0) return rc;
        goto L_0AA00C;
    }

    if (w772 == 4u) {                               /* 0x0AA088..0x0AA090 cmpi.w #$4,$41f772.l ; bne.b $aa09c */
        if (rd16(m, 0x41F774u) != 0u) {             /* 0x0AA092..0x0AA098 tst.w $41f774.l ; bne.w $aa93e */
            if ((rc = Pb_0AA93E(m, r)) < 0) return rc;
            goto L_0AA00C;
        }
    }
    goto L_0AA00C;                                  /* 0x0AA09C bra.w $aa00c */

L_0AA00C:
    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0AA00C movem.l (a7)+,a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                  /* 0x0AA010 rts */
    return 0;
}
