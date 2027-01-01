/* ROM 0x0A05E6: debug/stage-select menu sub-handlers (URA SWITCH toggle, GAME LEVEL selector, redraw, input/start dispatch, and sprite text rendering). */
#include "pb_auto.h"

/* Draw a labeled menu row header via Pb_0A9BF8, saving (D1, D2) across the call. */
static int draw_menu_header(const f3mem_t *m, f3regs_t *r, uint32_t hdr_addr, uint32_t ret_bf8)
{
    uint16_t d1w = rd16(m, hdr_addr);
    uint16_t d2w = rd16(m, hdr_addr + 2u);

    r->a[1] = hdr_addr + 4u;
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, ret_bf8);
    return Pb_0A9BF8(m, r);
}

/* Pop (D1, D2), offset X by 0x70, and draw special string via Pb_0A9BF8. */
static int draw_menu_special(const f3mem_t *m, f3regs_t *r, uint32_t str_addr, uint32_t ret_bf8)
{
    uint16_t d1w;

    r->a[1] = str_addr;
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    d1w = (uint16_t)((uint16_t)r->d[1] + 0x0070u);
    r->d[1] = set_word(r->d[1], d1w);
    push_long(m, r, ret_bf8);
    return Pb_0A9BF8(m, r);
}

/* Look up character sprite via Pb_0A9326, pop (D1, D2), and offset X by 0x68. */
static int draw_menu_char_prep(const f3mem_t *m, f3regs_t *r, uint32_t ret_9326)
{
    uint16_t d1w;
    int rc;

    r->d[1] = set_word(r->d[1], 0u);
    push_long(m, r, ret_9326);
    rc = Pb_0A9326(m, r);
    if (rc < 0) {
        return rc;
    }
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    d1w = (uint16_t)((uint16_t)r->d[1] + 0x0068u);
    r->d[1] = set_word(r->d[1], d1w);
    return 0;
}

/* Push sprite arguments with palette D3.w and draw via Pb_002A70. */
static int draw_menu_char_emit(const f3mem_t *m, f3regs_t *r, uint16_t d3w, uint32_t ret_2a70)
{
    int rc;

    r->d[3] = set_word(r->d[3], d3w);
    push_word(m, r, 0u);
    push_word(m, r, d3w);
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, (uint16_t)r->d[1]);
    push_word(m, r, 0u);
    push_long(m, r, r->a[1]);
    push_long(m, r, ret_2a70);
    rc = Pb_002A70(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 0x0Eu;
    return 0;
}

int Pb_0A05E6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d3w;
    int rc;

    switch (r->pc) {
    case 0x000A0626u: goto L_0A0626;
    case 0x000A0682u: goto L_0A0682;
    case 0x000A070Cu: goto L_0A070C;
    case 0x000A0820u: goto L_0A0820;
    default: break;
    }

    /* URA SWITCH toggle handler ($0A05E6..$0A0622, exits to $0A02CA). */
    if ((rd8(m, 0x00407955u) & 0x08u) != 0u) {      /* 0x0A05E6..0x0A05EE btst #$3,$407955 ; bne $a0612 */
        goto L_0A0612;
    }
    if ((rd8(m, 0x00407959u) & 0x08u) != 0u) {      /* 0x0A05F0..0x0A05F8 btst #$3,$407959 ; bne $a0612 */
        goto L_0A0612;
    }
    if ((rd8(m, 0x00407955u) & 0x04u) != 0u) {      /* 0x0A05FA..0x0A0602 btst #$2,$407955 ; bne $a0612 */
        goto L_0A0612;
    }
    if ((rd8(m, 0x00407959u) & 0x04u) != 0u) {      /* 0x0A0604..0x0A060C btst #$2,$407959 ; bne $a0612 */
        goto L_0A0612;
    }
    goto L_0A0622;                                  /* 0x0A060E bra.w $a0622 */

L_0A0612:
    wr8(m, 0x0041F87Bu, (uint8_t)(rd8(m, 0x0041F87Bu) + 1u)); /* 0x0A0612 addi.b #$1, $41f87b.l */
    wr8(m, 0x0041F87Bu, (uint8_t)(rd8(m, 0x0041F87Bu) & 1u)); /* 0x0A061A andi.b #$1, $41f87b.l */
