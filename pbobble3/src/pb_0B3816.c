/* ROM 0x0B3816: walk grid A4 perimeter from row D2/slot A1 and trace reachable boundary bubbles via Pb_0B357E, tallying color counts in 0x41CDB8. */
#include "pb_auto.h"

int Pb_0B3816(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint32_t a1 = r->a[1];
    uint32_t a3 = r->a[3];
    int rc;

    goto scan_left;

    for (;;) {
    scan_left:
        if ((rd8(m, 0x0041F838u) & 2u) != 0u) {     /* 0x0B3816..0x0B381E */
            if (((uint8_t)d2 & 1u) != 0u) {         /* 0x0B3820..0x0B3824 */
                goto L_0B3846;
            }
            goto L_0B382E;                          /* 0x0B3826 */
        } else {
            if (((uint8_t)d2 & 1u) == 0u) {         /* 0x0B3828..0x0B382C */
                goto L_0B3846;
            }
        }
    L_0B382E:
        if (rd8(m, a1 + 0x12u) == 0u) {             /* 0x0B382E..0x0B3832 */
            goto left_next;
        }
        a1 += 0x10u;                                /* 0x0B3834 adda.l #$10, a1 */
    L_0B383A:
        d0 = (d0 & 0xFFFFFF00u) | 5u;               /* 0x0B383A move.b #$5, d0 */
        d1 = (d1 & 0xFFFFFF00u) | rd8(m, a1 + 2u);  /* 0x0B383E move.b $2(a1), d1 */
        goto found_bubble;                          /* 0x0B3842 bra.w $b38f0 */
    L_0B3846:
        if (rd8(m, a1 + 2u) != 0u) {                /* 0x0B3846..0x0B384A tst.b $2(a1) ; bne.b $b383a */
            goto L_0B383A;
        }
    left_next:
        d0 = (d0 & 0xFFFFFF00u) | 1u;               /* 0x0B384C..0x0B3850 */
        if ((uint8_t)d2 == 1u) {                    /* 0x0B3854..0x0B3856 */
            if ((rd8(m, 0x0041F838u) & 2u) != 0u) { /* 0x0B3858..0x0B3860 */
                if (((uint8_t)d2 & 1u) == 0u) {     /* 0x0B3864..0x0B3868 */
                    goto L_0B3878;
                }
                goto L_0B3872;                      /* 0x0B386A */
            } else {
                if (((uint8_t)d2 & 1u) != 0u) {     /* 0x0B386C..0x0B3870 */
                    goto L_0B3878;
                }
            }
        L_0B3872:
            d2 = set_word(d2, 0u);                  /* 0x0B3872 */
            goto L_0B387C;                          /* 0x0B3876 */
        L_0B3878:
            d2 = set_word(d2, 1u);                  /* 0x0B3878 */
        L_0B387C:
            a1 += 0x10u;                            /* 0x0B387C */
            goto scan_top;                          /* 0x0B3882 */
        }
    step_up:
        d2 = (d2 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d2 - 1u); /* 0x0B3884 */
        {
            uint16_t step = (uint16_t)((uint16_t)rd8(m, 0x0041F828u) << 4); /* 0x0B3886..0x0B388E */
            d0 = (uint32_t)step;
            a1 -= (uint32_t)(int32_t)(int16_t)step; /* 0x0B3890 */
        }
        goto scan_left;                             /* 0x0B3892 */

    scan_top:
        if (rd8(m, a1 + 2u) != 0u) {                /* 0x0B3894..0x0B3898 */
            d0 = (d0 & 0xFFFFFF00u) | 4u;           /* 0x0B389A move.b #$4, d0 */
            d1 = (d1 & 0xFFFFFF00u) | rd8(m, a1 + 2u); /* 0x0B389E move.b $2(a1), d1 */
            goto found_bubble;                      /* 0x0B38A2 bra.w $b38f0 */
        }
        {
            uint8_t lim = (uint8_t)(rd8(m, 0x0041F828u) - 2u); /* 0x0B38A6..0x0B38AC */
            d0 = (d0 & 0xFFFFFF00u) | lim;
            if ((uint8_t)d2 == lim) {               /* 0x0B38AE..0x0B38B0 */
                d2 = (d2 & 0xFFFFFF00u) | 1u;       /* 0x0B38B2..0x0B38B6 */
                goto scan_right;                    /* 0x0B38BA */
            }
        }
    step_right:
        a1 += 0x10u;                                /* 0x0B38BE */
        d2 = (d2 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d2 + 1u); /* 0x0B38C4 */
        goto scan_top;                              /* 0x0B38C6 */

    scan_right:
        if (rd8(m, a1 + 2u) != 0u) {                /* 0x0B38C8..0x0B38CC */
            d0 = (d0 & 0xFFFFFF00u) | 2u;           /* 0x0B38CE move.b #$2, d0 */
            d1 = (d1 & 0xFFFFFF00u) | rd8(m, a1 + 2u); /* 0x0B38D2 move.b $2(a1), d1 */
            goto found_bubble;                      /* 0x0B38D6 bra.w $b38f0 */
        }
        if ((uint8_t)d2 == 0x0Eu) {                 /* 0x0B38DA..0x0B38DE */
            break;
        }
    step_down:
        d2 = (d2 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d2 + 1u); /* 0x0B38E2 */
        {
            uint8_t w = rd8(m, 0x0041F828u);        /* 0x0B38E4 */
            uint16_t step = (uint16_t)((uint16_t)w << 4); /* 0x0B38EA */
            d0 = (d0 & 0xFFFFFF00u) | w;
            d0 = set_word(d0, step);
            a1 += (uint32_t)(int32_t)(int16_t)step; /* 0x0B38EC */
        }
        goto scan_right;                            /* 0x0B38EE */

    found_bubble:
        {
            uint8_t col = (uint8_t)d1;
            if (col != 0u && col < 9u) {            /* 0x0B38F0..0x0B38FA */
                int16_t idx = (int16_t)(int8_t)(col - 1u); /* 0x0B38FC..0x0B38FE */
                d1 = set_word(d1, (uint16_t)idx);
                a3 = 0x0041CDB8u;                   /* 0x0B3900 */
                wr8(m, a3 + (uint32_t)(int32_t)idx, (uint8_t)(rd8(m, a3 + (uint32_t)(int32_t)idx) + 1u)); /* 0x0B3906 */
            }
            d2 = 6u;                                /* 0x0B390C moveq #$6, d2 */
        }

        for (;;) {
            uint32_t save_sp = r->a[7] - 16u;       /* 0x0B390E movem.l d0/d2-d3/a1, -(a7) */
            r->a[7] = save_sp;
            wr32(m, save_sp + 0u, d0);
            wr32(m, save_sp + 4u, d2);
            wr32(m, save_sp + 8u, d3);
            wr32(m, save_sp + 12u, a1);

            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->d[3] = d3;
            r->d[4] = d4;
            r->a[1] = a1;
            r->a[3] = a3;

            push_long(m, r, 0x000B3916u);           /* 0x0B3912 bsr.w $b357e */
            if ((rc = Pb_0B357E(m, r)) < 0) return rc;

            d1 = r->d[1];
            d4 = r->d[4];
            d0 = rd32(m, save_sp + 0u);             /* 0x0B3916 movem.l (a7)+, d0/d2-d3/a1 */
            d2 = rd32(m, save_sp + 4u);
            d3 = rd32(m, save_sp + 8u);
            a1 = rd32(m, save_sp + 12u);
            r->a[7] = save_sp + 16u;

            {
                uint8_t nb = (uint8_t)d1;
                if (nb != 0xFFu && nb != 0u) {      /* 0x0B391A..0x0B3926 */
                    if (nb < 9u) {                  /* 0x0B3928..0x0B392C */
                        int16_t idx = (int16_t)(int8_t)(nb - 1u); /* 0x0B392E..0x0B3930 */
                        d1 = set_word(d1, (uint16_t)idx);
                        a3 = 0x0041CDB8u;           /* 0x0B3932 */
                        wr8(m, a3 + (uint32_t)(int32_t)idx, (uint8_t)(rd8(m, a3 + (uint32_t)(int32_t)idx) + 1u)); /* 0x0B3938 */
                    }
                    d2 = 6u;                        /* 0x0B393E */
                    a1 = r->a[2];                   /* 0x0B3940 */
                    {
                        uint8_t nd = (uint8_t)((uint8_t)d0 + 4u); /* 0x0B3942 */
                        if (nd >= 6u) {             /* 0x0B3946..0x0B394A */
                            nd = (uint8_t)(nd - 6u); /* 0x0B394E subi.b #$6, d0 */
                            d0 = (d0 & 0xFFFFFF00u) | nd;
                            goto L_0B396A;          /* 0x0B3952 bra.w $b396a */
                        }
                        d0 = (d0 & 0xFFFFFF00u) | nd;
                    }
                } else {
                    uint8_t nd = (uint8_t)((uint8_t)d0 + 1u); /* 0x0B3956 */
                    uint8_t cnt;
                    if (nd >= 6u) {                 /* 0x0B395A..0x0B395E */
                        nd = (uint8_t)(nd - 6u);    /* 0x0B3960 */
                    }
                    d0 = (d0 & 0xFFFFFF00u) | nd;
                    cnt = (uint8_t)d2;
                    d2 = (d2 & 0xFFFFFF00u) | (uint8_t)(cnt - 1u); /* 0x0B3964 */
                    if (cnt == 0u) {                /* 0x0B3966 bcs.w $b39f4 */
                        goto done;
                    }
                }
            }

        L_0B396A:
            d4 = (d4 & 0xFFFFFF00u) | 1u;           /* 0x0B396A..0x0B396E */
            if (rd8(m, a1 + 5u) == 1u && (uint8_t)d0 == 2u) { /* 0x0B3972..0x0B397C */
                d2 = (d2 & 0xFFFFFF00u) | rd8(m, a1 + 4u); /* 0x0B397E move.b $4(a1), d2 */
                goto step_right;                    /* 0x0B3982 bra.w $b38be */
            }
            {
                uint8_t lim = (uint8_t)(rd8(m, 0x0041F828u) - 2u); /* 0x0B3986..0x0B398C */
                d3 = (d3 & 0xFFFFFF00u) | lim;
                if (rd8(m, a1 + 4u) == lim && (uint8_t)d0 == 1u) { /* 0x0B398E..0x0B3998 */
                    d2 = (d2 & 0xFFFFFF00u) | rd8(m, a1 + 5u); /* 0x0B399C */
                    goto step_down;                 /* 0x0B39A0 */
                }
            }
            if ((rd8(m, 0x0041F838u) & 2u) != 0u) { /* 0x0B39A4..0x0B39AC */
                if ((rd8(m, a1 + 5u) & 1u) != 0u) { /* 0x0B39AE..0x0B39B4 */
                    goto L_0B39DC;
                }
                goto L_0B39C2;                      /* 0x0B39B6 */
            } else {
                if ((rd8(m, a1 + 5u) & 1u) == 0u) { /* 0x0B39B8..0x0B39BE */
                    goto L_0B39DC;
                }
            }
        L_0B39C2:
            if (rd8(m, a1 + 4u) == 1u) {            /* 0x0B39C2..0x0B39C8 cmpi.b #$1, $4(a1) ; bne.w $b390e */
                if ((uint8_t)d0 == 4u) {            /* 0x0B39CC..0x0B39D0 cmpi.b #$4, d0 ; bne.w $b390e */
                    a1 -= 0x10u;                    /* 0x0B39D4 suba.l #$10, a1 */
                    goto L_0B39EC;                  /* 0x0B39DA bra.b $b39ec */
                }
            }
            continue;
        L_0B39DC:
            if (rd8(m, a1 + 4u) == 0u) {            /* 0x0B39DC..0x0B39E0 tst.b $4(a1) ; bne.w $b390e */
                if ((uint8_t)d0 == 4u) {            /* 0x0B39E4..0x0B39E8 cmpi.b #$4, d0 ; bne.w $b390e */
                L_0B39EC:
                    d2 = (d2 & 0xFFFFFF00u) | rd8(m, a1 + 5u); /* 0x0B39EC move.b $5(a1), d2 */
                    goto step_up;                   /* 0x0B39F0 bra.w $b3884 */
                }
            }
        }
    }

done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[1] = a1;
    r->a[3] = a3;
    r->a[7] += 4u;                                  /* 0x0B39F4 rts */
    return 0;
}
