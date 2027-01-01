/* ROM 0x0A9F80: draw player character/gauge/HUD sprites and continue/clear overlays via 0x41F76C/0x41F772/0x41F774. */
#include "pb_auto.h"

/* Tail at 0x0AA980..0x0AAB30 reached from 0x0AAD64 when d1 == 0 after Pb_0AACE0. */
static int tail_0AA980(const f3mem_t *m, f3regs_t *r)
{
    int rc;
    int do_bonus = 0;

    if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x0AA980..0x0AA988 */
        do_bonus = 1;
    } else if (rd16(m, 0x0041F76Cu) == 2u) {        /* 0x0AA98A..0x0AA992 */
        do_bonus = 0;
    } else if (rd16(m, 0x0041F76Cu) != 3u) {        /* 0x0AA994..0x0AA99C */
        do_bonus = 1;
    } else if (rd8(m, 0x0041F85Eu) == 1u) {         /* 0x0AA99E..0x0AA9A6 */
        do_bonus = ((rd8(m, 0x0041F83Cu) & 0x10u) != 0u); /* 0x0AA9A8..0x0AA9B2 */
    } else {
        do_bonus = ((rd8(m, 0x0041F83Du) & 0x10u) != 0u); /* 0x0AA9BE..0x0AA9C6 */
    }

    if (do_bonus) {                                 /* 0x0AA9C8..0x0AA9FE */
        r->d[1] = set_word(r->d[1], 0x006Cu);       /* 0x0AA9C8 */
        r->d[2] = set_word(r->d[2], 0x0050u);       /* 0x0AA9CC */
        r->a[1] = 0x000AAB34u;                      /* 0x0AA9D0 */
        push_long(m, r, 0x000AA9DAu);               /* 0x0AA9D6 bsr.w $a9bf8 */
        if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;

        r->d[0] = set_word(r->d[0], 0x0074u);       /* 0x0AA9DA */
        r->d[1] = set_word(r->d[1], 0x0060u);       /* 0x0AA9DE */
        r->d[2] = set_word(r->d[2], 0x0126u);       /* 0x0AA9E2 */
        r->a[2] = 0x0041F6C4u;                      /* 0x0AA9E6 */
        push_long(m, r, 0x000AA9F0u);               /* 0x0AA9EC bsr.w $ab2ca */
        push_long(m, r, 0x000AB2CEu);
        if ((rc = Pb_0AB2D2(m, r)) < 0) return rc;
        if ((rc = Pb_0AB596(m, r)) < 0) return rc;

        r->d[1] = set_word(r->d[1], 0x00C4u);       /* 0x0AA9F0 */
        r->d[2] = set_word(r->d[2], 0x0060u);       /* 0x0AA9F4 */
        r->a[1] = 0x000AAB52u;                      /* 0x0AA9F8 */
        push_long(m, r, 0x000AAA02u);               /* 0x0AA9FE bsr.w $a9bf8 */
        if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;
    }

    r->d[1] = set_word(r->d[1], 0x0064u);           /* 0x0AAA02 */
    r->d[2] = set_word(r->d[2], 0x0080u);           /* 0x0AAA06 */
    r->a[1] = 0x000AAB42u;                          /* 0x0AAA0A */
    push_long(m, r, 0x000AAA14u);                   /* 0x0AAA10 bsr.w $a9bf8 */
    if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;

    {
        uint32_t d1 = rd32(m, 0x0041F6C0u);         /* 0x0AAA14 */
        uint32_t a1 = 0x0041F6BCu;                  /* 0x0AAA1A */
        r->d[1] = d1;
        r->a[1] = a1;
        wr32(m, a1, 0u);                            /* 0x0AAA20 */

        if (d1 < 0x3Cu) {                           /* 0x0AAA22..0x0AAA28 */
            wr32(m, a1, 1u);                        /* 0x0AAA2A */
        } else {
            uint32_t d2 = 0u;                       /* 0x0AAA34 */
            while (d1 >= 0x3Cu) {                   /* 0x0AAA36..0x0AAA4A */
                d1 -= 0x3Cu;
                d2 += 1u;
            }
            if (d1 != 0u) {                         /* 0x0AAA4C..0x0AAA50 */
                d2 += 1u;
            }
            r->d[1] = d1;
            r->d[2] = d2;

            if (d2 >= 0x05F5E0FFu) {                /* 0x0AAA56..0x0AAA5C */
                wr32(m, a1, 0x99999999u);           /* 0x0AAAFC */
            } else {
                static const uint32_t p10[7] = {
                    10000000u, 1000000u, 100000u, 10000u, 1000u, 100u, 10u
                };
                for (int i = 0; i < 7; i++) {       /* 0x0AAA60..0x0AAAF4 */
                    uint32_t off = (uint32_t)(i >> 1);
                    uint8_t step = (i & 1) ? 0x01u : 0x10u;
                    while (d2 >= p10[i]) {
                        d2 -= p10[i];
                        wr8(m, a1 + off, (uint8_t)(rd8(m, a1 + off) + step));
                    }
                }
                wr8(m, a1 + 3u, (uint8_t)(rd8(m, a1 + 3u) + (uint8_t)(d2 & 0xFFu))); /* 0x0AAAF6 */
                r->d[2] = d2;
            }
        }
    }

    r->d[0] = set_word(r->d[0], 0x0064u);           /* 0x0AAB02 */
    r->d[1] = set_word(r->d[1], 0x0090u);           /* 0x0AAB06 */
    r->d[2] = set_word(r->d[2], 0x0126u);           /* 0x0AAB0A */
    r->a[2] = 0x0041F6BCu;                          /* 0x0AAB0E */
    push_long(m, r, 0x000AAB18u);                   /* 0x0AAB14 bsr.w $ab2d2 */
    if ((rc = Pb_0AB2D2(m, r)) < 0) return rc;

    push_long(m, r, 0x000AAB1Eu);                   /* 0x0AAB18 jsr $a6b66.l */
    if ((rc = Pb_0A6B66(m, r)) < 0) return rc;

    r->d[1] = set_word(r->d[1], 0x00ACu);           /* 0x0AAB1E */
    r->d[2] = set_word(r->d[2], 0x0090u);           /* 0x0AAB22 */
    r->a[1] = 0x000AAB56u;                          /* 0x0AAB26 */
    push_long(m, r, 0x000AAB30u);                   /* 0x0AAB2C bsr.w $a9bf8 */
    if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;
    return 0;
}

