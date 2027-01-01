/* ROM 0x0AADEC: draw HUD status/prompts for P1 and P2 (if 0x40796A set):
 * round/score or coin/start/continue/game-over prompts via 0x08D1D2/0x0027E2. */
#include "pb_auto.h"

/* Shared body AB082-AB124 (owned by Pb_0AB07E) entered from 0x0AB078 with D1=0xD0. */
static int sub_0AB082(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w41f772;
    uint16_t w41f76c;
    uint8_t b41f84c;

    if (rd8(m, 0x0040796Fu) == 0u
        && rd8(m, 0x0040AFE5u) == 0u
        && rd8(m, 0x0040AFE4u) == 0u
        && rd16(m, 0x0041F772u) != 0x000Au) {
        r->a[7] += 4u;
        return 0;
    }

    r->d[2] = set_word(r->d[2], 0u);
    w41f76c = rd16(m, 0x0041F76Cu);
    w41f772 = rd16(m, 0x0041F772u);
    b41f84c = rd8(m, 0x0041F84Cu);

    if (w41f76c == 8u) {
        if (rd16(m, 0x00405BE0u) != 0u) {
            if ((b41f84c & 0x20u) == 0u) {
                r->a[7] += 4u;
                return 0;
            }
            r->a[1] = 0x000AB13Cu;
            return Pb_0A9C68(m, r);
        }
    } else if (w41f772 == 1u || w41f772 == 2u) {
        /* fall through to 0x0AB0F0 */
    } else if (w41f772 == 0x0Au) {
        if ((b41f84c & 0x20u) == 0u) {
            r->a[1] = 0x000AB130u;
        }
        return Pb_0A9C68(m, r);
    } else {
        if (rd16(m, 0x00405BE0u) != 0u) {
            if ((b41f84c & 0x20u) == 0u) {
                r->a[7] += 4u;
                return 0;
            }
            r->a[1] = 0x000AB13Cu;
            return Pb_0A9C68(m, r);
        }
    }

    if ((b41f84c & 0x20u) == 0u) {
        r->a[1] = 0x000AB126u;
    }
    return Pb_0A9C68(m, r);
}

/* ROM 0x0AB078: P2 prompt text at X=0xD0. */
static int sub_0AB078(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], 0xD0u);             /* 0x0AB078 move.w #$d0, d1 */
    return sub_0AB082(m, r);                        /* 0x0AB07C bra.b $ab082 */
}

int Pb_0AADEC(const f3mem_t *m, f3regs_t *r)
{
    int rc;
    int seg_p1 = 0;
    int seg_p2 = 0;

    /* Dead branches behind impossible tests (40AFE4/40AFE5 already tested 0, or 41F772==0x0A after 08D1D2 returned 0);
     * reachable only via MODE=seg mid-routine injection. Default remains the normal entry at 0x0AADEC. */
    switch (r->pc) {
    case 0x000AAE6Au: seg_p1 = 1; goto L_0AAE6A;
    case 0x000AAE74u: seg_p1 = 1; goto L_0AAE74;
    case 0x000AAE7Eu: seg_p1 = 1; goto L_0AAE7E;
    case 0x000AAEE6u: seg_p1 = 1; goto L_0AAEE6;
    case 0x000AAF58u: seg_p2 = 1; goto L_0AAF58;
    case 0x000AAF62u: seg_p2 = 1; goto L_0AAF62;
    case 0x000AAF6Cu: seg_p2 = 1; goto L_0AAF6C;
    case 0x000AAFD4u: seg_p2 = 1; goto L_0AAFD4;
    default: break;
    }

    r->a[7] -= 8u;                                  /* 0x0AADEC movem.l a0-a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    if (rd8(m, 0x0040AFE4u) == 0u) {                /* 0x0AADF0..0x0AADF6 tst.b $40afe4.l ; bne.b $aae18 */
        if (rd16(m, 0x0041F76Cu) != 2u) {           /* 0x0AADF8..0x0AAE00 cmpi.w #$2, $41f76c.l ; beq.b $aae08 */
            push_long(m, r, 0x000AAE06u);           /* 0x0AAE02 bsr.w $ab1a0 */
            if ((rc = Pb_0AB1A0(m, r)) < 0) {
                return rc;
            }
            goto L_0AAE18;                          /* 0x0AAE06 bra.b $aae18 */
        }
        if (rd8(m, 0x0040AFE5u) == 0u) {            /* 0x0AAE08..0x0AAE0E tst.b $40afe5.l ; bne.b $aae14 */
            push_long(m, r, 0x000AAE14u);           /* 0x0AAE10 bsr.w $ab84c */
            if ((rc = Pb_0AB84C(m, r)) < 0) {
                return rc;
            }
        }
        push_long(m, r, 0x000AAE18u);               /* 0x0AAE14 bsr.w $abaa4 */
        if ((rc = Pb_0ABAA4(m, r)) < 0) {
            return rc;
        }
    }