L_0A0622:
    r->pc = 0x000A02CAu;                            /* 0x0A0622 bra.w $a02ca */
    return 0;

    /* GAME LEVEL (0..2) selector handler ($0A0626..$0A0680, exits to $0A02CA). */
L_0A0626:
    if ((rd8(m, 0x00407955u) & 0x08u) != 0u) {      /* 0x0A0626..0x0A062E btst #$3,$407955 ; bne $a0652 */
        goto L_0A0652;
    }
    if ((rd8(m, 0x00407959u) & 0x08u) != 0u) {      /* 0x0A0630..0x0A0638 btst #$3,$407959 ; bne $a0652 */
        goto L_0A0652;
    }
    if ((rd8(m, 0x00407955u) & 0x04u) != 0u) {      /* 0x0A063A..0x0A0642 btst #$2,$407955 ; bne $a066e */
        goto L_0A066E;
    }
    if ((rd8(m, 0x00407959u) & 0x04u) != 0u) {      /* 0x0A0644..0x0A064C btst #$2,$407959 ; bne $a066e */
        goto L_0A066E;
    }
    goto L_0A066A;                                  /* 0x0A064E bra.w $a066a */

L_0A0652:
    d0w = (uint16_t)(rd16(m, 0x0041F820u) + 1u);    /* 0x0A0652 addi.w #$1, $41f820.l */
    wr16(m, 0x0041F820u, d0w);
    if (d0w < 3u) {                                 /* 0x0A065A..0x0A0662 cmpi.w #$3,$41f820 ; bcs $a066a */
        goto L_0A066A;
    }
    wr16(m, 0x0041F820u, 0u);                       /* 0x0A0664 clr.w $41f820.l */
L_0A066A:
    r->pc = 0x000A02CAu;                            /* 0x0A066A bra.w $a02ca */
    return 0;

L_0A066E:
    d0w = rd16(m, 0x0041F820u);                     /* 0x0A066E..0x0A0676 subi.w #$1,$41f820 ; bcc $a066a */
    wr16(m, 0x0041F820u, (uint16_t)(d0w - 1u));
    if (d0w != 0u) {
        goto L_0A066A;
    }
    wr16(m, 0x0041F820u, 2u);                       /* 0x0A0678 move.w #$2, $41f820.l */
    goto L_0A066A;                                  /* 0x0A0680 bra.b $a066a */

    /* Draw both player playfields and HUD for menu preview ($0A0682..$0A070A), then rts. */
