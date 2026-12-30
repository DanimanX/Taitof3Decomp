/* ROM 0x0AA200: draw stage-clear character/HUD sprites (0x0AA226 or Pb_0AACE0) and time-bonus/passage-time overlay. */
#include "pb_auto.h"

/* ROM 0x0A6B66: no-op stub (bare rts). */
static int sub_0A6B66(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                  /* 0x0A6B66 rts */
    return 0;
}

/* ROM 0x0AB2CA: draw 8-digit BCD score via Pb_0AB2D2 and trailing '0' via Pb_0AB596. */
static int sub_0AB2CA(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x000AB2CEu);                   /* 0x0AB2CA bsr.w $ab2d2 */
    if ((rc = Pb_0AB2D2(m, r)) < 0) return rc;
    return Pb_0AB596(m, r);                         /* 0x0AB2CE bra.w $ab596 */
}

/* ROM 0x0AA390: draw player character sprites from 0x0AA640 or 0x0AA718 via 0x0AA3BA..0x0AA4E6. */
static int sub_0AA390(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a2;
    uint32_t d0;
    uint16_t d0w, d3w, d4w, d5w;
    int rc;

    if (rd16(m, 0x0041F76Cu) != 2u && rd8(m, 0x0041F875u) != 0u) { /* 0x0AA390..0x0AA3A2 */
        a2 = 0x000AA718u;                           /* 0x0AA3A4 (no capture reaches it yet, not counted) */
    } else {
        a2 = 0x000AA640u;                           /* 0x0AA3AC */
    }
    r->a[2] = a2;

    d0 = (uint32_t)rd8(m, r->a[0] + 0x3Fu);         /* 0x0AA3BA..0x0AA3BC */
    r->d[0] = d0;
    if ((uint8_t)d0 >= 8u) {                        /* 0x0AA3C0..0x0AA3C4 */
        r->a[7] = sp + 4u;                          /* 0x0AA4E6 rts */
        return 0;
    }

    a2 = rd32(m, a2 + (uint32_t)((int32_t)(int16_t)d0 * 4)); /* 0x0AA3C8 */
    r->a[2] = a2;

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {      /* 0x0AA3CC..0x0AA3D4 */
        d0w = rd16(m, a2);                          /* 0x0AA3D6 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w < 0) {                     /* 0x0AA3D8 (no capture reaches it yet, not counted) */
            r->a[7] = sp + 4u;
            return 0;
        }
        d3w = rd16(m, a2 + 2u);                     /* 0x0AA3DC */
        d4w = 0u;                                   /* 0x0AA3E0 */
    } else {
        d0w = rd16(m, a2);                          /* 0x0AA3E8 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w < 0) {                     /* 0x0AA3EA (no capture reaches it yet, not counted) */
            r->a[7] = sp + 4u;
            return 0;
        }
        d3w = rd16(m, a2 + 4u);                     /* 0x0AA3EE */
        if (rd16(m, 0x0041F76Cu) == 3u) {           /* 0x0AA3F2..0x0AA3FA */
            uint16_t w772 = rd16(m, 0x0041F772u);
            if (w772 == 0x001Au || w772 == 0x000Au) { /* 0x0AA3FE..0x0AA410 */
                if (rd8(m, 0x0041F87Cu) == 1u) {    /* 0x0AA412..0x0AA41A */
                    d3w = rd16(m, a2 + 2u);         /* 0x0AA42A */
                }
            } else if (rd8(m, 0x0041F85Eu) == 1u) { /* 0x0AA41E..0x0AA426 */
                d3w = rd16(m, a2 + 2u);             /* 0x0AA42A */
            }
        }
        d4w = 2u;                                   /* 0x0AA42E */
    }

    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = set_word(r->d[4], d4w);
    a2 += 8u;                                       /* 0x0AA432 */
    r->a[2] = a2;

    for (;;) {
        uint16_t d1w, d2w;
        uint32_t a1;
        uint8_t flip = (rd8(m, 0x0041F83Eu) & 0x80u) ? 1u : 0u;
        uint16_t arg_d3;
        uint32_t ret_pc;

        push_long(m, r, r->d[0]);                   /* 0x0AA438 movem.l d0, -(a7) */
        push_long(m, r, a2);                        /* 0x0AA43C movem.l a2, -(a7) */
        a2 += (uint32_t)(int32_t)(int16_t)d4w;      /* 0x0AA440 */
        d1w = rd16(m, a2);                          /* 0x0AA442 */
        a2 = rd32(m, r->a[7]);                      /* 0x0AA444 */
        r->a[7] += 4u;

        d2w = rd16(m, a2 + 4u);                     /* 0x0AA448 */
        a1 = rd32(m, a2 + 8u);                      /* 0x0AA44C */
        d5w = rd16(m, a2 + 6u);                     /* 0x0AA450 */

        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        r->a[1] = a1;
        r->d[5] = set_word(r->d[5], d5w);
        r->a[2] = a2;

        if (d5w != 0u) {                            /* 0x0AA454 */
            arg_d3 = d5w;
            ret_pc = flip ? 0x000AA492u : 0x000AA476u;
        } else {
            arg_d3 = d3w;
            ret_pc = flip ? 0x000AA4D4u : 0x000AA4B8u;
        }

        push_word(m, r, (uint16_t)flip);
        push_word(m, r, arg_d3);
        push_word(m, r, d2w);
        push_word(m, r, d1w);
        push_word(m, r, 0x0000u);
        push_long(m, r, a1);
        push_long(m, r, ret_pc);
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 14u;                             /* lea.l $e(a7), a7 */

        a2 += 0x0Cu;                                /* 0x0AA4D8 */
        r->a[2] = a2;
        r->d[0] = rd32(m, r->a[7]);                 /* 0x0AA4DE */
        r->a[7] += 4u;

        d0w = (uint16_t)(r->d[0] & 0xFFFFu);
        if (d0w == 0u) {                            /* 0x0AA4E2 dbra d0, $aa438 */
            r->d[0] = set_word(r->d[0], 0xFFFFu);
            break;
        }
        d0w--;
        r->d[0] = set_word(r->d[0], d0w);
    }

    r->a[7] = sp + 4u;                              /* 0x0AA4E6 rts */
    return 0;
}