L_0AAE18:
    /* 0x0AAE18: P1 side */
    if (rd8(m, 0x0040AFE5u) != 0u) {                /* 0x0AAE18 tst.b $40afe5.l */
        goto L_0AAE96;                              /* 0x0AAE1E bne.b $aae96 */
    }
    if (rd8(m, 0x0040AFE4u) != 0u) {                /* 0x0AAE20 tst.b $40afe4.l */
        goto L_0AAE96;                              /* 0x0AAE26 bne.b $aae96 */
    }

    r->d[0] = set_word(r->d[0], 0u);                /* 0x0AAE28 move.w #$0, d0 */
    push_long(m, r, r->a[0]);                       /* 0x0AAE2C movem.l a0, -(a7) */
    push_long(m, r, 0x000AAE36u);                   /* 0x0AAE30 jsr $8d1d2.l */
    if ((rc = Pb_08D1D2(m, r)) < 0) {
        return rc;
    }
    r->a[1] = r->a[0];                              /* 0x0AAE36 movea.l a0, a1 */
    r->a[0] = rd32(m, r->a[7]);                     /* 0x0AAE38 movem.l (a7)+, a0 */
    r->a[7] += 4u;
    r->d[0] = r->a[1];                              /* 0x0AAE3C move.l a1, d0 */
    if (r->d[0] != 0u) {                            /* 0x0AAE3E..0x0AAE40 tst.l d0 ; beq.b $aae4a */
        push_long(m, r, 0x000AAE46u);               /* 0x0AAE42 bsr.w $ab07e */
        if ((rc = Pb_0AB07E(m, r)) < 0) {
            return rc;
        }
        goto L_0AAEFC;                              /* 0x0AAE46 bra.w $aaefc */
    }

    if (rd8(m, 0x0041F85Eu) == 3u) {                /* 0x0AAE4A cmpi.b #$3, $41f85e.l */
        goto L_0AAEE6;                              /* 0x0AAE52 beq.w $aaee6 */
    }
    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0AAE56 cmpi.b #$1, $41f85e.l */
        goto L_0AAEE6;                              /* 0x0AAE5E beq.w $aaee6 */
    }
    if (rd8(m, 0x0040796Fu) != 0u) {                /* 0x0AAE62 tst.b $40796f.l */
        goto L_0AAE96;                              /* 0x0AAE68 bne.b $aae96 */
    }

L_0AAE6A:
    if (rd8(m, 0x0040AFE5u) != 0u) {                /* 0x0AAE6A tst.b $40afe5.l */
        goto L_0AAE8A;                              /* 0x0AAE70 bne.w $aae8a */
    }
L_0AAE74:
    if (rd8(m, 0x0040AFE4u) != 0u) {                /* 0x0AAE74 tst.b $40afe4.l */
        goto L_0AAE8A;                              /* 0x0AAE7A bne.w $aae8a */
    }
L_0AAE7E:
    if (rd16(m, 0x0041F772u) != 0x000Au) {          /* 0x0AAE7E cmpi.w #$a, $41f772.l */
        goto L_0AAEFC;                              /* 0x0AAE86 bne.w $aaefc */
    }
