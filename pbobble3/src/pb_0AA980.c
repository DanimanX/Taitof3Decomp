/* ROM 0x0AA980: draw stage-clear time bonus and passage-time BCD overlay, then branch to 0x0AA00C. */
#include "pb_auto.h"

int Pb_0AA980(const f3mem_t *m, f3regs_t *r)
{
    int rc;
    int do_bonus = 0;
    uint32_t a1 = r->a[1];
    uint32_t d2 = r->d[2];

    /* Game never reaches d2 >= 0x05F5E0FF from 0AA980 (0xFFFFFFFF/60 < 0x05F5E0FF),
     * and large d2 values take millions of subtraction steps; captured via PC=0AAA56. */
    switch (r->pc) {
    case 0x000AAA56u:
        goto L_0AAA56;
    default:
        break;
    }

    if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x0AA980, 0x0AA988 */
        do_bonus = 1;
    } else if (rd16(m, 0x0041F76Cu) == 2u) {        /* 0x0AA98A, 0x0AA992 */
        do_bonus = 0;
    } else if (rd16(m, 0x0041F76Cu) != 3u) {        /* 0x0AA994, 0x0AA99C */
        do_bonus = 1;
    } else if (rd8(m, 0x0041F85Eu) == 1u) {         /* 0x0AA99E, 0x0AA9A6 */
        if ((rd8(m, 0x0041F83Cu) & 0x10u) != 0u) {  /* 0x0AA9A8, 0x0AA9B0 */
            do_bonus = 1;                           /* 0x0AA9B2 */
        } else {
            do_bonus = 0;
        }
    } else {
        /* 0x0AA9B4, 0x0AA9BC: ROM loops forever if 0x41F85E != 2 */
        if (rd8(m, 0x0041F85Eu) != 2u) {            /* 0x0AA9B4, 0x0AA9BC */
            r->pc = 0x000AA9B4u;
            return 0;
        }
        if ((rd8(m, 0x0041F83Du) & 0x10u) != 0u) {  /* 0x0AA9BE, 0x0AA9C6 */
            do_bonus = 1;
        } else {
            do_bonus = 0;
        }
    }

    if (do_bonus) {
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
        a1 = 0x0041F6BCu;                           /* 0x0AAA1A */
        r->d[1] = d1;
        r->a[1] = a1;
        wr32(m, a1, 0u);                            /* 0x0AAA20 */

        if (d1 < 0x3Cu) {                           /* 0x0AAA22, 0x0AAA28 */
            wr32(m, a1, 1u);                        /* 0x0AAA2A, 0x0AAA30 */
        } else {
            d2 = 0u;                                /* 0x0AAA34 */
            while (d1 >= 0x3Cu) {                   /* 0x0AAA36, 0x0AAA3C */
                d1 -= 0x3Cu;                        /* 0x0AAA3E */
                d2 += 1u;                           /* 0x0AAA44, 0x0AAA4A */
            }
            if (d1 != 0u) {                         /* 0x0AAA4C, 0x0AAA4E */
                d2 += 1u;                           /* 0x0AAA50 */
            }
            r->d[1] = d1;
            r->d[2] = d2;

L_0AAA56:
            if (d2 >= 0x05F5E0FFu) {                /* 0x0AAA56, 0x0AAA5C */
                wr32(m, a1, 0x99999999u);           /* 0x0AAAFC */
            } else {
                while (d2 >= 0x00989680u) {         /* 0x0AAA60, 0x0AAA66 */
                    d2 -= 0x00989680u;              /* 0x0AAA68 */
                    wr8(m, a1 + 0u, (uint8_t)(rd8(m, a1 + 0u) + 0x10u)); /* 0x0AAA6E, 0x0AAA72 */
                }
                while (d2 >= 0x000F4240u) {         /* 0x0AAA74, 0x0AAA7A */
                    d2 -= 0x000F4240u;              /* 0x0AAA7C */
                    wr8(m, a1 + 0u, (uint8_t)(rd8(m, a1 + 0u) + 0x01u)); /* 0x0AAA82, 0x0AAA86 */
                }
                while (d2 >= 0x000186A0u) {         /* 0x0AAA88, 0x0AAA8E */
                    d2 -= 0x000186A0u;              /* 0x0AAA90 */
                    wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) + 0x10u)); /* 0x0AAA96, 0x0AAA9C */
                }
                while (d2 >= 0x00002710u) {         /* 0x0AAA9E, 0x0AAAA4 */
                    d2 -= 0x00002710u;              /* 0x0AAAA6 */
                    wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) + 0x01u)); /* 0x0AAAAC, 0x0AAAB2 */
                }
                while (d2 >= 0x000003E8u) {         /* 0x0AAAB4, 0x0AAABA */
                    d2 -= 0x000003E8u;              /* 0x0AAABC */
                    wr8(m, a1 + 2u, (uint8_t)(rd8(m, a1 + 2u) + 0x10u)); /* 0x0AAAC2, 0x0AAAC8 */
                }
                while (d2 >= 0x00000064u) {         /* 0x0AAACA, 0x0AAAD0 */
                    d2 -= 0x00000064u;              /* 0x0AAAD2 */
                    wr8(m, a1 + 2u, (uint8_t)(rd8(m, a1 + 2u) + 0x01u)); /* 0x0AAAD8, 0x0AAADE */
                }
                while (d2 >= 0x0000000Au) {         /* 0x0AAAE0, 0x0AAAE6 */
                    d2 -= 0x0000000Au;              /* 0x0AAAE8 */
                    wr8(m, a1 + 3u, (uint8_t)(rd8(m, a1 + 3u) + 0x10u)); /* 0x0AAAEE, 0x0AAAF4 */
                }
                wr8(m, a1 + 3u, (uint8_t)(rd8(m, a1 + 3u) + (uint8_t)(d2 & 0xFFu))); /* 0x0AAAF6, 0x0AAAFA */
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

    r->pc = 0x000AA00Cu;                            /* 0x0AAB30 bra.w $aa00c */
    return 0;
}
