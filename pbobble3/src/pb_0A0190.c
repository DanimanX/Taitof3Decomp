/* ROM 0x0A0190: debug/stage-select menu state handler (2P/VS path, 0x0A0190..0A0494); dispatches input, applies selection, and draws menu items. */
#include "pb_auto.h"

int Pb_0A0190(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d1w, d2w, d3w;
    uint32_t a1;
    uint8_t d0b;
    int rc;

    switch (r->pc) {
    case 0x000A02CAu:
        goto L_0A02CA;
    default:
        break;
    }

    if (rd16(m, 0x0041F76Cu) == 1u) {               /* 0x0A0190 cmpi.w #$1, $41f76c.l */
        r->pc = 0x000A070Cu;                        /* 0x0A0198 beq.w $a070c */
        return 0;
    }

    if ((rd8(m, 0x00407955u) & 0x10u) != 0u) {      /* 0x0A019C btst.b #$4, $407955.l */
        goto L_0A0224;                              /* 0x0A01A4 bne.b $a0224 */
    }
    if ((rd8(m, 0x00407959u) & 0x10u) != 0u) {      /* 0x0A01A6 btst.b #$4, $407959.l */
        goto L_0A0224;                              /* 0x0A01AE bne.b $a0224 */
    }
    if ((rd8(m, 0x00407955u) & 0x01u) != 0u) {      /* 0x0A01B0 btst.b #$0, $407955.l */
        goto L_0A0200;                              /* 0x0A01B8 bne.b $a0200 */
    }
    if ((rd8(m, 0x00407959u) & 0x01u) != 0u) {      /* 0x0A01BA btst.b #$0, $407959.l */
        goto L_0A0200;                              /* 0x0A01C2 bne.b $a0200 */
    }
    if ((rd8(m, 0x00407955u) & 0x02u) != 0u) {      /* 0x0A01C4 btst.b #$1, $407955.l */
        goto L_0A0212;                              /* 0x0A01CC bne.b $a0212 */
    }
    if ((rd8(m, 0x00407959u) & 0x02u) != 0u) {      /* 0x0A01CE btst.b #$1, $407959.l */
        goto L_0A0212;                              /* 0x0A01D6 bne.b $a0212 */
    }

L_0A01D8:
    d0w = rd16(m, 0x0041F774u);
    if (d0w == 0u) {                                /* 0x0A01D8 cmpi.w #$0, $41f774.l */
        r->pc = 0x000A05E6u;                        /* 0x0A01E0 beq.w $a05e6 */
        return 0;
    }
    if (d0w == 1u) {                                /* 0x0A01E4 cmpi.w #$1, $41f774.l */
        r->pc = 0x000A0582u;                        /* 0x0A01EC beq.w $a0582 */
        return 0;
    }
    if (d0w == 2u) {                                /* 0x0A01F0 cmpi.w #$2, $41f774.l */
        r->pc = 0x000A04F6u;                        /* 0x0A01F8 beq.w $a04f6 */
        return 0;
    }
    r->pc = 0x000A0626u;                            /* 0x0A01FC bra.w $a0626 */
    return 0;

L_0A0200:
    wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) - 1u)); /* 0x0A0200 subi.w #$1, $41f774.l */
    wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) & 3u)); /* 0x0A0208 andi.w #$3, $41f774.l */
    goto L_0A01D8;                                  /* 0x0A0210 bra.b $a01d8 */

L_0A0212:
    wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0A0212 addi.w #$1, $41f774.l */
    wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) & 3u)); /* 0x0A021A andi.w #$3, $41f774.l */
    goto L_0A01D8;                                  /* 0x0A0222 bra.b $a01d8 */

