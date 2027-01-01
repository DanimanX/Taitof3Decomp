/* ROM 0x0AF6D4: draw character sprite overlay for character 5 when +0x3F(A0) == 5. */
#include "pb_auto.h"

/* ROM 0x0AE004: adjust coords via Pb_0ADF38, add camera offset 0x41F784/0x41F786, and emit sprite via Pb_002A70. */
static int sub_0AE004(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp;
    uint16_t d0w, d1w;
    int rc;

    push_long(m, r, 0x000AE008u);                   /* 0x0AE004 bsr.w $adf38 */
    if ((rc = Pb_0ADF38(m, r)) < 0) return rc;

    /* 0x0AE008 movem.l d0-d3,-(a7) */
    save_sp = r->a[7] - 16u;
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);

    d0w = (uint16_t)((uint16_t)r->d[0] + rd16(m, 0x0041F784u)); /* 0x0AE00C */
    d1w = (uint16_t)((uint16_t)r->d[1] + rd16(m, 0x0041F786u)); /* 0x0AE012 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

    push_word(m, r, (uint16_t)r->d[3]);             /* 0x0AE018 */
    push_word(m, r, (uint16_t)r->d[2]);             /* 0x0AE01A */
    push_word(m, r, d1w);                           /* 0x0AE01C */
    push_word(m, r, d0w);                           /* 0x0AE01E */
    push_word(m, r, 0u);                            /* 0x0AE020 */
    push_long(m, r, r->a[1]);                       /* 0x0AE024 */
    push_long(m, r, 0x000AE02Cu);                   /* 0x0AE026 jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;                                 /* 0x0AE02C */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0AE030 movem.l (a7)+,d0-d3 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                  /* 0x0AE034 rts */
    return 0;
}

int Pb_0AF6D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1, a2;
    uint16_t d0w, d1w, d5w;
    uint8_t s56, s58, c5;
    int rc;

    push_long(m, r, r->d[2]);                       /* 0x0AF6D4 movem.l d2,-(a7) */

    if (rd8(m, a0 + 0x3Fu) != 5u) {                 /* 0x0AF6D8..0x0AF6DE */
        r->d[2] = rd32(m, r->a[7]);                 /* 0x0AF834 movem.l (a7)+,d2 */
        r->a[7] += 4u;
        r->a[7] += 4u;                              /* 0x0AF838 rts */
        return 0;
    }

    c5 = (uint8_t)(rd8(m, a0 + 0xC5u) + 1u);        /* 0x0AF6E2 */
    wr8(m, a0 + 0xC5u, c5);
    if (c5 >= 3u) {                                 /* 0x0AF6E8..0x0AF6EE */
        wr8(m, a0 + 0xC5u, 0u);                     /* 0x0AF6F0 */
        wr8(m, a0 + 0xC4u, (uint8_t)(rd8(m, a0 + 0xC4u) + 1u)); /* 0x0AF6F4 */
    }

    s56 = rd8(m, a0 + 0x56u);                       /* 0x0AF6FA..0x0AF6FC */
    a1 = rd32(m, 0x000AF83Au + (uint32_t)s56 * 4u); /* 0x0AF700 ; 0x0AF706 nop */
    d1w = rd16(m, a1);                              /* 0x0AF708 */
    a1 += 4u;                                       /* 0x0AF70A */
    for (;;) {
        d0w = (uint16_t)rd8(m, a0 + 0xC4u);         /* 0x0AF710..0x0AF712 */
        if (d0w < d1w) {                            /* 0x0AF716..0x0AF718 */
            break;
        }
        wr8(m, a0 + 0xC4u, 0u);                     /* 0x0AF71A ; 0x0AF71E bra.b $af710 */
    }
    a1 = rd32(m, a1 + (uint32_t)d0w * 4u);          /* 0x0AF720 */
    r->a[1] = a1;

    d0w = rd16(m, a0 + 0xC0u);                      /* 0x0AF724 */
    d1w = rd16(m, a0 + 0xC2u);                      /* 0x0AF728 */
    d5w = (uint16_t)rd8(m, a0 + 0x56u);             /* 0x0AF72C..0x0AF72E */
    a2 = rd32(m, 0x000AF90Cu + (uint32_t)d5w * 4u); /* 0x0AF732 ; 0x0AF738 nop */

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {      /* 0x0AF73A..0x0AF742 */
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | 1u;     /* 0x0AF744 */
        d0w = (uint16_t)(d0w + rd16(m, a2));        /* 0x0AF748 ; 0x0AF74A bra.b $af752 */
    } else {
        r->d[3] &= 0xFFFFFF00u;                     /* 0x0AF74C */
        d0w = (uint16_t)(d0w + rd16(m, a2 + 2u));   /* 0x0AF74E */
    }
    a2 += 4u;                                       /* 0x0AF752 */
    d1w = (uint16_t)(d1w + rd16(m, a2));            /* 0x0AF758 */
    a2 += 2u;

    s56 = rd8(m, a0 + 0x56u);
    s58 = rd8(m, a0 + 0x58u);
    if (s56 == 5u) {                                /* 0x0AF75A cmpi.b #$5, $56(a0) ; 0x0AF760 bne.b $af76c */
        if (s58 == 0u) {                            /* 0x0AF762 cmpi.b #$0, $58(a0) ; 0x0AF768 beq.b $af78c */
            goto L_0AF78C;
        }
        goto L_0AF79A;                              /* 0x0AF76A bra.b $af79a */
    }
    if (s56 >= 2u) {                                /* 0x0AF76C cmpi.b #$2, $56(a0) ; 0x0AF772 bcs.b $af79a */
        if (s56 < 7u) {                             /* 0x0AF774 cmpi.b #$7, $56(a0) ; 0x0AF77A bcc.b $af79a */
            if (s58 >= 0x0Fu) {                     /* 0x0AF77C cmpi.b #$f, $58(a0) ; 0x0AF782 bcs.b $af79a */
                if (s58 < 0x1Fu) {                  /* 0x0AF784 cmpi.b #$1f, $58(a0) ; 0x0AF78A bcc.b $af79a */
L_0AF78C:
                    if ((rd8(m, 0x0041F841u) & 0x10u) != 0u) { /* 0x0AF78C..0x0AF794 */
                        d0w = (uint16_t)(d0w + 8u); /* 0x0AF796 */
                    }
                }
            }
        }
    }