int Pb_0A9F80(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w76c = rd16(m, 0x0041F76Cu);
    uint16_t w772 = rd16(m, 0x0041F772u);
    uint16_t w774 = rd16(m, 0x0041F774u);
    int rc;

    r->a[7] -= 20u;                                 /* 0x0A9F80 movem.l a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    if (w76c == 1u) {                               /* 0x0A9F84..0x0A9F8C cmpi.w #$1, $41f76c.l ; beq.b $a9fe8 */
        goto L_0A9FE8;
    }
    if (w76c == 2u) {                               /* 0x0A9F8E..0x0A9F96 cmpi.w #$2, $41f76c.l ; bne.b $a9fc6 */
        if (w772 != 8u) {                           /* 0x0A9F98..0x0A9FA0 cmpi.w #$8, $41f772.l ; bne.b $a9fe8 */
            goto L_0A9FE8;
        }
        if (w774 == 0u) {                           /* 0x0A9FA2..0x0A9FA8 tst.w $41f774.l ; beq.b $a9fe8 */
            goto L_0A9FE8;
        }
        if (w774 >= 5u) {                           /* 0x0A9FAA..0x0A9FB2 cmpi.w #$5, $41f774.l ; bcc.w $aa200 */
            if ((rc = Pb_0AA200(m, r)) < 0) return rc;
            goto L_0AA00C;
        }
        if (w774 >= 2u) {                           /* 0x0A9FB6..0x0A9FBE cmpi.w #$2, $41f774.l ; bcc.w $aace0 */
            if ((rc = Pb_0AACE0(m, r)) < 0) return rc;
            if ((uint16_t)r->d[1] == 0u) {
                if ((rc = tail_0AA980(m, r)) < 0) return rc;
            }
            goto L_0AA00C;
        }
        goto L_0AA00C;                              /* 0x0A9FC2 bra.w $aa00c */
    }

    if (w772 != 8u) {                               /* 0x0A9FC6..0x0A9FCE cmpi.w #$8, $41f772.l ; bne.b $a9fe8 */
        goto L_0A9FE8;
    }
    if (w774 == 0u) {                               /* 0x0A9FD0..0x0A9FD6 tst.w $41f774.l ; beq.b $a9fe8 */
        goto L_0A9FE8;
    }
    if (w774 >= 2u) {                               /* 0x0A9FD8..0x0A9FE0 cmpi.w #$2, $41f774.l ; bcc.w $aace0 */
        if ((rc = Pb_0AACE0(m, r)) < 0) return rc;
        if ((uint16_t)r->d[1] == 0u) {
            if ((rc = tail_0AA980(m, r)) < 0) return rc;
        }
        goto L_0AA00C;
    }
    goto L_0AA00C;                                  /* 0x0A9FE4 bra.w $aa00c */

L_0A9FE8:
    if (w772 == 0x000Au || w772 == 0x001Au) {       /* 0x0A9FE8..0x0A9FFC cmpi.w #$a/$1a, $41f772.l ; beq.w $aa256 */
        if ((rc = Pb_0AA256(m, r)) < 0) return rc;
        goto L_0AA00C;
    }
    if (w772 == 0x0009u) {                          /* 0x0AA000..0x0AA008 cmpi.w #$9, $41f772.l ; beq.w $aa1ec */
        return Pb_0AA1EC(m, r);
    }

L_0AA00C:
    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0AA00C movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                  /* 0x0AA010 rts */
    return 0;
}