L_0A0224:
    wr8(m, 0x0040AFD0u, rd8(m, 0x0041F87Bu));       /* 0x0A0224 move.b $41f87b.l, $40afd0.l */
    wr16(m, 0x0040B05Cu, rd16(m, 0x0041F820u));     /* 0x0A022E move.w $41f820.l, $40b05c.l */
    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A0238..0x0A0240 cmpi.b #$1, $41f85e.l ; bne.b $a0266 */
        d0w = rd16(m, 0x0041F818u);                 /* 0x0A0242 move.w $41f818.l, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr8(m, 0x0041F858u, (uint8_t)d0w);          /* 0x0A0248 move.b d0, $41f858.l */
        wr16(m, 0x0041F776u, rd16(m, 0x0041F81Au)); /* 0x0A024E move.w $41f81a.l, $41f776.l */
        d0w = rd16(m, 0x0041F81Au);                 /* 0x0A0258 move.w $41f81a.l, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr8(m, 0x0041F859u, (uint8_t)d0w);          /* 0x0A025E move.b d0, $41f859.l */
        goto L_0A0288;                              /* 0x0A0264 bra.b $a0288 */
    } else {
        d0w = rd16(m, 0x0041F818u);                 /* 0x0A0266 move.w $41f818.l, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr8(m, 0x0041F859u, (uint8_t)d0w);          /* 0x0A026C move.b d0, $41f859.l */
        wr16(m, 0x0041F776u, rd16(m, 0x0041F81Au)); /* 0x0A0272 move.w $41f81a.l, $41f776.l */
        d0w = rd16(m, 0x0041F81Au);                 /* 0x0A027C move.w $41f81a.l, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr8(m, 0x0041F858u, (uint8_t)d0w);          /* 0x0A0282 move.b d0, $41f858.l */
    }

L_0A0288:
    wr16(m, 0x0041F772u, 0u);                       /* 0x0A0288 move.w #$0, $41f772.l */
    wr16(m, 0x0041F774u, 0u);                       /* 0x0A0290 clr.w $41f774.l */
    wr16(m, 0x0041F7DAu, 0u);                       /* 0x0A0296 clr.w $41f7da.l */
    if (rd16(m, 0x0041F820u) == 0u) {               /* 0x0A029C..0x0A02A2 tst.w $41f820.l ; bne.b $a02b2 */
        if (rd16(m, 0x0041F81Au) < 3u) {            /* 0x0A02A4 cmpi.w #$3, $41f81a.l */
            r->pc = 0x000A1AB6u;                    /* 0x0A02AC bcs.w $a1ab6 */
            return 0;
        }
        goto L_0A02BE;                              /* 0x0A02B0 bra.b $a02be */
    } else {
        if (rd16(m, 0x0041F81Au) != 0x000Au) {      /* 0x0A02B2 cmpi.w #$a, $41f81a.l */
            r->pc = 0x000A1AB6u;                    /* 0x0A02BA bne.w $a1ab6 */
            return 0;
        }
    }

L_0A02BE:
    wr16(m, 0x0041F772u, 0x001Eu);                  /* 0x0A02BE move.w #$1e, $41f772.l */
    r->pc = 0x000A1AB6u;                            /* 0x0A02C6 bra.w $a1ab6 */
    return 0;