L_0A0682:
    push_long(m, r, 0x000A0688u); if ((rc = Pb_08C92A(m, r)) < 0) return rc; /* 0x0A0682 jsr $8c92a.l */
    push_long(m, r, 0x000A068Eu); if ((rc = Pb_0A905C(m, r)) < 0) return rc; /* 0x0A0688 jsr $a905c.l */
    push_long(m, r, 0x000A0694u); if ((rc = Pb_0A81E8(m, r)) < 0) return rc; /* 0x0A068E jsr $a81e8.l */
    push_long(m, r, 0x000A069Au); if ((rc = Pb_0A875E(m, r)) < 0) return rc; /* 0x0A0694 jsr $a875e.l */
    push_long(m, r, 0x000A06A0u); if ((rc = Pb_0AFEA6(m, r)) < 0) return rc; /* 0x0A069A jsr $afea6.l */
    push_long(m, r, 0x000A06A6u); if ((rc = Pb_0B2362(m, r)) < 0) return rc; /* 0x0A06A0 jsr $b2362.l */
    push_long(m, r, 0x000A06ACu); if ((rc = Pb_0B06AE(m, r)) < 0) return rc; /* 0x0A06A6 jsr $b06ae.l */
    push_long(m, r, 0x000A06B2u); if ((rc = Pb_0A8FC4(m, r)) < 0) return rc; /* 0x0A06AC jsr $a8fc4.l */
    push_long(m, r, 0x000A06B8u); if ((rc = Pb_0B462E(m, r)) < 0) return rc; /* 0x0A06B2 jsr $b462e.l */
    push_long(m, r, 0x000A06BEu); if ((rc = Pb_0A8436(m, r)) < 0) return rc; /* 0x0A06B8 jsr $a8436.l */
    push_long(m, r, 0x000A06C4u); if ((rc = Pb_0A829E(m, r)) < 0) return rc; /* 0x0A06BE jsr $a829e.l */
    push_long(m, r, 0x000A06CAu); if ((rc = Pb_0A875E(m, r)) < 0) return rc; /* 0x0A06C4 jsr $a875e.l */
    push_long(m, r, 0x000A06D0u); if ((rc = Pb_0AFEA6(m, r)) < 0) return rc; /* 0x0A06CA jsr $afea6.l */
    push_long(m, r, 0x000A06D6u); if ((rc = Pb_0B2362(m, r)) < 0) return rc; /* 0x0A06D0 jsr $b2362.l */
    push_long(m, r, 0x000A06DCu); if ((rc = Pb_0B06AE(m, r)) < 0) return rc; /* 0x0A06D6 jsr $b06ae.l */
    push_long(m, r, 0x000A06E2u); if ((rc = Pb_0A8FC4(m, r)) < 0) return rc; /* 0x0A06DC jsr $a8fc4.l */
    push_long(m, r, 0x000A06E8u); if ((rc = Pb_0B462E(m, r)) < 0) return rc; /* 0x0A06E2 jsr $b462e.l */
    push_long(m, r, 0x000A06EEu); if ((rc = Pb_0A8474(m, r)) < 0) return rc; /* 0x0A06E8 jsr $a8474.l */
    push_long(m, r, 0x000A06F4u); if ((rc = Pb_0AA012(m, r)) < 0) return rc; /* 0x0A06EE jsr $aa012.l */
    push_long(m, r, 0x000A06FAu); if ((rc = Pb_0AADEC(m, r)) < 0) return rc; /* 0x0A06F4 jsr $aadec.l */
    push_long(m, r, 0x000A0700u); if ((rc = Pb_0A8584(m, r)) < 0) return rc; /* 0x0A06FA jsr $a8584.l */
    push_long(m, r, 0x000A0706u); if ((rc = Pb_0A1C40(m, r)) < 0) return rc; /* 0x0A0700 jsr $a1c40.l */
    push_long(m, r, 0x000A070Au); if ((rc = Pb_0A2D66(m, r)) < 0) return rc; /* 0x0A0706 bsr.w $a2d66 */
    r->pc = 0x000A070Au;                            /* 0x0A070A rts */
    return 0;

    /* Menu row navigation / confirm handler ($0A070C..$0A081C). */
L_0A070C:
    if ((rd8(m, 0x00407955u) & 0x10u) != 0u) {      /* 0x0A070C..0x0A0714 btst #$4,$407955 ; bne $a0794 */
        goto L_0A0794;
    }
    if ((rd8(m, 0x00407959u) & 0x10u) != 0u) {      /* 0x0A0716..0x0A071E btst #$4,$407959 ; bne $a0794 */
        goto L_0A0794;
    }
    if ((rd8(m, 0x00407955u) & 0x01u) != 0u) {      /* 0x0A0720..0x0A0728 btst #$0,$407955 ; bne $a0770 */
        goto L_0A0770;
    }
    if ((rd8(m, 0x00407959u) & 0x01u) != 0u) {      /* 0x0A072A..0x0A0732 btst #$0,$407959 ; bne $a0770 */
        goto L_0A0770;
    }
    if ((rd8(m, 0x00407955u) & 0x02u) != 0u) {      /* 0x0A0734..0x0A073C btst #$1,$407955 ; bne $a0782 */
        goto L_0A0782;
    }
    if ((rd8(m, 0x00407959u) & 0x02u) != 0u) {      /* 0x0A073E..0x0A0746 btst #$1,$407959 ; bne $a0782 */
        goto L_0A0782;
    }

L_0A0748:
    d0w = rd16(m, 0x0041F774u);
    if (d0w == 0u) {                                /* 0x0A0748..0x0A0750 cmpi.w #0,$41f774 ; beq $a0bbe */
        r->pc = 0x000A0BBEu;
        return 0;
    }
    if (d0w == 1u) {                                /* 0x0A0754..0x0A075C cmpi.w #1,$41f774 ; beq $a0b50 */
        r->pc = 0x000A0B50u;
        return 0;
    }
    if (d0w == 2u) {                                /* 0x0A0760..0x0A0768 cmpi.w #2,$41f774 ; beq $a0aa6 */
        r->pc = 0x000A0AA6u;
        return 0;
    }
    r->pc = 0x000A0BFEu;                            /* 0x0A076C bra.w $a0bfe */
    return 0;