L_0AAE8A:
    push_long(m, r, 0x000AAE90u);                   /* 0x0AAE8A jsr $27e2.l */
    if ((rc = Pb_0027E2(m, r)) < 0) {
        return rc;
    }
    if ((uint8_t)r->d[0] != 0u) {                   /* 0x0AAE90 tst.b d0 */
        goto L_0AAED0;                              /* 0x0AAE92 bne.b $aaed0 */
    }
    goto L_0AAEE0;                                  /* 0x0AAE94 bra.b $aaee0 */

L_0AAE96:
    r->d[0] = set_word(r->d[0], 0u);                /* 0x0AAE96 move.w #$0, d0 */
    push_long(m, r, r->a[0]);                       /* 0x0AAE9A movem.l a0, -(a7) */
    push_long(m, r, 0x000AAEA4u);                   /* 0x0AAE9E jsr $8d1d2.l */
    if ((rc = Pb_08D1D2(m, r)) < 0) {
        return rc;
    }
    r->a[1] = r->a[0];                              /* 0x0AAEA4 movea.l a0, a1 */
    r->a[0] = rd32(m, r->a[7]);                     /* 0x0AAEA6 movem.l (a7)+, a0 */
    r->a[7] += 4u;
    r->d[0] = r->a[1];                              /* 0x0AAEAA move.l a1, d0 */
    if (r->d[0] != 0u) {                            /* 0x0AAEAC..0x0AAEAE tst.l d0 ; beq.b $aaeb6 */
        push_long(m, r, 0x000AAEB4u);               /* 0x0AAEB0 bsr.w $ab07e */
        if ((rc = Pb_0AB07E(m, r)) < 0) {
            return rc;
        }
        goto L_0AAEFC;                              /* 0x0AAEB4 bra.b $aaefc */
    }
    push_long(m, r, 0x000AAEBCu);                   /* 0x0AAEB6 jsr $27e2.l */
    if ((rc = Pb_0027E2(m, r)) < 0) {
        return rc;
    }
    if ((uint8_t)r->d[0] != 0u) {                   /* 0x0AAEBC tst.b d0 */
        goto L_0AAED0;                              /* 0x0AAEBE bne.b $aaed0 */
    }
    if ((rd8(m, 0x0041F84Cu) & 0x20u) == 0u) {      /* 0x0AAEC0 btst.b #$5, $41f84c.l */
        goto L_0AAEE0;                              /* 0x0AAEC8 beq.b $aaee0 */
    }
    push_long(m, r, 0x000AAECEu);                   /* 0x0AAECA bsr.w $ab032 */
    if ((rc = Pb_0AB032(m, r)) < 0) {
        return rc;
    }
    goto L_0AAEFC;                                  /* 0x0AAECE bra.b $aaefc */

L_0AAED0:
    if ((rd8(m, 0x0041F84Cu) & 0x20u) == 0u) {      /* 0x0AAED0 btst.b #$5, $41f84c.l */
        goto L_0AAEE0;                              /* 0x0AAED8 beq.b $aaee0 */
    }
    push_long(m, r, 0x000AAEDEu);                   /* 0x0AAEDA bsr.w $ab056 */
    if ((rc = Pb_0AB056(m, r)) < 0) {
        return rc;
    }
    goto L_0AAEFC;                                  /* 0x0AAEDE bra.b $aaefc */

L_0AAEE0:
    push_long(m, r, 0x000AAEE4u);                   /* 0x0AAEE0 bsr.w $ab148 */
    if ((rc = Pb_0AB148(m, r)) < 0) {
        return rc;
    }
    goto L_0AAEFC;                                  /* 0x0AAEE4 bra.b $aaefc */

L_0AAEE6:
    if (rd16(m, 0x0041F772u) == 0x000Au) {          /* 0x0AAEE6 cmpi.w #$a, $41f772.l */
        goto L_0AAEF8;                              /* 0x0AAEEE beq.w $aaef8 */
    }
    push_long(m, r, 0x000AAEF6u);                   /* 0x0AAEF2 bsr.w $aaff0 */
    if ((rc = Pb_0AAFF0(m, r)) < 0) {
        return rc;
    }
    goto L_0AAEFC;                                  /* 0x0AAEF6 bra.b $aaefc */

L_0AAEF8:
    push_long(m, r, 0x000AAEFCu);                   /* 0x0AAEF8 bsr.w $ab20e */
    if ((rc = Pb_0AB20E(m, r)) < 0) {
        return rc;
    }

