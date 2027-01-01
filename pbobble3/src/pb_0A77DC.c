/* ROM 0x0A77DC: initialize bubble grid (0x413610 or 0x4148D0) and level metadata from level layout tables. */
#include "pb_auto.h"

int Pb_0A77DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3], d4 = r->d[4];
    uint16_t mode = 0u;
    uint8_t flags;
    uint32_t save_sp;
    int rc;
    int seg_0A7B66 = 0;

    switch (r->pc) {
    case 0x0A7B66u:
        /* No low2 == 2 level in ROM contains 0x10 cells; mid-routine entry covers 0x0A7B7A..0x0A7B86. */
        seg_0A7B66 = 1;
        goto L_0A7B66;
    default:
        break;
    }

    wr8(m, 0x0041F87Eu, 0xFFu);                     /* 0x0A77DC move.b #$ff, $41f87e.l */
    a0 = 0x00413610u;                               /* 0x0A77E4 lea.l $413610.l, a0 */
    mode = rd16(m, 0x0041F76Cu);                    /* 0x0A77EA cmpi.w #$1, $41f76c.l */
    if (mode == 1u) {                               /* 0x0A77F2 bne.b $a7832 */
        if (rd8(m, 0x0040AFE4u) != 0u) {            /* 0x0A77F4..0x0A77FA tst.b $40afe4.l ; bne.b $a780e */
            a1 = 0x000CF1C8u;                       /* 0x0A780E lea.l $cf1c8.l, a1 */
            d0 = set_word(d0, rd16(m, 0x0041F776u)); /* 0x0A7814..0x0A781A move.w $41f776.l, d0 ; bra.b $a7856 */
        } else {
            if (rd8(m, 0x0041F85Eu) != 1u) {        /* 0x0A77FC..0x0A7804 cmpi.b #$1, $41f85e.l ; beq.b $a781c */
                a0 = 0x004148D0u;                   /* 0x0A7806..0x0A780C lea.l $4148d0.l, a0 ; bra.b $a781c */
            }
            r->d[0] = d0;
            r->a[0] = a0;
            push_long(m, r, 0x000A7820u);           /* 0x0A781C bsr.w $a7bdc */
            rc = Pb_0A7BDC(m, r);
            if (rc < 0) {
                return rc;
            }
            a1 = r->a[1];
            d0 = set_word(r->d[0], rd16(m, 0x0041F77Eu)); /* 0x0A7820 move.w $41f77e.l, d0 */
            a1 = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x0A7826 movea.l (a1, d0.w * 4), a1 */
            d0 = set_word(d0, rd16(m, 0x0041F780u)); /* 0x0A782A..0x0A7830 move.w $41f780.l, d0 ; bra.b $a7856 */
        }
    } else if (mode == 3u) {                        /* 0x0A7832..0x0A783A cmpi.w #$3, $41f76c.l ; bne.b $a7848 */
        r->d[0] = d0;
        r->a[0] = a0;
        push_long(m, r, 0x000A7840u);               /* 0x0A783C bsr.w $a7c9c */
        rc = Pb_0A7C9C(m, r);
        if (rc < 0) {
            return rc;
        }
        a1 = r->a[1];
        d0 = set_word(r->d[0], rd16(m, 0x0041F776u)); /* 0x0A7840..0x0A7846 move.w $41f776.l, d0 ; bra.b $a7856 */
    } else {
        r->d[0] = d0;
        r->a[0] = a0;
        push_long(m, r, 0x000A784Cu);               /* 0x0A7848 bsr.w $a7c3c */
        rc = Pb_0A7C3C(m, r);
        if (rc < 0) {
            return rc;
        }
        a1 = r->a[1];
        d0 = set_word(r->d[0], rd16(m, 0x0041F810u)); /* 0x0A784C move.w $41f810.l, d0 */
        d0 = set_word(d0, (uint16_t)(d0 & 0x000Fu)); /* 0x0A7852 andi.w #$f, d0 */
    }

    a1 = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x0A7856 movea.l (a1, d0.w * 4), a1 */
    flags = rd8(m, a1++);                           /* 0x0A785A move.b (a1)+, d0 */
    d0 = (d0 & 0xFFFFFF00u) | flags;
    wr8(m, 0x0041F877u, flags);                     /* 0x0A785C move.b d0, $41f877.l */

    if (rd8(m, 0x0040AFE4u) != 0u) {                /* 0x0A7862..0x0A7868 tst.b $40afe4.l ; bne.w $a78d2 */
        wr16(m, 0x0041F76Eu, 0x0000u);              /* 0x0A78D2 move.w #$0, $41f76e.l */
        wr16(m, 0x0041F784u, 0x0010u);              /* 0x0A78DA move.w #$10, $41f784.l */
        wr16(m, 0x0041F786u, 0x000Au);              /* 0x0A78E2 move.w #$a, $41f786.l */
        wr8(m, 0x0041F828u, 0x09u);                 /* 0x0A78EA..0x0A78F2 move.b #$9, $41f828.l ; bra.b $a7936 */
    } else {
        uint8_t low2 = flags & 0x03u;               /* 0x0A786C andi.b #$3, d0 */
        d0 = (d0 & 0xFFFFFF00u) | low2;
        if (low2 == 0u) {                           /* 0x0A7870..0x0A7874 cmpi.b #$0, d0 ; beq.b $a78f4 */
            wr16(m, 0x0041F76Eu, 0x0000u);          /* 0x0A78F4 move.w #$0, $41f76e.l */
            wr16(m, 0x0041F784u, 0x0058u);          /* 0x0A78FC move.w #$58, $41f784.l */
            wr16(m, 0x0041F786u, 0x000Au);          /* 0x0A7904 move.w #$a, $41f786.l */
            wr8(m, 0x0041F828u, 0x09u);             /* 0x0A790C..0x0A7914 move.b #$9, $41f828.l ; bra.b $a7936 */
        } else if (low2 == 1u) {                    /* 0x0A7876..0x0A787A cmpi.b #$1, d0 ; beq.w $a7916 */
            wr16(m, 0x0041F76Eu, 0x0001u);          /* 0x0A7916 move.w #$1, $41f76e.l */
            wr16(m, 0x0041F784u, 0x0010u);          /* 0x0A791E move.w #$10, $41f784.l */
            wr16(m, 0x0041F786u, 0x000Au);          /* 0x0A7926 move.w #$a, $41f786.l */
            wr8(m, 0x0041F828u, 0x12u);             /* 0x0A792E move.b #$12, $41f828.l */
        } else if (low2 == 2u) {                    /* 0x0A787E..0x0A7882 cmpi.b #$2, d0 ; beq.b $a78a8 */
            wr16(m, 0x0041F804u, (uint16_t)(rd16(m, 0x0041F804u) + 1u)); /* 0x0A78A8 addi.w #$1, $41f804.l */
            wr16(m, 0x0041F76Eu, 0x0002u);          /* 0x0A78B0 move.w #$2, $41f76e.l */
            wr16(m, 0x0041F784u, 0x0058u);          /* 0x0A78B8 move.w #$58, $41f784.l */
            wr16(m, 0x0041F786u, 0x000Au);          /* 0x0A78C0 move.w #$a, $41f786.l */
            wr8(m, 0x0041F828u, 0x09u);             /* 0x0A78C8..0x0A78D0 move.b #$9, $41f828.l ; bra.b $a7936 */
        } else {
            wr16(m, 0x0041F76Eu, 0x0003u);          /* 0x0A7884 move.w #$3, $41f76e.l */
            wr16(m, 0x0041F784u, 0x0058u);          /* 0x0A788C move.w #$58, $41f784.l */
            wr16(m, 0x0041F786u, 0x000Au);          /* 0x0A7894 move.w #$a, $41f786.l */
            wr8(m, 0x0041F828u, 0x09u);             /* 0x0A789C..0x0A78A4 move.b #$9, $41f828.l ; bra.w $a7936 */
        }
    }

    a2 = 0x0041F550u;                               /* 0x0A7936 lea.l $41f550.l, a2 */
    wr32(m, a2 + 0u, 0u);                           /* 0x0A793C clr.l (a2) */
    wr32(m, a2 + 4u, 0u);                           /* 0x0A793E clr.l $4(a2) */
    wr32(m, a2 + 8u, 0u);                           /* 0x0A7942 clr.l $8(a2) */
    wr32(m, a2 + 12u, 0u);                          /* 0x0A7946 clr.l $c(a2) */

    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)(uint8_t)(rd8(m, 0x0041F877u) & 0xFCu); /* 0x0A794A..0x0A7950 move.b $41f877.l, d0 ; andi.b #$fc, d0 */
    if ((d0 & 0xFFu) != 0u) {                       /* 0x0A7954 beq.b $a7974 */
        uint8_t b = rd8(m, a1++);                   /* 0x0A7956 move.b (a1)+, $41f878.l */
        wr8(m, 0x0041F878u, b);
        if (b != 0u) {                              /* 0x0A795C beq.b $a7974 */
            d1 &= 0xFFFFFF00u;                      /* 0x0A795E clr.b d1 */
            for (;;) {
                uint8_t ch = rd8(m, a1++);          /* 0x0A7960 move.b (a1)+, d0 */
                d0 = (d0 & 0xFFFFFF00u) | ch;
                if (ch == 0u) {                     /* 0x0A7962 beq.b $a7974 */
                    break;
                }
                wr8(m, a2++, ch);                   /* 0x0A7964 move.b d0, (a2)+ */
                d1 = (d1 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d1 + 1u); /* 0x0A7966 addi.b #$1, d1 */
                if ((uint8_t)d1 >= 0x10u) {         /* 0x0A796A..0x0A796E cmpi.b #$10, d1 ; bcs.b $a7960 */
                    do {
                        ch = rd8(m, a1++);          /* 0x0A7970 move.b (a1)+, d0 */
                        d0 = (d0 & 0xFFFFFF00u) | ch;
                    } while (ch != 0u);             /* 0x0A7972 bne.b $a7970 */
                    break;
                }
            }
        }
    }

    d0 = rd8(m, 0x0041F828u);                       /* 0x0A7974..0x0A7976 */
    d1 = rd8(m, a1++);                              /* 0x0A797C..0x0A797E */
    wr8(m, 0x0041F829u, (uint8_t)d1);               /* 0x0A7980 */
    d0 = (uint32_t)(uint16_t)d0 * (uint32_t)(uint16_t)d1; /* 0x0A7986 mulu.w d1, d0 */
    d0 = set_word(d0, (uint16_t)(d0 - 1u));         /* 0x0A7988 subi.w #$1, d0 */
    wr16(m, 0x0041F78Au, (uint16_t)d0);             /* 0x0A798C move.w d0, $41f78a.l */

    d2 = 0u;                                        /* 0x0A7992 moveq #$0, d2 */
    d3 = 0u;                                        /* 0x0A7994 moveq #$0, d3 */
    save_sp = r->a[7] - 12u;                        /* 0x0A7996 movem.l d2-d3/a0, -(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, d2);
    wr32(m, save_sp + 4u, d3);
    wr32(m, save_sp + 8u, a0);

    d0 = rd8(m, 0x0041F828u);                       /* 0x0A799A..0x0A799C */
    d1 = set_word(d1, 0x000Fu);                     /* 0x0A79A2 move.w #$f, d1 */
    d0 = (uint32_t)(uint16_t)d0 * (uint32_t)(uint16_t)d1; /* 0x0A79A6 mulu.w d1, d0 */
    d0 = set_word(d0, (uint16_t)(d0 - 1u));         /* 0x0A79A8 subi.w #$1, d0 */
    wr16(m, 0x0041F788u, (uint16_t)d0);             /* 0x0A79AC move.w d0, $41f788.l */

    do {                                            /* 0x0A79B2..0x0A7A6C */
        uint8_t cols = rd8(m, 0x0041F828u);
        uint16_t w1;
        wr32(m, a0 + 0u, 0u);                       /* 0x0A79B2 */
        wr32(m, a0 + 4u, 0u);                       /* 0x0A79B4 */
        wr32(m, a0 + 8u, 0u);                       /* 0x0A79B8 */
        wr32(m, a0 + 12u, 0u);                      /* 0x0A79BC */

        if ((uint8_t)d3 == 0u) {                    /* 0x0A79C0 tst.b d3 ; 0x0A79C2 bne.b $a79fc */
            uint16_t submode = rd16(m, 0x0041F76Eu); /* 0x0A79C4 cmpi.w #$2, $41f76e.l */
            if (submode != 2u                       /* 0x0A79CC beq.b $a79d8 */
                && rd16(m, 0x0041F76Cu) == 1u) {    /* 0x0A79CE cmpi.w #$1, $41f76c.l ; 0x0A79D6 beq.b $a7a14 */
                wr8(m, a0 + 2u, 0xFFu);             /* 0x0A7A14 move.b #$ff, $2(a0) */
            } else {
                uint8_t b = rd8(m, 0x0041F838u);    /* 0x0A79D8 btst.b #$1, $41f838.l */
                int put_wall = 0;
                if ((b & 0x02u) == 0u) {            /* 0x0A79E0 bne.b $a79f0 */
                    uint8_t c1 = cols;              /* 0x0A79E2 move.b $41f828.l, d1 */
                    c1 = (uint8_t)(c1 - 1u);        /* 0x0A79E8 subi.b #$1, d1 */
                    d1 = (d1 & 0xFFFFFF00u) | c1;
                    if ((uint8_t)d2 == c1) {        /* 0x0A79EC cmp.b d1, d2 ; 0x0A79EE beq.b $a7a14 */
                        put_wall = 1;
                    }
                }
                if (put_wall) {
                    wr8(m, a0 + 2u, 0xFFu);         /* 0x0A7A14 move.b #$ff, $2(a0) */
                } else {
                    wr8(m, a0 + 0u, 0x80u);         /* 0x0A79F0 move.b #$80, (a0) */
                    wr8(m, a0 + 2u, 0x20u);         /* 0x0A79F4 move.b #$20, $2(a0) ; 0x0A79FA bra.b $a7a1a */
                }
            }
        } else {
            if (((uint8_t)d3 & 0x01u) != 0u) {      /* 0x0A79FC btst.b #$0, d3 ; 0x0A7A00 beq.b $a7a1a */
                if ((uint8_t)d2 == 0u) {            /* 0x0A7A02 tst.b d2 ; 0x0A7A04 beq.b $a7a14 */
                    wr8(m, a0 + 2u, 0xFFu);         /* 0x0A7A14 move.b #$ff, $2(a0) */
                } else {
                    uint8_t c1 = cols;              /* 0x0A7A06 move.b $41f828.l, d1 */
                    c1 = (uint8_t)(c1 - 1u);        /* 0x0A7A0C subi.b #$1, d1 */
                    d1 = (d1 & 0xFFFFFF00u) | c1;
                    if ((uint8_t)d2 == c1) {        /* 0x0A7A10 cmp.b d1, d2 ; 0x0A7A12 bne.b $a7a1a */
                        wr8(m, a0 + 2u, 0xFFu);     /* 0x0A7A14 move.b #$ff, $2(a0) */
                    }
                }
            }
        }

        wr8(m, a0 + 4u, (uint8_t)d2);               /* 0x0A7A1A */
        wr8(m, a0 + 5u, (uint8_t)d3);               /* 0x0A7A1E */
        w1 = (uint16_t)((uint16_t)d2 << 4);         /* 0x0A7A22..0x0A7A24 */
        if ((rd8(m, a0 + 5u) & 0x01u) == 0u) {      /* 0x0A7A26..0x0A7A2C */
            w1 = (uint16_t)(w1 + 8u);               /* 0x0A7A2E */
        }
        wr16(m, a0 + 12u, w1);                      /* 0x0A7A32 */

        w1 = (uint16_t)d3;                          /* 0x0A7A36 */
        d4 = set_word(d4, (uint16_t)(w1 << 1));     /* 0x0A7A38..0x0A7A3C */
        w1 = (uint16_t)((uint16_t)(w1 << 4) - (uint16_t)d4); /* 0x0A7A3A..0x0A7A3E */
        d1 = set_word(d1, w1);
        wr16(m, a0 + 14u, w1);                      /* 0x0A7A40 */

        d2 = (d2 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d2 + 1u); /* 0x0A7A44 */
        if ((uint8_t)d2 >= cols) {                  /* 0x0A7A46..0x0A7A4C */
            d2 &= 0xFFFFFF00u;                      /* 0x0A7A4E */
            if ((rd8(m, a0 + 5u) & 0x01u) == 0u) {  /* 0x0A7A50..0x0A7A56 */
                wr8(m, a0 + 2u, 0xFFu);             /* 0x0A7A58 */
            }
            d3 = (d3 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d3 + 1u); /* 0x0A7A5E */
            if ((uint8_t)d3 >= 0x0Fu) {             /* 0x0A7A60..0x0A7A64 */
                break;
            }
        }
        a0 += 0x10u;                                /* 0x0A7A66 */
        d0 = set_word(d0, (uint16_t)(d0 - 1u));     /* 0x0A7A6C dbra d0, $a79b2 */
    } while ((uint16_t)d0 != 0xFFFFu);

    d2 = rd32(m, save_sp + 0u);                     /* 0x0A7A70 movem.l (a7)+, d2-d3/a0 */
    d3 = rd32(m, save_sp + 4u);
    a0 = rd32(m, save_sp + 8u);
    r->a[7] = save_sp + 12u;

    if (rd16(m, 0x0041F76Eu) != 2u) {               /* 0x0A7A74..0x0A7A7C cmpi.w #$2, $41f76e.l ; beq.w $a7ae6 */
        d0 = set_word(d0, rd16(m, 0x0041F78Au));    /* 0x0A7A80 move.w $41f78a.l, d0 */
        for (;;) {
            uint8_t cell = rd8(m, a1++);            /* 0x0A7A86 move.b (a1)+, d1 */
            d1 = (d1 & 0xFFFFFF00u) | cell;
            if (cell != 0u) {                       /* 0x0A7A88 beq.w $a7ac4 */
                if (cell != 0xFFu) {                /* 0x0A7A8C..0x0A7A90 */
                    if (cell == 0x10u) {            /* 0x0A7A94..0x0A7A98 */
                        do {
                            r->d[0] = d0;
                            r->d[1] = d1;
                            r->d[2] = d2;
                            r->d[3] = d3;
                            r->d[4] = d4;
                            r->a[0] = a0;
                            r->a[1] = a1;
                            r->a[2] = a2;
                            push_long(m, r, 0x000A7AA0u); /* 0x0A7A9C bsr.w $a7cfc */
                            rc = Pb_0A7CFC(m, r);
                            if (rc < 0) {
                                return rc;
                            }
                            d1 = r->d[1];
                        } while ((uint8_t)d1 == rd8(m, 0x0041F87Eu)); /* 0x0A7AA0..0x0A7AA6 */
                        wr8(m, 0x0041F87Eu, (uint8_t)d1); /* 0x0A7AA8 */
                    }
                    wr8(m, a0, 0x80u);              /* 0x0A7AAE */
                }
                if (rd8(m, a0 + 2u) != 0xFFu || (uint8_t)d1 == 0x20u) { /* 0x0A7AB2..0x0A7ABE */
                    wr8(m, a0 + 2u, (uint8_t)d1);   /* 0x0A7AC0 */
                }
            }
            d2 = set_word(d2, (uint16_t)(d2 + 1u)); /* 0x0A7AC4 addq.w #$1, d2 */
            if ((uint8_t)d2 >= rd8(m, 0x0041F828u)) { /* 0x0A7AC6..0x0A7ACC */
                d2 &= 0xFFFF0000u;                  /* 0x0A7ACE clr.w d2 */
                d3 = set_word(d3, (uint16_t)(d3 + 1u)); /* 0x0A7AD0 */
                if ((uint8_t)d3 >= rd8(m, 0x0041F829u)) { /* 0x0A7AD2..0x0A7AD8 */
                    break;
                }
            }
            a0 += 0x10u;                            /* 0x0A7ADA */
            d0 = set_word(d0, (uint16_t)(d0 - 1u)); /* 0x0A7AE0 dbra d0, $a7a86 */
            if ((uint16_t)d0 == 0xFFFFu) {
                break;
            }
        }
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        r->d[4] = d4;
        r->a[0] = a0;
        r->a[1] = a1;
        r->a[2] = a2;
        r->a[7] += 4u;                              /* 0x0A7AE4 rts */
        return 0;
    }

    d0 = (uint32_t)(uint16_t)((uint16_t)rd8(m, 0x0041F829u) - 8u); /* 0x0A7AE6..0x0A7AEE */
    if ((uint16_t)d0 < rd16(m, 0x0041F7E0u)) {      /* 0x0A7AF2..0x0A7AF8 */
        wr16(m, 0x0041F7E0u, (uint16_t)d0);         /* 0x0A7AFA */
    }
    d0 = set_word(d0, rd16(m, 0x0041F7E0u) & 0x0001u); /* 0x0A7B00..0x0A7B06 */
    if ((uint16_t)d0 != 0u) {                       /* 0x0A7B0A */
        wr16(m, 0x0041F772u, 0x0000u);              /* 0x0A7B0C */
    }
    wr16(m, 0x0041F7E0u, (uint16_t)(rd16(m, 0x0041F7E0u) & 0xFFFEu)); /* 0x0A7B14 */

    d0 = set_word(d0, (uint16_t)(rd16(m, 0x0041F78Au) + 1u)); /* 0x0A7B1C..0x0A7B22 */
    d1 = rd8(m, 0x0041F828u);                       /* 0x0A7B26..0x0A7B28 */
    d2 = set_word(d2, rd16(m, 0x0041F7E0u));        /* 0x0A7B2E */
    do {                                            /* 0x0A7B34 */
        d0 = set_word(d0, (uint16_t)(d0 - (uint16_t)d1));
        d2 = set_word(d2, (uint16_t)(d2 - 1u));     /* 0x0A7B36 dbra d2, $a7b34 */
    } while ((uint16_t)d2 != 0xFFFFu);

    d2 = set_word(d2, 0x0006u);                     /* 0x0A7B3A */
    d1 = set_word(d1, (uint16_t)(d1 << 4));         /* 0x0A7B3E */
    push_long(m, r, d2);                            /* 0x0A7B40 */
    d2 = (uint32_t)(uint16_t)d2 * (uint32_t)(uint16_t)d1; /* 0x0A7B44 */
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)d2; /* 0x0A7B46 */
    d2 = rd32(m, r->a[7]);                          /* 0x0A7B48 */
    r->a[7] += 4u;

    d1 = (uint32_t)(uint16_t)((uint16_t)rd8(m, 0x0041F828u) - 1u); /* 0x0A7B4C..0x0A7B54 */
    d2 = set_word(d2, (uint16_t)(d2 - 1u));         /* 0x0A7B58 */
    do {
        uint32_t save_a0_sp = r->a[7] - 4u;
        r->a[7] = save_a0_sp;
        wr32(m, save_a0_sp, a0);                    /* 0x0A7B5C movem.l a0, -(a7) */
        a2 = a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0; /* 0x0A7B60..0x0A7B62 */
        d3 = set_word(d3, (uint16_t)d1);            /* 0x0A7B64 */
        do {
            uint32_t loop_sp;
            uint8_t cell;
L_0A7B66:
            loop_sp = r->a[7] - 20u;
            r->a[7] = loop_sp;
            wr32(m, loop_sp + 0u, d0);              /* 0x0A7B66 movem.l d0-d3/a1, -(a7) */
            wr32(m, loop_sp + 4u, d1);
            wr32(m, loop_sp + 8u, d2);
            wr32(m, loop_sp + 12u, d3);
            wr32(m, loop_sp + 16u, a1);
            cell = rd8(m, a2++);                    /* 0x0A7B6A */
            d1 = (d1 & 0xFFFFFF00u) | cell;
            if (cell != 0u) {                       /* 0x0A7B6C beq.b $a7ba2 */
                if (cell != 0xFFu) {                /* 0x0A7B6E..0x0A7B72 */
                    if (cell == 0x10u) {            /* 0x0A7B74..0x0A7B78 */
                        do {
                            r->d[0] = d0;
                            r->d[1] = d1;
                            r->d[2] = d2;
                            r->d[3] = d3;
                            r->d[4] = d4;
                            r->a[0] = a0;
                            r->a[1] = a1;
                            r->a[2] = a2;
                            push_long(m, r, 0x000A7B7Eu); /* 0x0A7B7A bsr.w $a7cfc */
                            rc = Pb_0A7CFC(m, r);
                            if (rc < 0) {
                                return rc;
                            }
                            d1 = r->d[1];
                        } while ((uint8_t)d1 == rd8(m, 0x0041F87Eu)); /* 0x0A7B7E..0x0A7B84 */
                        wr8(m, 0x0041F87Eu, (uint8_t)d1); /* 0x0A7B86 */
                    }
                    wr8(m, a0, 0x80u);              /* 0x0A7B8C */
                }
                if (rd8(m, a0 + 2u) != 0xFFu || (uint8_t)d1 == 0x20u) { /* 0x0A7B90..0x0A7B9C */
                    wr8(m, a0 + 2u, (uint8_t)d1);   /* 0x0A7B9E */
                }
            }
            d0 = rd32(m, loop_sp + 0u);             /* 0x0A7BA2 movem.l (a7)+, d0-d3/a1 */
            d1 = rd32(m, loop_sp + 4u);
            d2 = rd32(m, loop_sp + 8u);
            d3 = rd32(m, loop_sp + 12u);
            a1 = rd32(m, loop_sp + 16u);
            r->a[7] = loop_sp + 20u;
            if (seg_0A7B66) {
                r->d[0] = d0;
                r->d[1] = d1;
                r->d[2] = d2;
                r->d[3] = d3;
                r->d[4] = d4;
                r->a[0] = a0;
                r->a[1] = a1;
                r->a[2] = a2;
                r->pc = 0x000A7BA6u;
                return 0;
            }
            a0 += 0x10u;                            /* 0x0A7BA6 */
            d3 = set_word(d3, (uint16_t)(d3 - 1u)); /* 0x0A7BAC dbra d3, $a7b66 */
        } while ((uint16_t)d3 != 0xFFFFu);

        a0 = rd32(m, save_a0_sp);                   /* 0x0A7BB0 movem.l (a7)+, a0 */
        r->a[7] = save_a0_sp + 4u;
        d3 = rd8(m, 0x0041F828u);                   /* 0x0A7BB4..0x0A7BB6 */
        d0 = set_word(d0, (uint16_t)(d0 - (uint16_t)d3)); /* 0x0A7BBC */
        d3 = set_word(d3, (uint16_t)(d3 << 4));     /* 0x0A7BBE */
        a0 -= (uint32_t)(int32_t)(int16_t)(uint16_t)d3; /* 0x0A7BC0 */
        d2 = set_word(d2, (uint16_t)(d2 - 1u));     /* 0x0A7BC2 dbra d2, $a7b5c */
    } while ((uint16_t)d2 != 0xFFFFu);

    wr16(m, 0x0041F7DEu, (uint16_t)d0);             /* 0x0A7BC6 */
    d0 = set_word(d0, rd16(m, 0x0041F7E0u));        /* 0x0A7BCC */
    wr16(m, 0x0041F7E0u, (uint16_t)(d0 + 1u));      /* 0x0A7BD2 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x0A7BDA rts */
    return 0;
}