L_0AF79A:

    if (s56 == 9u && s58 < 4u) {                    /* 0x0AF79A..0x0AF7A8 */
        /* skip offset table, go to 0AF824 */
    } else if (s56 == 9u && rd8(m, a0 + 0xC6u) >= 8u) { /* 0x0AF7AC..0x0AF7B2 */
        uint16_t d4w = (uint16_t)rd8(m, a0 + 0xC6u);
        d5w = rd16(m, a2);                          /* 0x0AF7B6 */
        a2 += 2u;
        r->d[4] = (uint32_t)d4w;                    /* 0x0AF7B8..0x0AF7BA */
        d0w = (uint16_t)(d0w + rd16(m, a2 + (uint32_t)d4w * 4u));      /* 0x0AF7BE */
        d1w = (uint16_t)(d1w + rd16(m, a2 + (uint32_t)d4w * 4u + 2u)); /* 0x0AF7C2 */
        if (rd8(m, a0 + 0xC7u) >= 0x30u) {          /* 0x0AF7C6..0x0AF7CC */
            r->a[2] = a2;
            r->d[0] = (uint32_t)d0w;
            r->d[1] = set_word(r->d[1], d1w);
            r->d[5] = set_word(r->d[5], d5w);
            r->d[2] = rd32(m, r->a[7]);             /* 0x0AF834 movem.l (a7)+,d2 */
            r->a[7] += 4u;
            r->a[7] += 4u;                          /* 0x0AF838 rts */
            return 0;
        }
        d5w = (uint16_t)(rd16(m, 0x0041F84Cu) & 3u); /* 0x0AF7CE..0x0AF7D4 */
        if (d5w == 0u) {                            /* 0x0AF7D8 */
            wr8(m, a0 + 0xC7u, (uint8_t)(rd8(m, a0 + 0xC7u) + 1u)); /* 0x0AF7DA */
        }
        d5w = (uint16_t)rd8(m, a0 + 0xC7u);         /* 0x0AF7E0..0x0AF7E2 */
        if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {  /* 0x0AF7E6..0x0AF7EE */
            d0w = (uint16_t)(d0w + d5w);            /* 0x0AF7F0 ; 0x0AF7F2 bra.w $af824 */
        } else {
            d0w = (uint16_t)(d0w - d5w);            /* 0x0AF7F6 ; 0x0AF7F8 bra.w $af824 */
        }
    } else {
        d5w = rd16(m, a2);                          /* 0x0AF7FC */
        a2 += 2u;
        if (d5w != 0u) {                            /* 0x0AF7FE */
            uint16_t d4w;
            for (;;) {
                d4w = (uint16_t)rd8(m, a0 + 0xC6u); /* 0x0AF802..0x0AF804 */
                if (d4w < d5w) {                    /* 0x0AF808..0x0AF80A */
                    break;
                }
                wr8(m, a0 + 0xC6u, 0u);             /* 0x0AF80C ; 0x0AF810 bra.b $af802 */
            }
            r->d[4] = (uint32_t)d4w;
            wr8(m, a0 + 0xC7u, 0u);                 /* 0x0AF812 */
            wr8(m, a0 + 0xC6u, (uint8_t)(d4w + 1u)); /* 0x0AF816 */
            d0w = (uint16_t)(d0w + rd16(m, a2 + (uint32_t)d4w * 4u));      /* 0x0AF81C */
            d1w = (uint16_t)(d1w + rd16(m, a2 + (uint32_t)d4w * 4u + 2u)); /* 0x0AF820 */
        }
    }

    r->a[2] = a2;
    r->d[0] = (uint32_t)d0w;
    r->d[1] = set_word(r->d[1], d1w);
    r->d[5] = (uint32_t)d5w;
    r->d[2] = set_word(r->d[2], 0x0149u);           /* 0x0AF824 */

    r->a[7] -= 16u;                                 /* 0x0AF828 movem.l d0-d3,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    push_long(m, r, 0x000AF830u);                   /* 0x0AF82C bsr.w $ae004 */
    if ((rc = sub_0AE004(m, r)) < 0) return rc;
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AF830 movem.l (a7)+,d0-d3 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;

    r->d[2] = rd32(m, r->a[7]);                     /* 0x0AF834 movem.l (a7)+,d2 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0AF838 rts */
    return 0;
}