L_0AAEFC:
    if (seg_p1) {
        r->pc = 0x000AAEFCu;
        return 0;
    }
    /* 0x0AAEFC: P2 side */
    if (rd8(m, 0x0040796Au) == 0u) {                /* 0x0AAEFC tst.b $40796a.l */
        goto L_0AAFEA;                              /* 0x0AAF02 beq.w $aafea */
    }
    if (rd8(m, 0x0040AFE5u) != 0u) {                /* 0x0AAF06 tst.b $40afe5.l */
        goto L_0AAF84;                              /* 0x0AAF0C bne.b $aaf84 */
    }
    if (rd8(m, 0x0040AFE4u) != 0u) {                /* 0x0AAF0E tst.b $40afe4.l */
        goto L_0AAF84;                              /* 0x0AAF14 bne.b $aaf84 */
    }

    r->d[0] = set_word(r->d[0], 1u);                /* 0x0AAF16 move.w #$1, d0 */
    push_long(m, r, r->a[0]);                       /* 0x0AAF1A movem.l a0, -(a7) */
    push_long(m, r, 0x000AAF24u);                   /* 0x0AAF1E jsr $8d1d2.l */
    if ((rc = Pb_08D1D2(m, r)) < 0) {
        return rc;
    }
    r->a[1] = r->a[0];                              /* 0x0AAF24 movea.l a0, a1 */
    r->a[0] = rd32(m, r->a[7]);                     /* 0x0AAF26 movem.l (a7)+, a0 */
    r->a[7] += 4u;
    r->d[0] = r->a[1];                              /* 0x0AAF2A move.l a1, d0 */
    if (r->d[0] != 0u) {                            /* 0x0AAF2C..0x0AAF2E tst.l d0 ; beq.b $aaf38 */
        push_long(m, r, 0x000AAF34u);               /* 0x0AAF30 bsr.w $ab078 */
        if ((rc = sub_0AB078(m, r)) < 0) {
            return rc;
        }
        goto L_0AAFEA;                              /* 0x0AAF34 bra.w $aafea */
    }

    if (rd8(m, 0x0041F85Eu) == 3u) {                /* 0x0AAF38 cmpi.b #$3, $41f85e.l */
        goto L_0AAFD4;                              /* 0x0AAF40 beq.w $aafd4 */
    }
    if (rd8(m, 0x0041F85Eu) == 2u) {                /* 0x0AAF44 cmpi.b #$2, $41f85e.l */
        goto L_0AAFD4;                              /* 0x0AAF4C beq.w $aafd4 */
    }
    if (rd8(m, 0x0040796Fu) != 0u) {                /* 0x0AAF50 tst.b $40796f.l */
        goto L_0AAF84;                              /* 0x0AAF56 bne.b $aaf84 */
    }

L_0AAF58:
    if (rd8(m, 0x0040AFE5u) != 0u) {                /* 0x0AAF58 tst.b $40afe5.l */
        goto L_0AAF78;                              /* 0x0AAF5E bne.w $aaf78 */
    }
L_0AAF62:
    if (rd8(m, 0x0040AFE4u) != 0u) {                /* 0x0AAF62 tst.b $40afe4.l */
        goto L_0AAF78;                              /* 0x0AAF68 bne.w $aaf78 */
    }
L_0AAF6C:
    if (rd16(m, 0x0041F772u) != 0x000Au) {          /* 0x0AAF6C cmpi.w #$a, $41f772.l */
        goto L_0AAFEA;                              /* 0x0AAF74 bne.w $aafea */
    }
L_0AAF78:
    push_long(m, r, 0x000AAF7Eu);                   /* 0x0AAF78 jsr $27e2.l */
    if ((rc = Pb_0027E2(m, r)) < 0) {
        return rc;
    }
    if ((uint8_t)r->d[0] != 0u) {                   /* 0x0AAF7E tst.b d0 */
        goto L_0AAFBE;                              /* 0x0AAF80 bne.b $aafbe */
    }
    goto L_0AAFCE;                                  /* 0x0AAF82 bra.b $aafce */