L_0A0770:
    wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) - 1u)); /* 0x0A0770 subi.w #$1, $41f774.l */
    wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) & 3u));  /* 0x0A0778 andi.w #$3, $41f774.l */
    goto L_0A0748;                                  /* 0x0A0780 bra.b $a0748 */

L_0A0782:
    wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0A0782 addi.w #$1, $41f774.l */
    wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) & 3u));  /* 0x0A078A andi.w #$3, $41f774.l */
    goto L_0A0748;                                  /* 0x0A0792 bra.b $a0748 */

L_0A0794:
    d0w = rd16(m, 0x0041F818u);                     /* 0x0A0794 move.w $41f818.l, d0 */
    d0w = rd16(m, 0x000A09EAu + (uint32_t)(int32_t)(int16_t)d0w * 2u); /* 0x0A079A move.w $24e(pc, d0.w*2), d0 */
    (void)0;                                        /* 0x0A07A0 nop */
    d0w = (uint16_t)(d0w + rd16(m, 0x0041F81Au));    /* 0x0A07A2 add.w $41f81a.l, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, 0x0041F81Cu, d0w);                      /* 0x0A07A8 move.w d0, $41f81c.l */
    wr16(m, 0x0040B05Cu, rd16(m, 0x0041F820u));     /* 0x0A07AE move.w $41f820.l, $40b05c.l */
    wr16(m, 0x0041F77Eu, rd16(m, 0x0041F818u));     /* 0x0A07B8 move.w $41f818.l, $41f77e.l */
    wr16(m, 0x0041F780u, rd16(m, 0x0041F81Au));     /* 0x0A07C2 move.w $41f81a.l, $41f780.l */
    wr16(m, 0x0041F776u, rd16(m, 0x0041F81Cu));     /* 0x0A07CC move.w $41f81c.l, $41f776.l */
    wr8(m, 0x0040AFD0u, rd8(m, 0x0041F87Bu));       /* 0x0A07D6 move.b $41f87b.l, $40afd0.l */
    wr16(m, 0x0041F772u, 0u);                       /* 0x0A07E0 move.w #$0, $41f772.l */
    wr16(m, 0x0041F774u, 0u);                       /* 0x0A07E8 clr.w $41f774.l */
    wr16(m, 0x0041F7DAu, 0u);                       /* 0x0A07EE clr.w $41f7da.l */
    if (rd16(m, 0x0041F820u) != 0u) {               /* 0x0A07F4..0x0A07FA tst.w $41f820 ; bne $a0808 */
        if (rd16(m, 0x0041F818u) != 0x001Bu) {      /* 0x0A0808..0x0A0810 cmpi.w #$1b,$41f818 ; bne $a0c98 */
            r->pc = 0x000A0C98u;
            return 0;
        }
    } else if (rd16(m, 0x0041F818u) == 0u) {        /* 0x0A07FC..0x0A0802 tst.w $41f818 ; bne $a0814 */
        r->pc = 0x000A0C98u;                        /* 0x0A0804 bra.w $a0c98 */
        return 0;
    }
    wr16(m, 0x0041F772u, 0x001Eu);                  /* 0x0A0814 move.w #$1e, $41f772.l */
    r->pc = 0x000A0C98u;                            /* 0x0A081C bra.w $a0c98 */
    return 0;

    /* Render ZONE NUMBER / ZONE STAGE / URA SWITCH / GAME LEVEL menu rows ($0A0820..$0A09E6). */
