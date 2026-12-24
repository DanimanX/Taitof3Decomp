/* ROM 0x05367A: rival (versus) screen task: waits for the start of each side, plays the sound 0x202 and hands over to 0x053E4E / 0x053E88 / 0x053EE0 /
 * 0x053588 / 0x053FCC; also entered at 0x05376C, 0x05379C, 0x053888 and 0x0538BE. Stops before the calls at 0x053958 (jsr $a974, yields) and
 * 0x05398A (jsr $96ed4); goes on at 0x05395E */
#include "kk_auto.h"

/* 0x096C5C helper: write length-prefixed command buffer at A5+0x76A2 into sound DPRAM ring (A1+D1) */
static int helper_096C5C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d1w;
    /* 0x096C5C lea.l $76a2(a5), a2 */
    r->a[2] = r->a[5] + 0x76A2u;
    /* 0x096C60 moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x096C62 move.b (a2)+, d0 */
    d0w = rd8(m, r->a[2]);
    r->a[2] += 1u;
    r->d[0] = d0w;
    /* 0x096C64 move.b d0, (a1, d1.w) */
    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    wr8(m, r->a[1] + (uint32_t)(int16_t)d1w, (uint8_t)d0w);
    /* 0x096C68 subq.w #$1, d0 */
    d0w = (uint16_t)(d0w - 1u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x096C6A bra.b $96c70 */
    for (;;) {
        /* 0x096C70 addq.w #$1, d1 */
        d1w = (uint16_t)(d1w + 1u);
        /* 0x096C72 andi.w #$3ff, d1 */
        d1w &= 0x03FFu;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
        /* 0x096C76 dbra d0, $96c6c */
        d0w = (uint16_t)(d0w - 1u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        if (d0w == 0xFFFFu) break;
        /* 0x096C6C move.b (a2)+, (a1, d1.w) */
        wr8(m, r->a[1] + (uint32_t)(int16_t)d1w, rd8(m, r->a[2]));
        r->a[2] += 1u;
    }
    /* 0x096C7A rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x096D76 helper: sound command handler type 0 */
static int helper_096D76(const f3mem_t *m, f3regs_t *r)
{
    uint8_t b0 = rd8(m, r->a[0]);
    /* 0x096D76 moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x096D78 move.b (a0), d0 */
    r->d[0] = b0;
    /* 0x096D7A bmi.b $96da6 */
    if ((b0 & 0x80u) != 0u) {
        /* 0x096DA6 (not counted: impossible, every sound id this file plays is of a kind handled above) */
        return -1;
    }
    /* 0x096D7C lea.l $7622(a5), a2 */
    r->a[2] = r->a[5] + 0x7622u;
    /* 0x096D80 move.b (a0), (a2, d0.w) */
    wr8(m, r->a[2] + (uint32_t)b0, b0);
    /* 0x096D84 lea.l $76a2(a5), a2 */
    r->a[2] = r->a[5] + 0x76A2u;
    /* 0x096D88 move.w #$381, (a2)+ */
    wr16(m, r->a[2], 0x0381u); r->a[2] += 2u;
    /* 0x096D8C move.b (a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0])); r->a[2] += 1u;
    /* 0x096D8E bsr.w $96c5c */
    push_long(m, r, 0x00096D92u);
    if (helper_096C5C(m, r) != 0) return -1;
    /* 0x096D92 lea.l $76a2(a5), a2 */
    r->a[2] = r->a[5] + 0x76A2u;
    /* 0x096D96 move.w #$486, (a2)+ */
    wr16(m, r->a[2], 0x0486u); r->a[2] += 2u;
    /* 0x096D9A move.b (a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0])); r->a[2] += 1u;
    /* 0x096D9C move.b $1(a0), (a2)+ */
    wr8(m, r->a[2], rd8(m, r->a[0] + 1u)); r->a[2] += 1u;
    /* 0x096DA0 bsr.w $96c5c */
    push_long(m, r, 0x00096DA4u);
    if (helper_096C5C(m, r) != 0) return -1;
    /* 0x096DA4 rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x096D0A helper: enqueue sound command (word stack arg at SP+4) */
static int helper_096D0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t cmd, limit;
    uint16_t d0w, d1w, disp;

    /* 0x096D0A tst.b $1398(a5) ; 0x096D0E bmi.b $96d1a */
    if ((int8_t)rd8(m, a5 + 0x1398u) >= 0) {
        /* 0x096D10 btst.b #$6, $3156(a5) ; 0x096D16 bne.b $96d1a */
        if ((rd8(m, a5 + 0x3156u) & 0x40u) == 0u) {
            /* 0x096D18 rts */
            r->a[7] += 4u;
            return 0;
        }
    }
    /* 0x096D1A tst.b $13c6(a5) ; 0x096D1E beq.b $96d22 */
    if (rd8(m, a5 + 0x13C6u) != 0u) {
        /* 0x096D20 rts */
        r->a[7] += 4u;
        return 0;
    }
    /* 0x096D22 movem.l d0-d2/a0-a2, -(a7) */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x096D26 tst.b $7620(a5) ; 0x096D2A bne.b $96d66 */
    if (rd8(m, a5 + 0x7620u) == 0u) {
        /* 0x096D2C move.w $1c(a7), d0 */
        d0w = rd16(m, r->a[7] + 0x1Cu);
        r->d[0] = set_word(r->d[0], d0w);
        cmd = (int16_t)d0w;
        /* 0x096D30 bmi.b $96d66 */
        if (cmd >= 0) {
            /* 0x096D32 move.w $10dcb8.l, d2 */
            limit = (int16_t)rd16(m, 0x0010DCB8u);
            r->d[2] = set_word(r->d[2], (uint16_t)limit);
            /* 0x096D38 cmp.w d2, d0 ; 0x096D3A bgt.b $96d66 */
            if (cmd <= limit) {
                /* 0x096D3C lea.l $c00000.l, a1 */
                r->a[1] = 0x00C00000u;
                /* 0x096D42 move.w $480(a1), d1 */
                d1w = rd16(m, r->a[1] + 0x480u);
                /* 0x096D46 lsr.w #$1, d1 */
                d1w >>= 1;
                r->d[1] = set_word(r->d[1], d1w);
                /* 0x096D48 movea.l $761c(a5), a0 */
                r->a[0] = rd32(m, a5 + 0x761Cu);
                /* 0x096D4C movea.l (a0, d0.w * 4), a0 */
                r->a[0] = rd32(m, r->a[0] + (uint32_t)((int32_t)cmd * 4));
                /* 0x096D50 moveq #$0, d0 */
                r->d[0] = 0u;
                /* 0x096D52 move.b (a0)+, d0 */
                d0w = rd8(m, r->a[0]);
                r->a[0] += 1u;
                r->d[0] = d0w;
                /* 0x096D54 move.w $96d6c(pc, d0.w * 2), d0 */
                disp = rd16(m, 0x00096D6Cu + (uint32_t)d0w * 2u);
                r->d[0] = set_word(r->d[0], disp);
                /* 0x096D5C jsr $96d6c(pc, d0.w) */
                push_long(m, r, 0x00096D60u);
                if ((0x00096D6Cu + (uint32_t)(int16_t)disp) == 0x00096D76u) {
                    if (helper_096D76(m, r) != 0) return -1;
                } else {
                    return -1; /* not counted: impossible, every sound id this file plays is of a kind handled above */
                }
                /* 0x096D60 add.w d1, d1 */
                d1w = (uint16_t)((r->d[1] & 0xFFFFu) << 1);
                r->d[1] = set_word(r->d[1], d1w);
                /* 0x096D62 move.w d1, $480(a1) */
                wr16(m, r->a[1] + 0x480u, d1w);
            }
        }
    }
    /* 0x096D66 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    /* 0x096D6A rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_05367A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0536ACu: goto L_0536AC;
    case 0x053698u: goto L_053698;
    case 0x0005395Eu: goto L_05395E;
    case 0x0005367Au: goto L_05367A;
    case 0x0005376Cu: goto L_05376C;
    case 0x0005379Cu: goto L_05379C;
    case 0x00053888u: goto L_053888;
    case 0x000538BEu: goto L_0538BE;
    case 0x000536A0u: goto L_0536A0;
    case 0x000536B4u: goto L_0536B4;
    case 0x00053702u: goto L_053702;
    case 0x0005374Cu: goto L_05374C;
    case 0x00053774u: goto L_053774;
    case 0x000537A4u: goto L_0537A4;
    case 0x000537D4u: goto L_0537D4;
    case 0x00053816u: goto L_053816;
    case 0x00053896u: goto L_053896;
    case 0x000538CCu: goto L_0538CC;
    case 0x000538FCu: goto L_0538FC;
    case 0x00053910u: goto L_053910;
    case 0x00053924u: goto L_053924;
    case 0x0005393Au: goto L_05393A;
    default: break;
    }

L_05367A:
    wr8(m, a5 + 0x6362u, 0u);                                          /* 0x05367A clr.b $6362(a5) */
    wr8(m, a5 + 0x13C9u, 0xFFu);                                       /* 0x05367E move.b #$ff, $13c9(a5) */
    wr8(m, a5 + 0x13CAu, 0u);                                          /* 0x053684 clr.b $13ca(a5) */
    r->a[2] = a5 + 0x138Cu;                                            /* 0x053688 lea.l $138c(a5), a2 */
    r->a[3] = a5 + 0x1390u;                                            /* 0x05368C lea.l $1390(a5), a3 */
    r->a[0] = a5 + 0x138Au;                                            /* 0x053690 lea.l $138a(a5), a0 */
    r->a[1] = a5 + 0x138Eu;                                            /* 0x053694 lea.l $138e(a5), a1 */
L_053698:
    push_word(m, r, 0x0001u);                                          /* 0x053698 move.w #$1, -(a7) */
    push_long(m, r, 0x000536A0u);                                      /* 0x05369C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0536A0:
    r->a[7] += 2u;                                                     /* 0x0536A0 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x4u) != 0u) goto L_053698;            /* 0x0536A2..0x0536A8 btst.b #$2, $6316(a5) ; bne.w $53698 */
L_0536AC:
    push_word(m, r, 0x0001u);                                          /* 0x0536AC move.w #$1, -(a7) */
    push_long(m, r, 0x000536B4u);                                      /* 0x0536B0 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0536B4:
    r->a[7] += 2u;                                                     /* 0x0536B4 addq.l #$2, a7 */
    if (rd16(m, a5 - 0x1E96u) != 0u) goto L_0536C0;                    /* 0x0536B6..0x0536BA tst.w -$1e96(a5) ; bne.b $536c0 */
    push_long(m, r, 0x000536C0u);                                      /* 0x0536BC jsr $5415e(pc) */
    if (Kk_05415E(m, r) < 0) return -1;
L_0536C0:
    if (rd8(m, a5 - 0x7EF4u) == 0u) goto L_0536E4;                     /* 0x0536C0..0x0536C4 tst.b -$7ef4(a5) ; beq.b $536e4 */
    if ((rd8(m, a5 + 0x6316u) & 0x40u) == 0u) goto L_0536E4;           /* 0x0536C6..0x0536CC btst.b #$6, $6316(a5) ; beq.w $536e4 */
    wr16(m, a5 - 0x1E96u, 0u);                                         /* 0x0536D0 clr.w -$1e96(a5) */
    wr8(m, a5 + 0x13C9u, 0u);                                          /* 0x0536D4 clr.b $13c9(a5) */
    wr8(m, a5 + 0x13CAu, 0u);                                          /* 0x0536D8 clr.b $13ca(a5) */
    push_long(m, r, 0x000536E0u);                                      /* 0x0536DC jsr $53838(pc) */
    if (Kk_053838(m, r) < 0) return -1;
    goto L_0536FA;                                                     /* 0x0536E0 bra.w $536fa */
L_0536E4:
    push_long(m, r, 0x000536E8u);                                      /* 0x0536E4..0x0536E8 jsr $53d94(pc) ; bne.w $53e88 */
    if (Kk_053D94(m, r) < 0) return -1;
    if ((uint8_t)r->d[7] != 0u) { r->pc = 0x00053E88u; return 0; }
    if ((rd8(m, a5 + 0x6316u) & 0x80u) != 0u) goto L_053730;           /* 0x0536EC..0x0536F2 btst.b #$7, $6316(a5) ; bne.w $53730 */
    goto L_0536AC;                                                     /* 0x0536F6 bra.w $536ac */
L_0536FA:
    push_word(m, r, 0x0001u);                                          /* 0x0536FA move.w #$1, -(a7) */
    push_long(m, r, 0x00053702u);                                      /* 0x0536FE jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_053702:
    r->a[7] += 2u;                                                     /* 0x053702 addq.l #$2, a7 */
    push_long(m, r, 0x00053708u);                                      /* 0x053704 jsr $54258(pc) */
    if (Kk_054258(m, r) < 0) return -1;
    push_long(m, r, 0x0005370Cu);                                      /* 0x053708..0x05370C jsr $53dae(pc) ; beq.w $5371a */
    if (Kk_053DAE(m, r) < 0) return -1;
    if ((uint8_t)r->d[7] == 0u) goto L_05371A;
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x20u));     /* 0x053710 bset.b #$5, $6316(a5) */
    { r->pc = 0x00053E4Eu; return 0; }                                 /* 0x053716 bra.w $53e4e */
L_05371A:
    push_long(m, r, 0x0005371Eu);                                      /* 0x05371A..0x05371E jsr $53d94(pc) ; bne.w $53e88 */
    if (Kk_053D94(m, r) < 0) return -1;
    if ((uint8_t)r->d[7] != 0u) { r->pc = 0x00053E88u; return 0; }
    if ((rd8(m, a5 + 0x6316u) & 0x8u) != 0u) goto L_053730;            /* 0x053722..0x053728 btst.b #$3, $6316(a5) ; bne.w $53730 */
    goto L_0536FA;                                                     /* 0x05372C bra.w $536fa */
L_053730:
    wr8(m, a5 + 0x13CFu, 0u);                                          /* 0x053730 sf.b $13cf(a5) */
    push_long(m, r, 0x00053738u);                                      /* 0x053734 jsr $541a8(pc) */
    if (Kk_0541A8(m, r) < 0) return -1;
    wr8(m, a5 + 0x13C9u, 0xFFu);                                       /* 0x053738 move.b #$ff, $13c9(a5) */
    wr8(m, a5 + 0x13CAu, 0xFFu);                                       /* 0x05373E move.b #$ff, $13ca(a5) */
    push_word(m, r, 0x0001u);                                          /* 0x053744 move.w #$1, -(a7) */
    push_long(m, r, 0x0005374Cu);                                      /* 0x053748 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05374C:
    r->a[7] += 2u;                                                     /* 0x05374C addq.l #$2, a7 */
    push_long(m, r, 0x00053752u);                                      /* 0x05374E..0x053752 jsr $53dae(pc) ; beq.w $53760 */
    if (Kk_053DAE(m, r) < 0) return -1;
    if ((uint8_t)r->d[7] == 0u) goto L_053760;
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x20u));     /* 0x053756 bset.b #$5, $6316(a5) */
    { r->pc = 0x00053E4Eu; return 0; }                                 /* 0x05375C bra.w $53e4e */