L_0AAF84:
    r->d[0] = set_word(r->d[0], 1u);                /* 0x0AAF84 move.w #$1, d0 */
    push_long(m, r, r->a[0]);                       /* 0x0AAF88 movem.l a0, -(a7) */
    push_long(m, r, 0x000AAF92u);                   /* 0x0AAF8C jsr $8d1d2.l */
    if ((rc = Pb_08D1D2(m, r)) < 0) {
        return rc;
    }
    r->a[1] = r->a[0];                              /* 0x0AAF92 movea.l a0, a1 */
    r->a[0] = rd32(m, r->a[7]);                     /* 0x0AAF94 movem.l (a7)+, a0 */
    r->a[7] += 4u;
    r->d[0] = r->a[1];                              /* 0x0AAF98 move.l a1, d0 */
    if (r->d[0] != 0u) {                            /* 0x0AAF9A..0x0AAF9C tst.l d0 ; beq.b $aafa4 */
        push_long(m, r, 0x000AAFA2u);               /* 0x0AAF9E bsr.w $ab078 */
        if ((rc = sub_0AB078(m, r)) < 0) {
            return rc;
        }
        goto L_0AAFEA;                              /* 0x0AAFA2 bra.b $aafea */
    }
    push_long(m, r, 0x000AAFAAu);                   /* 0x0AAFA4 jsr $27e2.l */
    if ((rc = Pb_0027E2(m, r)) < 0) {
        return rc;
    }
    if ((uint8_t)r->d[0] != 0u) {                   /* 0x0AAFAA tst.b d0 */
        goto L_0AAFBE;                              /* 0x0AAFAC bne.b $aafbe */
    }
    if ((rd8(m, 0x0041F84Cu) & 0x20u) == 0u) {      /* 0x0AAFAE btst.b #$5, $41f84c.l */
        goto L_0AAFCE;                              /* 0x0AAFB6 beq.b $aafce */
    }
    push_long(m, r, 0x000AAFBCu);                   /* 0x0AAFB8 bsr.w $ab02c */
    if ((rc = Pb_0AB02C(m, r)) < 0) {
        return rc;
    }
    goto L_0AAFEA;                                  /* 0x0AAFBC bra.b $aafea */

L_0AAFBE:
    if ((rd8(m, 0x0041F84Cu) & 0x20u) == 0u) {      /* 0x0AAFBE btst.b #$5, $41f84c.l */
        goto L_0AAFCE;                              /* 0x0AAFC6 beq.b $aafce */
    }
    push_long(m, r, 0x000AAFCCu);                   /* 0x0AAFC8 bsr.w $ab050 */
    if ((rc = Pb_0AB050(m, r)) < 0) {
        return rc;
    }
    goto L_0AAFEA;                                  /* 0x0AAFCC bra.b $aafea */

L_0AAFCE:
    push_long(m, r, 0x000AAFD2u);                   /* 0x0AAFCE bsr.w $ab142 */
    if ((rc = Pb_0AB142(m, r)) < 0) {
        return rc;
    }
    goto L_0AAFEA;                                  /* 0x0AAFD2 bra.b $aafea */

L_0AAFD4:
    if (rd16(m, 0x0041F772u) == 0x000Au) {          /* 0x0AAFD4 cmpi.w #$a, $41f772.l */
        goto L_0AAFE6;                              /* 0x0AAFDC beq.w $aafe6 */
    }
    push_long(m, r, 0x000AAFE4u);                   /* 0x0AAFE0 bsr.w $ab164 */
    if ((rc = Pb_0AB164(m, r)) < 0) {
        return rc;
    }
    goto L_0AAFEA;                                  /* 0x0AAFE4 bra.b $aafea */

L_0AAFE6:
    push_long(m, r, 0x000AAFEAu);                   /* 0x0AAFE6 bsr.w $ab208 */
    if ((rc = Pb_0AB208(m, r)) < 0) {
        return rc;
    }

L_0AAFEA:
    if (seg_p2) {
        r->pc = 0x000AAFEAu;
        return 0;
    }
    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0AAFEA movem.l (a7)+, a0-a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x0AAFEE rts */
    return 0;
}