L_0A02CA:
    /* Draw MY CHARA line */
    a1 = 0x000A04AAu;                               /* 0x0A02CA lea.l $a04aa.l, a1 */
    d1w = rd16(m, a1);                              /* 0x0A02D0 move.w (a1)+, d1 */
    a1 += 2u;
    d2w = rd16(m, a1);                              /* 0x0A02D2 move.w (a1)+, d2 */
    a1 += 2u;
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, r->d[2]);                       /* 0x0A02D4 movem.l d1-d2, -(a7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, 0x000A02DEu);                   /* 0x0A02D8 jsr $a9bf8.l */
    if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;

    a1 = 0x000A04E0u;                               /* 0x0A02DE lea.l $a04e0.l, a1 */
    r->a[1] = a1;
    d0w = rd16(m, 0x0041F818u);                     /* 0x0A02E4 move.w $41f818.l, d0 */
    d0w = (uint16_t)(d0w + 1u);                     /* 0x0A02EA addi.w #$1, d0 */
    d0b = rd8(m, a1 + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0A02EE move.b (a1, d0.w), d0 */
    r->d[0] = (set_word(r->d[0], d0w) & 0xFFFFFF00u) | d0b;
    r->d[1] &= 0xFFFF0000u;                         /* 0x0A02F2 move.w #$0, d1 */
    push_long(m, r, 0x000A02FCu);                   /* 0x0A02F6 jsr $a9326.l */
    if ((rc = Pb_0A9326(m, r)) < 0) return rc;

    r->d[1] = rd32(m, r->a[7]);                     /* 0x0A02FC movem.l (a7)+, d1-d2 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    d1w = (uint16_t)((uint16_t)r->d[1] + 0x0068u);  /* 0x0A0300 addi.w #$68, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    d3w = 0x0126u;                                  /* 0x0A0304 move.w #$126, d3 */
    if (rd16(m, 0x0041F774u) == 1u) {               /* 0x0A0308..0x0A0310 cmpi.w #$1, $41f774.l ; bne.b $a0316 */
        d3w = 0x0125u;                              /* 0x0A0312 move.w #$125, d3 */
    }
    r->d[3] = set_word(r->d[3], d3w);
    push_word(m, r, 0u);                            /* 0x0A0316 move.w #$0, -(a7) */
    push_word(m, r, d3w);                           /* 0x0A031A move.w d3, -(a7) */
    push_word(m, r, (uint16_t)r->d[2]);             /* 0x0A031C move.w d2, -(a7) */
    push_word(m, r, d1w);                           /* 0x0A031E move.w d1, -(a7) */
    push_word(m, r, 0u);                            /* 0x0A0320 move.w #$0, -(a7) */
    push_long(m, r, r->a[1]);                       /* 0x0A0324 move.l a1, -(a7) */
    push_long(m, r, 0x000A032Cu);                   /* 0x0A0326 jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 0x0Eu;                               /* 0x0A032C lea.l $e(a7), a7 */

    /* Draw PLAY STAGE line */
    a1 = 0x000A04BCu;                               /* 0x0A0330 lea.l $a04bc.l, a1 */
    d1w = rd16(m, a1);                              /* 0x0A0336 move.w (a1)+, d1 */
    a1 += 2u;
    d2w = rd16(m, a1);                              /* 0x0A0338 move.w (a1)+, d2 */
    a1 += 2u;
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, r->d[2]);                       /* 0x0A033A movem.l d1-d2, -(a7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, 0x000A0344u);                   /* 0x0A033E jsr $a9bf8.l */
    if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;

    a1 = 0x000A04E0u;                               /* 0x0A0344 lea.l $a04e0.l, a1 */
    r->a[1] = a1;
    d0w = rd16(m, 0x0041F81Au);                     /* 0x0A034A move.w $41f81a.l, d0 */
    d0w = (uint16_t)(d0w + 1u);                     /* 0x0A0350 addi.w #$1, d0 */
    d0b = rd8(m, a1 + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0A0354 move.b (a1, d0.w), d0 */
    r->d[0] = (set_word(r->d[0], d0w) & 0xFFFFFF00u) | d0b;
    if (d0b == 0x3Fu) {                             /* 0x0A0358..0x0A035C cmpi.b #$3f, d0 ; bne.b $a0374 */
        r->a[1] = 0x000A04F2u;                      /* 0x0A035E lea.l $a04f2.l, a1 */
        r->d[1] = rd32(m, r->a[7]);                 /* 0x0A0364 movem.l (a7)+, d1-d2 */
        r->d[2] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        d1w = (uint16_t)((uint16_t)r->d[1] + 0x0068u); /* 0x0A0368 addi.w #$68, d1 */
        r->d[1] = set_word(r->d[1], d1w);
        push_long(m, r, 0x000A0372u);               /* 0x0A036C jsr $a9bf8.l */
        if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;
        goto L_0A03CE;                              /* 0x0A0372 bra.b $a03ce */
    }
    if (d0b == 0x21u) {                             /* 0x0A0374..0x0A0378 cmpi.b #$21, d0 ; bne.b $a0390 */
        r->a[1] = 0x000A04EEu;                      /* 0x0A037A lea.l $a04ee.l, a1 */
        r->d[1] = rd32(m, r->a[7]);                 /* 0x0A0380 movem.l (a7)+, d1-d2 */
        r->d[2] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        d1w = (uint16_t)((uint16_t)r->d[1] + 0x0068u); /* 0x0A0384 addi.w #$68, d1 */
        r->d[1] = set_word(r->d[1], d1w);
        push_long(m, r, 0x000A038Eu);               /* 0x0A0388 jsr $a9bf8.l */
        if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;
        goto L_0A03CE;                              /* 0x0A038E bra.b $a03ce */
    }
    r->d[1] &= 0xFFFF0000u;                         /* 0x0A0390 move.w #$0, d1 */
    push_long(m, r, 0x000A039Au);                   /* 0x0A0394 jsr $a9326.l */
    if ((rc = Pb_0A9326(m, r)) < 0) return rc;

    r->d[1] = rd32(m, r->a[7]);                     /* 0x0A039A movem.l (a7)+, d1-d2 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    d1w = (uint16_t)((uint16_t)r->d[1] + 0x0068u);  /* 0x0A039E addi.w #$68, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    d3w = 0x0126u;                                  /* 0x0A03A2 move.w #$126, d3 */
    if (rd16(m, 0x0041F774u) == 2u) {               /* 0x0A03A6..0x0A03AE cmpi.w #$2, $41f774.l ; bne.b $a03b4 */
        d3w = 0x0125u;                              /* 0x0A03B0 move.w #$125, d3 */
    }
    r->d[3] = set_word(r->d[3], d3w);
    push_word(m, r, 0u);                            /* 0x0A03B4 move.w #$0, -(a7) */
    push_word(m, r, d3w);                           /* 0x0A03B8 move.w d3, -(a7) */
    push_word(m, r, (uint16_t)r->d[2]);             /* 0x0A03BA move.w d2, -(a7) */
    push_word(m, r, d1w);                           /* 0x0A03BC move.w d1, -(a7) */
    push_word(m, r, 0u);                            /* 0x0A03BE move.w #$0, -(a7) */
    push_long(m, r, r->a[1]);                       /* 0x0A03C2 move.l a1, -(a7) */
    push_long(m, r, 0x000A03CAu);                   /* 0x0A03C4 jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 0x0Eu;                               /* 0x0A03CA lea.l $e(a7), a7 */

L_0A03CE:
    /* Draw URA SWITCH line */
    a1 = 0x000A0498u;                               /* 0x0A03CE lea.l $a0498.l, a1 */
    d1w = rd16(m, a1);                              /* 0x0A03D4 move.w (a1)+, d1 */
    a1 += 2u;
    d2w = rd16(m, a1);                              /* 0x0A03D6 move.w (a1)+, d2 */
    a1 += 2u;
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, r->d[2]);                       /* 0x0A03D8 movem.l d1-d2, -(a7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, 0x000A03E2u);                   /* 0x0A03DC jsr $a9bf8.l */
    if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;

    a1 = 0x000A04E0u;                               /* 0x0A03E2 lea.l $a04e0.l, a1 */
    r->a[1] = a1;
    d0w = rd8(m, 0x0041F87Bu);                      /* 0x0A03E8..0x0A03EA moveq #$0, d0 ; move.b $41f87b.l, d0 */
    d0b = rd8(m, a1 + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0A03F0 move.b (a1, d0.w), d0 */
    r->d[0] = (uint32_t)d0b;
    r->d[1] &= 0xFFFF0000u;                         /* 0x0A03F4 move.w #$0, d1 */
    push_long(m, r, 0x000A03FEu);                   /* 0x0A03F8 jsr $a9326.l */
    if ((rc = Pb_0A9326(m, r)) < 0) return rc;

    r->d[1] = rd32(m, r->a[7]);                     /* 0x0A03FE movem.l (a7)+, d1-d2 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    d1w = (uint16_t)((uint16_t)r->d[1] + 0x0068u);  /* 0x0A0402 addi.w #$68, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    d3w = 0x0126u;                                  /* 0x0A0406 move.w #$126, d3 */
    if (rd16(m, 0x0041F774u) == 0u) {               /* 0x0A040A..0x0A0412 cmpi.w #$0, $41f774.l ; bne.b $a0418 */
        d3w = 0x0125u;                              /* 0x0A0414 move.w #$125, d3 */
    }
    r->d[3] = set_word(r->d[3], d3w);
    push_word(m, r, 0u);                            /* 0x0A0418 move.w #$0, -(a7) */
    push_word(m, r, d3w);                           /* 0x0A041C move.w d3, -(a7) */
    push_word(m, r, (uint16_t)r->d[2]);             /* 0x0A041E move.w d2, -(a7) */
    push_word(m, r, d1w);                           /* 0x0A0420 move.w d1, -(a7) */
    push_word(m, r, 0u);                            /* 0x0A0422 move.w #$0, -(a7) */
    push_long(m, r, r->a[1]);                       /* 0x0A0426 move.l a1, -(a7) */
    push_long(m, r, 0x000A042Eu);                   /* 0x0A0428 jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 0x0Eu;                               /* 0x0A042E lea.l $e(a7), a7 */

    /* Draw GAME LEVEL line */
    a1 = 0x000A04CEu;                               /* 0x0A0432 lea.l $a04ce.l, a1 */
    d1w = rd16(m, a1);                              /* 0x0A0438 move.w (a1)+, d1 */
    a1 += 2u;
    d2w = rd16(m, a1);                              /* 0x0A043A move.w (a1)+, d2 */
    a1 += 2u;
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, r->d[2]);                       /* 0x0A043C movem.l d1-d2, -(a7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, 0x000A0446u);                   /* 0x0A0440 jsr $a9bf8.l */
    if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;

    a1 = 0x000A04E0u;                               /* 0x0A0446 lea.l $a04e0.l, a1 */
    r->a[1] = a1;
    d0w = rd16(m, 0x0041F820u);                     /* 0x0A044C move.w $41f820.l, d0 */
    d0b = rd8(m, a1 + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0A0452 move.b (a1, d0.w), d0 */
    r->d[0] = (set_word(r->d[0], d0w) & 0xFFFFFF00u) | d0b;
    r->d[1] &= 0xFFFF0000u;                         /* 0x0A0456 move.w #$0, d1 */
    push_long(m, r, 0x000A0460u);                   /* 0x0A045A jsr $a9326.l */
    if ((rc = Pb_0A9326(m, r)) < 0) return rc;

    r->d[1] = rd32(m, r->a[7]);                     /* 0x0A0460 movem.l (a7)+, d1-d2 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    d1w = (uint16_t)((uint16_t)r->d[1] + 0x0068u);  /* 0x0A0464 addi.w #$68, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    d3w = 0x0126u;                                  /* 0x0A0468 move.w #$126, d3 */
    if (rd16(m, 0x0041F774u) == 3u) {               /* 0x0A046C..0x0A0474 cmpi.w #$3, $41f774.l ; bne.b $a047a */
        d3w = 0x0125u;                              /* 0x0A0476 move.w #$125, d3 */
    }
    r->d[3] = set_word(r->d[3], d3w);
    push_word(m, r, 0u);                            /* 0x0A047A move.w #$0, -(a7) */
    push_word(m, r, d3w);                           /* 0x0A047E move.w d3, -(a7) */
    push_word(m, r, (uint16_t)r->d[2]);             /* 0x0A0480 move.w d2, -(a7) */
    push_word(m, r, d1w);                           /* 0x0A0482 move.w d1, -(a7) */
    push_word(m, r, 0u);                            /* 0x0A0484 move.w #$0, -(a7) */
    push_long(m, r, r->a[1]);                       /* 0x0A0488 move.l a1, -(a7) */
    push_long(m, r, 0x000A0490u);                   /* 0x0A048A jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 0x0Eu;                               /* 0x0A0490 lea.l $e(a7), a7 */

    r->pc = 0x000A0682u;                            /* 0x0A0494 bra.w $a0682 */
    return 0;
}