L_053760:
    push_long(m, r, 0x00053764u);                                      /* 0x053760..0x053764 jsr $53d94(pc) ; bne.w $53e88 */
    if (Kk_053D94(m, r) < 0) return -1;
    if ((uint8_t)r->d[7] != 0u) { r->pc = 0x00053E88u; return 0; }
    { r->pc = 0x00053FCCu; return 0; }                                 /* 0x053768 bra.w $53fcc */
L_05376C:
    push_word(m, r, 0x0030u);                                          /* 0x05376C move.w #$30, -(a7) */
    push_long(m, r, 0x00053774u);                                      /* 0x053770 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_053774:
    r->a[7] += 2u;                                                     /* 0x053774 addq.l #$2, a7 */
    wr16(m, a5 + 0x6364u, 0x0202u);                                    /* 0x053776 move.w #$202, $6364(a5) */
    push_word(m, r, rd16(m, a5 + 0x6364u));                            /* 0x05377C move.w $6364(a5), -(a7) */
    push_long(m, r, 0x00053786u);                                      /* 0x053780 jsr $96d0a.l */
    if (helper_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x053786 addq.l #$2, a7 */
    r->a[0] = a5 + 0x138Au;                                            /* 0x053788 lea.l $138a(a5), a0 */
    r->a[1] = a5 + 0x138Eu;                                            /* 0x05378C lea.l $138e(a5), a1 */
    r->a[2] = a5 + 0x138Cu;                                            /* 0x053790 lea.l $138c(a5), a2 */
    r->a[3] = a5 + 0x1390u;                                            /* 0x053794 lea.l $1390(a5), a3 */
    goto L_0537CC;                                                     /* 0x053798 bra.w $537cc */
L_05379C:
    push_word(m, r, 0x001Eu);                                          /* 0x05379C move.w #$1e, -(a7) */
    push_long(m, r, 0x000537A4u);                                      /* 0x0537A0 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0537A4:
    r->a[7] += 2u;                                                     /* 0x0537A4 addq.l #$2, a7 */
    wr16(m, a5 + 0x6364u, 0x0202u);                                    /* 0x0537A6 move.w #$202, $6364(a5) */
    push_word(m, r, rd16(m, a5 + 0x6364u));                            /* 0x0537AC move.w $6364(a5), -(a7) */
    push_long(m, r, 0x000537B6u);                                      /* 0x0537B0 jsr $96d0a.l */
    if (helper_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x0537B6 addq.l #$2, a7 */
    r->a[2] = a5 + 0x138Au;                                            /* 0x0537B8 lea.l $138a(a5), a2 */
    r->a[3] = a5 + 0x138Eu;                                            /* 0x0537BC lea.l $138e(a5), a3 */
    r->a[0] = a5 + 0x138Cu;                                            /* 0x0537C0 lea.l $138c(a5), a0 */
    r->a[1] = a5 + 0x1390u;                                            /* 0x0537C4 lea.l $1390(a5), a1 */
    goto L_0537CC;                                                     /* 0x0537C8 bra.w $537cc */
L_0537CC:
    push_word(m, r, 0x0001u);                                          /* 0x0537CC move.w #$1, -(a7) */
    push_long(m, r, 0x000537D4u);                                      /* 0x0537D0 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0537D4:
    r->a[7] += 2u;                                                     /* 0x0537D4 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x4u) != 0u) goto L_0537CC;            /* 0x0537D6..0x0537DC btst.b #$2, $6316(a5) ; bne.w $537cc */
    if (r->a[0] == 0x0041138Au) goto L_0537F8;                         /* 0x0537E0..0x0537E6 cmpa.l #$41138a, a0 ; beq.b $537f8 */
    wr8(m, a5 + 0x13CFu, 0xFFu);                                       /* 0x0537E8 st.b $13cf(a5) */
    push_word(m, r, 0x0011u);                                          /* 0x0537EC move.w #$11, -(a7) */
    push_long(m, r, 0x000537F4u);                                      /* 0x0537F0 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x0537F4 addq.l #$2, a7 */
    goto L_05380E;                                                     /* 0x0537F6 bra.b $5380e */
L_0537F8:
    if (rd8(m, a5 - 0x7EF5u) != 0u) goto L_05380E;                     /* 0x0537F8..0x0537FC tst.b -$7ef5(a5) ; bne.w $5380e */
    wr8(m, a5 + 0x13CFu, 0xFFu);                                       /* 0x053800 st.b $13cf(a5) */
    push_word(m, r, 0x0012u);                                          /* 0x053804 move.w #$12, -(a7) */
    push_long(m, r, 0x0005380Cu);                                      /* 0x053808 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x05380C addq.l #$2, a7 */
L_05380E:
    push_word(m, r, 0x0001u);                                          /* 0x05380E move.w #$1, -(a7) */
    push_long(m, r, 0x00053816u);                                      /* 0x053812 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_053816:
    r->a[7] += 2u;                                                     /* 0x053816 addq.l #$2, a7 */
    if (rd16(m, a5 - 0x1E96u) != 0u) goto L_053822;                    /* 0x053818..0x05381C tst.w -$1e96(a5) ; bne.b $53822 */
    push_long(m, r, 0x00053822u);                                      /* 0x05381E jsr $5414a(pc) */
    if (Kk_05414A(m, r) < 0) return -1;
L_053822:
    push_long(m, r, 0x00053826u);                                      /* 0x053822..0x053826 jsr $53d94(pc) ; bne.w $53ee0 */
    if (Kk_053D94(m, r) < 0) return -1;
    if ((uint8_t)r->d[7] != 0u) { r->pc = 0x00053EE0u; return 0; }
    if ((rd8(m, a5 + 0x6316u) & 0x80u) != 0u) { r->pc = 0x00053588u; return 0; } /* 0x05382A..0x053830 btst.b #$7, $6316(a5) ; bne.w $53588 */
    goto L_05380E;                                                     /* 0x053834 bra.w $5380e */
    if (r->a[0] == 0x0041138Au) goto L_053866;                         /* 0x053838..0x05383E cmpa.l #$41138a, a0 ; beq.w $53866 */
    push_long(m, r, 0x0005686Au);                                      /* 0x053842 move.l #$5686a, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x053848 move.w #$3, -(a7) */
    push_long(m, r, 0x00053850u);                                      /* 0x05384C jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x053850 addq.l #$6, a7 */
    push_long(m, r, 0x00056814u);                                      /* 0x053852 move.l #$56814, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x053858 move.w #$3, -(a7) */
    push_long(m, r, 0x00053860u);                                      /* 0x05385C jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x053860 addq.l #$6, a7 */
    goto L_053886;                                                     /* 0x053862 bra.w $53886 */
L_053866:
    push_long(m, r, 0x00056748u);                                      /* 0x053866 move.l #$56748, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x05386C move.w #$3, -(a7) */
    push_long(m, r, 0x00053874u);                                      /* 0x053870 jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x053874 addq.l #$6, a7 */
    push_long(m, r, 0x0005690Eu);                                      /* 0x053876 move.l #$5690e, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x05387C move.w #$3, -(a7) */
    push_long(m, r, 0x00053884u);                                      /* 0x053880 jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x053884 addq.l #$6, a7 */
L_053886:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x053886 rts  */
    return 0;
L_053888:
    wr8(m, a5 + 0x6363u, 0x01u);                                       /* 0x053888 move.b #$1, $6363(a5) */
    push_word(m, r, 0x000Au);                                          /* 0x05388E move.w #$a, -(a7) */
    push_long(m, r, 0x00053896u);                                      /* 0x053892 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_053896:
    r->a[7] += 2u;                                                     /* 0x053896 addq.l #$2, a7 */
    wr16(m, a5 + 0x6364u, 0x0202u);                                    /* 0x053898 move.w #$202, $6364(a5) */
    push_word(m, r, rd16(m, a5 + 0x6364u));                            /* 0x05389E move.w $6364(a5), -(a7) */
    push_long(m, r, 0x000538A8u);                                      /* 0x0538A2 jsr $96d0a.l */
    if (helper_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x0538A8 addq.l #$2, a7 */
    r->a[0] = a5 + 0x138Au;                                            /* 0x0538AA lea.l $138a(a5), a0 */
    r->a[1] = a5 + 0x138Eu;                                            /* 0x0538AE lea.l $138e(a5), a1 */
    r->a[2] = a5 + 0x138Cu;                                            /* 0x0538B2 lea.l $138c(a5), a2 */
    r->a[3] = a5 + 0x1390u;                                            /* 0x0538B6 lea.l $1390(a5), a3 */
    goto L_0538F4;                                                     /* 0x0538BA bra.w $538f4 */
L_0538BE:
    wr8(m, a5 + 0x6362u, 0x01u);                                       /* 0x0538BE move.b #$1, $6362(a5) */
    push_word(m, r, 0x000Au);                                          /* 0x0538C4 move.w #$a, -(a7) */
    push_long(m, r, 0x000538CCu);                                      /* 0x0538C8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0538CC:
    r->a[7] += 2u;                                                     /* 0x0538CC addq.l #$2, a7 */
    wr16(m, a5 + 0x6364u, 0x0202u);                                    /* 0x0538CE move.w #$202, $6364(a5) */
    push_word(m, r, rd16(m, a5 + 0x6364u));                            /* 0x0538D4 move.w $6364(a5), -(a7) */
    push_long(m, r, 0x000538DEu);                                      /* 0x0538D8 jsr $96d0a.l */
    if (helper_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x0538DE addq.l #$2, a7 */
    r->a[2] = a5 + 0x138Au;                                            /* 0x0538E0 lea.l $138a(a5), a2 */
    r->a[3] = a5 + 0x138Eu;                                            /* 0x0538E4 lea.l $138e(a5), a3 */
    r->a[0] = a5 + 0x138Cu;                                            /* 0x0538E8 lea.l $138c(a5), a0 */
    r->a[1] = a5 + 0x1390u;                                            /* 0x0538EC lea.l $1390(a5), a1 */
    goto L_0538F4;                                                     /* 0x0538F0 bra.w $538f4 */
L_0538F4:
    push_word(m, r, 0x0001u);                                          /* 0x0538F4 move.w #$1, -(a7) */
    push_long(m, r, 0x000538FCu);                                      /* 0x0538F8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0538FC:
    r->a[7] += 2u;                                                     /* 0x0538FC addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x4u) != 0u) goto L_0538F4;            /* 0x0538FE..0x053904 btst.b #$2, $6316(a5) ; bne.w $538f4 */
L_053908:
    push_word(m, r, 0x0001u);                                          /* 0x053908 move.w #$1, -(a7) */
    push_long(m, r, 0x00053910u);                                      /* 0x05390C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_053910:
    r->a[7] += 2u;                                                     /* 0x053910 addq.l #$2, a7 */
    if (rd16(m, a5 - 0x1E96u) != 0u) goto L_05391C;                    /* 0x053912..0x053916 tst.w -$1e96(a5) ; bne.b $5391c */
    push_long(m, r, 0x0005391Cu);                                      /* 0x053918 jsr $5415e(pc) */
    if (Kk_05415E(m, r) < 0) return -1;
L_05391C:
    push_long(m, r, 0x00053920u);                                      /* 0x05391C..0x053920 jsr $53d94(pc) ; bne.w $53ee0 */
    if (Kk_053D94(m, r) < 0) return -1;
    if ((uint8_t)r->d[7] != 0u) { r->pc = 0x00053EE0u; return 0; }
L_053924:
    if ((rd8(m, a5 + 0x6316u) & 0x80u) != 0u) goto L_053930;           /* 0x053924..0x05392A btst.b #$7, $6316(a5) ; bne.b $53930 */
    goto L_053908;                                                     /* 0x05392C bra.w $53908 */
L_053930:
    if (rd16(m, a5 + 0x45ACu) != 0x0009u) { r->pc = 0x00053588u; return 0; } /* 0x053930..0x053936 cmpi.w #$9, $45ac(a5) ; bne.w $53588 */
L_05393A:
    push_word(m, r, 0x0000u);                                          /* 0x05393A move.w #$0, -(a7) */
    push_word(m, r, 0x0050u);                                          /* 0x05393E move.w #$50, -(a7) */
    push_word(m, r, 0x0030u);                                          /* 0x053942 move.w #$30, -(a7) */
    push_word(m, r, rd16(m, a5 + 0x6364u));                            /* 0x053946 move.w $6364(a5), -(a7) */
    push_long(m, r, 0x00053950u);                                      /* 0x05394A jsr $97068.l */
    if (Kk_097068(m, r) < 0) return -1;
    r->a[7] += 8u;                                                     /* 0x053950 addq.l #$8, a7 */
    push_long(m, r, 0x00053958u);                                      /* 0x053952 jsr $55b2.l */
    if (Kk_0055B2(m, r) < 0) return -1;
    r->pc = 0x00053958u;                                               /* stops before 0x053958 jsr $a974.l (not run here) */
    return 0;
L_05395E:
    push_long(m, r, 0x00053964u);                                      /* 0x05395E jsr $25da.l */
    if (Kk_0025DA(m, r) < 0) return -1;
    push_long(m, r, 0x00053968u);                                      /* 0x053964 jsr $5581c(pc) */
    r->pc = 0x0005581Cu;
    if (Kk_05581C(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                             /* yielded inside the callee: the task goes on there */
    push_word(m, r, 0x0003u);                                          /* 0x053968 move.w #$3, -(a7) */
    push_long(m, r, 0x00053970u);                                      /* 0x05396C jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x053970 addq.l #$2, a7 */
    push_word(m, r, 0x002Bu);                                          /* 0x053972 move.w #$2b, -(a7) */
    push_long(m, r, 0x0005397Au);                                      /* 0x053976 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x05397A addq.l #$2, a7 */
    push_word(m, r, 0x003Du);                                          /* 0x05397C move.w #$3d, -(a7) */
    push_long(m, r, 0x00053984u);                                      /* 0x053980 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x053984 addq.l #$2, a7 */
    push_word(m, r, rd16(m, a5 + 0x6364u));                            /* 0x053986 move.w $6364(a5), -(a7) */
    r->pc = 0x0005398Au;
    return 0;
}