/* ROM 0x0AA226: select P1 (0x413410) or P2 (0x413510) and draw character sprites via 0x0AA390 or Pb_0AA3B4. */
static int sub_0AA226(const f3mem_t *m, f3regs_t *r)
{
    uint8_t b83e = rd8(m, 0x0041F83Eu);
    int rc;

    r->a[0] = ((b83e & 0x80u) == 0u) ? 0x00413410u : 0x00413510u; /* 0x0AA226..0x0AA248 */
    if ((b83e & 0x10u) == 0u) {                     /* 0x0AA236..0x0AA23E */
        push_long(m, r, 0x000AA24Eu);               /* 0x0AA24A bsr.w $aa390 */
        if ((rc = sub_0AA390(m, r)) < 0) return rc;
    } else {
        push_long(m, r, 0x000AA254u);               /* 0x0AA250 bsr.w $aa3b4 */
        if ((rc = Pb_0AA3B4(m, r)) < 0) return rc;
    }
    r->a[7] += 4u;                                  /* 0x0AA254 rts */
    return 0;
}

int Pb_0AA200(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint8_t d0b = rd8(m, 0x0041F854u);              /* 0x0AA200 move.b $41f854.l, d0 */
    int rc;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b == rd8(m, 0x0041F850u) || d0b == rd8(m, 0x0041F851u)) { /* 0x0AA206..0x0AA214 */
        uint32_t a0 = 0x0041CF70u;
        uint16_t d0w = 2u;
        uint16_t d1w = 0u;

        wr8(m, 0x0041F875u, 0u);                    /* 0x0AA218 clr.b $41f875.l */
        push_long(m, r, 0x000AA222u);               /* 0x0AA21E bsr.w $aa226 */
        if ((rc = sub_0AA226(m, r)) < 0) return rc;

        /* 0x0AA222 bra.w $aad1a: */
        r->d[1] = set_word(r->d[1], d1w);           /* 0x0AAD1A clr.w d1 */
        r->a[0] = a0;                               /* 0x0AAD1C lea.l $41cf70.l, a0 */
        do {                                        /* 0x0AAD26..0x0AAD5E */
            r->d[0] = set_word(r->d[0], d0w);
            if (rd8(m, a0) != 0u) {
                d1w = 1u;                           /* 0x0AAD2A move.w #$1, d1 */
                r->d[1] = set_word(r->d[1], d1w);
                push_long(m, r, r->d[1]);           /* 0x0AAD2E movem.l d1, -(a7) */
                push_word(m, r, 0x0000u);           /* 0x0AAD32 */
                push_word(m, r, rd16(m, a0 + 2u));  /* 0x0AAD36 */
                push_word(m, r, rd16(m, a0 + 0xEu)); /* 0x0AAD3A */
                push_word(m, r, rd16(m, a0 + 0xCu)); /* 0x0AAD3E */
                push_word(m, r, rd16(m, a0 + 0xAu)); /* 0x0AAD42 */
                push_long(m, r, rd32(m, a0 + 4u));  /* 0x0AAD46 */
                push_long(m, r, 0x000AAD50u);       /* 0x0AAD4A jsr $2a70.l */
                if ((rc = Pb_002A70(m, r)) < 0) return rc;
                r->a[7] += 14u;                     /* 0x0AAD50 lea.l $e(a7), a7 */
                r->d[1] = rd32(m, r->a[7]);         /* 0x0AAD54 movem.l (a7)+, d1 */
                r->a[7] += 4u;
                d1w = (uint16_t)r->d[1];
            }
            a0 += 0x10u;                            /* 0x0AAD58 adda.l #$10, a0 */
            r->a[0] = a0;
        } while (d0w-- != 0u);                      /* 0x0AAD5E dbra d0, $aad26 */
        r->d[0] = set_word(r->d[0], 0xFFFFu);
    } else {
        /* 0x0AA214 bne.w $aace0 */
        if ((rc = Pb_0AACE0(m, r)) < 0) return rc;
    }

    if ((uint16_t)r->d[1] == 0u) {                  /* 0x0AAD62..0x0AAD68 tst.w d1 ; beq.w $aa980 ; bra.w $aa00c */
        int do_bonus = 0;

        if (rd16(m, 0x0041F76Eu) == 2u) {           /* 0x0AA980..0x0AA988 */
            do_bonus = 1;
        } else if (rd16(m, 0x0041F76Cu) == 2u) {    /* 0x0AA98A..0x0AA992 */
            do_bonus = 0;
        } else if (rd16(m, 0x0041F76Cu) != 3u) {    /* 0x0AA994..0x0AA99C */
            do_bonus = 1;
        } else if (rd8(m, 0x0041F85Eu) == 1u) {     /* 0x0AA99E..0x0AA9A6 */
            do_bonus = ((rd8(m, 0x0041F83Cu) & 0x10u) != 0u); /* 0x0AA9A8..0x0AA9B2 */
        } else {
            /* 0x0AA9B4..0x0AA9B6: ROM loops if 0x41F85E != 2 */
            do_bonus = ((rd8(m, 0x0041F83Du) & 0x10u) != 0u); /* 0x0AA9BE..0x0AA9C6 */
        }

        if (do_bonus) {                             /* 0x0AA9C8..0x0AA9FE */
            r->d[1] = set_word(r->d[1], 0x006Cu);   /* 0x0AA9C8 */
            r->d[2] = set_word(r->d[2], 0x0050u);   /* 0x0AA9CC */
            r->a[1] = 0x000AAB34u;                  /* 0x0AA9D0 */
            push_long(m, r, 0x000AA9DAu);           /* 0x0AA9D6 bsr.w $a9bf8 */
            if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;

            r->d[0] = set_word(r->d[0], 0x0074u);   /* 0x0AA9DA */
            r->d[1] = set_word(r->d[1], 0x0060u);   /* 0x0AA9DE */
            r->d[2] = set_word(r->d[2], 0x0126u);   /* 0x0AA9E2 */
            r->a[2] = 0x0041F6C4u;                  /* 0x0AA9E6 */
            push_long(m, r, 0x000AA9F0u);           /* 0x0AA9EC bsr.w $ab2ca */
            if ((rc = sub_0AB2CA(m, r)) < 0) return rc;

            r->d[1] = set_word(r->d[1], 0x00C4u);   /* 0x0AA9F0 */
            r->d[2] = set_word(r->d[2], 0x0060u);   /* 0x0AA9F4 */
            r->a[1] = 0x000AAB52u;                  /* 0x0AA9F8 */
            push_long(m, r, 0x000AAA02u);           /* 0x0AA9FE bsr.w $a9bf8 */
            if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;
        }

        /* 0x0AAA02: */
        r->d[1] = set_word(r->d[1], 0x0064u);       /* 0x0AAA02 */
        r->d[2] = set_word(r->d[2], 0x0080u);       /* 0x0AAA06 */
        r->a[1] = 0x000AAB42u;                      /* 0x0AAA0A */
        push_long(m, r, 0x000AAA14u);               /* 0x0AAA10 bsr.w $a9bf8 */
        if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;

        {
            uint32_t d1 = rd32(m, 0x0041F6C0u);     /* 0x0AAA14 */
            uint32_t a1 = 0x0041F6BCu;              /* 0x0AAA1A */
            r->d[1] = d1;
            r->a[1] = a1;
            wr32(m, a1, 0u);                        /* 0x0AAA20 */

            if (d1 < 0x3Cu) {                       /* 0x0AAA22..0x0AAA28 */
                wr32(m, a1, 1u);                    /* 0x0AAA2A */
            } else {
                uint32_t d2 = 0u;                   /* 0x0AAA34 */
                while (d1 >= 0x3Cu) {               /* 0x0AAA36..0x0AAA4A */
                    d1 -= 0x3Cu;
                    d2 += 1u;
                }
                if (d1 != 0u) {                     /* 0x0AAA4C..0x0AAA50 */
                    d2 += 1u;
                }
                r->d[1] = d1;
                r->d[2] = d2;

                if (d2 >= 0x05F5E0FFu) {            /* 0x0AAA56..0x0AAA5C (no capture reaches it yet, not counted) */
                    wr32(m, a1, 0x99999999u);       /* 0x0AAAFC */
                } else {
                    static const uint32_t p10[7] = {
                        10000000u, 1000000u, 100000u, 10000u, 1000u, 100u, 10u
                    };
                    for (int i = 0; i < 7; i++) {   /* 0x0AAA60..0x0AAAF4 */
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

        r->d[0] = set_word(r->d[0], 0x0064u);       /* 0x0AAB02 */
        r->d[1] = set_word(r->d[1], 0x0090u);       /* 0x0AAB06 */
        r->d[2] = set_word(r->d[2], 0x0126u);       /* 0x0AAB0A */
        r->a[2] = 0x0041F6BCu;                      /* 0x0AAB0E */
        push_long(m, r, 0x000AAB18u);               /* 0x0AAB14 bsr.w $ab2d2 */
        if ((rc = Pb_0AB2D2(m, r)) < 0) return rc;

        push_long(m, r, 0x000AAB1Eu);               /* 0x0AAB18 jsr $a6b66.l */
        if ((rc = sub_0A6B66(m, r)) < 0) return rc;

        r->d[1] = set_word(r->d[1], 0x00ACu);       /* 0x0AAB1E */
        r->d[2] = set_word(r->d[2], 0x0090u);       /* 0x0AAB22 */
        r->a[1] = 0x000AAB56u;                      /* 0x0AAB26 */
        push_long(m, r, 0x000AAB30u);               /* 0x0AAB2C bsr.w $a9bf8 */
        if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;
    }

    r->a[7] = sp;
    /* 0x0AAB30 bra.w $aa00c: captured with F3_EXIT=0AA00C F3_INJECT_ABORT=1, SP stays at entry_SP */
    return 0;
}