L_0A0820:
    if ((rc = draw_menu_header(m, r, 0x000A0A3Au, 0x000A0834u)) < 0) return rc; /* 0x0A0820..0x0A082E */
    r->a[1] = 0x000A0A70u;                          /* 0x0A0834 lea.l $a0a70.l, a1 */
    d0w = rd16(m, 0x0041F818u);                     /* 0x0A083A move.w $41f818.l, d0 */
    r->d[0] = (set_word(r->d[0], d0w) & 0xFFFFFF00u) | rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0A0840 */
    if ((uint8_t)r->d[0] == 0x3Fu) {                /* 0x0A0844..0x0A0848 cmpi.b #$3f,d0 ; bne $a0860 */
        if ((rc = draw_menu_special(m, r, 0x000A0A9Au, 0x000A085Eu)) < 0) return rc; /* 0x0A084A..0x0A085E */
        goto L_0A08BA;
    }
    if ((uint8_t)r->d[0] == 0x21u) {                /* 0x0A0860..0x0A0864 cmpi.b #$21,d0 ; bne $a087c */
        if ((rc = draw_menu_special(m, r, 0x000A0AA2u, 0x000A087Au)) < 0) return rc; /* 0x0A0866..0x0A087A */
        goto L_0A08BA;
    }
    if ((rc = draw_menu_char_prep(m, r, 0x000A0886u)) < 0) return rc; /* 0x0A087C..0x0A088A */
    d3w = 0x0126u;                                  /* 0x0A088E..0x0A089A */
    if (rd16(m, 0x0041F774u) == 1u) {
        d3w = 0x0125u;                              /* 0x0A089C move.w #$125, d3 */
    }
    if ((rc = draw_menu_char_emit(m, r, d3w, 0x000A08B6u)) < 0) return rc; /* 0x0A08A0..0x0A08B6 */

L_0A08BA:
    if ((rc = draw_menu_header(m, r, 0x000A0A4Cu, 0x000A08CEu)) < 0) return rc; /* 0x0A08BA..0x0A08C8 */
    r->a[1] = 0x000A0A8Eu;                          /* 0x0A08CE..0x0A08DE */
    d0w = (uint16_t)(rd16(m, 0x0041F81Au) + 1u);
    r->d[0] = (set_word(r->d[0], d0w) & 0xFFFFFF00u) | rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d0w);
    if ((rc = draw_menu_char_prep(m, r, 0x000A08ECu)) < 0) return rc; /* 0x0A08E2..0x0A08F0 */
    d3w = 0x0126u;                                  /* 0x0A08F4..0x0A0900 */
    if (rd16(m, 0x0041F774u) == 2u) {
        d3w = 0x0125u;                              /* 0x0A0902 move.w #$125, d3 */
    }
    if ((rc = draw_menu_char_emit(m, r, d3w, 0x000A091Cu)) < 0) return rc; /* 0x0A0906..0x0A091C */

    if ((rc = draw_menu_header(m, r, 0x000A0A28u, 0x000A0934u)) < 0) return rc; /* 0x0A0920..0x0A092E */
    r->a[1] = 0x000A0A8Eu;                          /* 0x0A0934..0x0A0942 */
    d0w = rd8(m, 0x0041F87Bu);
    r->d[0] = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d0w);
    if ((rc = draw_menu_char_prep(m, r, 0x000A0950u)) < 0) return rc; /* 0x0A0946..0x0A0954 */
    d3w = 0x0126u;                                  /* 0x0A0958..0x0A0964 */
    if (rd16(m, 0x0041F774u) == 0u) {
        d3w = 0x0125u;                              /* 0x0A0966 move.w #$125, d3 */
    }
    if ((rc = draw_menu_char_emit(m, r, d3w, 0x000A0980u)) < 0) return rc; /* 0x0A096A..0x0A0980 */

    if ((rc = draw_menu_header(m, r, 0x000A0A5Eu, 0x000A0998u)) < 0) return rc; /* 0x0A0984..0x0A0992 */
    r->a[1] = 0x000A0A8Eu;                          /* 0x0A0998..0x0A09A4 */
    d0w = rd16(m, 0x0041F820u);
    r->d[0] = (set_word(r->d[0], d0w) & 0xFFFFFF00u) | rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d0w);
    if ((rc = draw_menu_char_prep(m, r, 0x000A09B2u)) < 0) return rc; /* 0x0A09A8..0x0A09B6 */
    d3w = 0x0126u;                                  /* 0x0A09BA..0x0A09C6 */
    if (rd16(m, 0x0041F774u) == 3u) {
        d3w = 0x0125u;                              /* 0x0A09C8 move.w #$125, d3 */
    }
    if ((rc = draw_menu_char_emit(m, r, d3w, 0x000A09E2u)) < 0) return rc; /* 0x0A09CC..0x0A09E2 */

    r->pc = 0x000A0C5Au;                            /* 0x0A09E6 bra.w $a0c5a */
    return 0;
}
