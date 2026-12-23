/* ROM 0x054356: post-match presentation when player 1 won, a task body: portrait, curtain, tint, dialog text (0x05C6D8) and the winner effects;
 * goes on at 0x05452E */
#include "kk_auto.h"

/* ROM 0x05C3F8: dispatch the curtain animation according to the ROM region. */
/* ROM 0x05C360: update the international curtain and report its completion. */
static int update_curtain(const f3mem_t *m, f3regs_t *r)
{
    /* 0x05C3F8, 0x05C400 */
    const int japanese = rd16(m, 0x1FFFFEu) == 1u;
    const uint32_t curtain = r->a[5] + 0x672Au;
    const unsigned address_regs = japanese ? 4u : 3u;
    const unsigned last_row = japanese ? 10u : 5u;
    const unsigned columns = japanese ? 20u : 40u;
    const unsigned column_step = japanese ? 4u : 2u;
    const uint16_t draw_frame = japanese ? 2u : 4u;
    uint32_t tilemap = 0x61C442u;

    /* 0x05C360 / 0x05C404 */
    for (unsigned i = address_regs; i > 0; --i)
        push_long(m, r, r->a[i - 1]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);

    /* 0x05C364, 0x05C366, 0x05C36A / 0x05C408, 0x05C40A, 0x05C40E */
    if ((int16_t)r->d[0] < 0) {
        /* 0x05C374, 0x05C378, 0x05C37C, 0x05C380, 0x05C384 /
           0x05C418, 0x05C41C, 0x05C420, 0x05C424, 0x05C428 */
        wr16(m, curtain, 0u);
        wr32(m, curtain + 4u, japanese ? 0x05C66Bu : 0x05C67Fu);
    }
    if (japanese) {
        /* 0x05C42C, 0x05C430, 0x05C432, 0x05C434 */
        uint16_t offset = (r->d[0] & 0xFFu) * 4u;
        r->d[0] = set_word(r->d[0], offset);
        tilemap = rd32(m, 0x05C3E8u + offset) + 1u;
    }
    /* 0x05C388, 0x05C38C, 0x05C38E / 0x05C438, 0x05C43C, 0x05C43E */
    int negative = (int32_t)rd32(m, curtain) < 0;
    if (!negative) {
        /* 0x05C390, 0x05C392, 0x05C396 / 0x05C440, 0x05C442, 0x05C446 */
        uint16_t frame = rd16(m, curtain);
        if (frame == draw_frame) {
            /* 0x05C39A..0x05C3BC / 0x05C44A..0x05C46A */
            uint32_t pattern = rd32(m, curtain + 4u);
            for (unsigned row = 0; row <= last_row; ++row) {
                const uint32_t first = tilemap - row * 0x80u;
                for (unsigned col = 0; col < columns; ++col)
                    wr8(m, first - col * column_step, rd8(m, pattern));
            }
            /* 0x05C3C0, 0x05C3C4, 0x05C3C6, 0x05C3C8 /
               0x05C46E, 0x05C472, 0x05C474, 0x05C476 */
            frame = 0;
            negative = rd8(m, ++pattern) == 0;
            if (!negative) {
                /* 0x05C3CC / 0x05C47A */
                wr32(m, curtain + 4u, pattern);
            }
        }
        if (negative) {
            /* 0x05C3DA, 0x05C3E0, 0x05C3E4 / 0x05C488, 0x05C48E, 0x05C492 */
            wr32(m, curtain, 0xFFFFFFFFu);
            r->d[0] = set_word(r->d[0], 0xFFFFu);
        } else {
            /* 0x05C3D0, 0x05C3D2, 0x05C3D6 / 0x05C47E, 0x05C480, 0x05C484 */
            wr16(m, curtain, frame + 1u);
            r->d[0] = set_word(r->d[0], 0u);
        }
    }

    /* 0x05C36E, 0x05C372 / 0x05C412, 0x05C416 */
    r->a[7] += (address_regs + 3u) * 4u;
    return negative;
}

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
        /* 0x096DA6 (no capture reaches it yet, not counted) */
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
                    return -1;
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

int Kk_054356(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    int negative;

    switch (r->pc) {
    case 0x0544E6u: goto L_0544E6;
    case 0x0544C4u: goto L_0544C4;
    case 0x054408u: goto L_054408;
    case 0x00054356u: goto L_054356;
    case 0x0005435Au: goto L_05435A;
    case 0x00054362u: goto L_054362;
    case 0x00054384u: goto L_054384;
    case 0x0005439Cu: goto L_05439C;
    case 0x000543ECu: goto L_0543EC;
    case 0x00054418u: goto L_054418;
    case 0x00054430u: goto L_054430;
    case 0x0005444Au: goto L_05444A;
    case 0x00054484u: goto L_054484;
    case 0x0005449Au: goto L_05449A;
    case 0x000544AAu: goto L_0544AA;
    case 0x000544CCu: goto L_0544CC;
    case 0x000544EEu: goto L_0544EE;
    case 0x00054502u: goto L_054502;
    case 0x00054508u: goto L_054508;
    case 0x00054528u: goto L_054528;
    default: return -1;
    }

L_054356:
    push_long(m, r, 0x0005435Au);                                      /* 0x054356 jsr $55870(pc) */
    r->pc = 0x00055870u;
    if (Kk_055870(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_05435A:
    push_word(m, r, 0x0008u);                                          /* 0x05435A move.w #$8, -(a7) */
    push_long(m, r, 0x00054362u);                                      /* 0x05435E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054362:
    r->a[7] += 2u;                                                     /* 0x054362 addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0xFF03u);                              /* 0x054364 move.w #$ff03, d0 */
    push_long(m, r, 0x0005436Eu);                                      /* 0x054368 jsr $5c3f8.l */
    negative = update_curtain(m, r);
L_05436E:
    r->d[0] = set_word(r->d[0], 0x0003u);                              /* 0x05436E move.w #$3, d0 */
    push_long(m, r, 0x00054378u);                                      /* 0x054372..0x054378 jsr $5c3f8.l ; bmi.w $5438a */
    negative = update_curtain(m, r);
    if (negative) goto L_05438A;
    push_word(m, r, 0x0001u);                                          /* 0x05437C move.w #$1, -(a7) */
    push_long(m, r, 0x00054384u);                                      /* 0x054380 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054384:
    r->a[7] += 2u;                                                     /* 0x054384 addq.l #$2, a7 */
    goto L_05436E;                                                     /* 0x054386 bra.w $5436e */
L_05438A:
    push_long(m, r, 0x0005438Eu);                                      /* 0x05438A jsr $5539e(pc) */
    if (Kk_05539E(m, r) < 0) return -1;
    wr16(m, a5 - 0x7EBCu, 0x0078u);                                    /* 0x05438E move.w #$78, -$7ebc(a5) */
    r->d[0] = set_word(r->d[0], 0x0000u);                              /* 0x054394 move.w #$0, d0 */
    push_long(m, r, 0x0005439Cu);                                      /* 0x054398 jsr $56324(pc) */
    r->pc = 0x00056324u;
    if (Kk_056324(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_05439C:
    r->a[0] = a5 + 0x31CCu;                                            /* 0x05439C lea.l $31cc(a5), a0 */
    r->a[1] = a5 + 0x33CCu;                                            /* 0x0543A0 lea.l $33cc(a5), a1 */
    push_long(m, r, 0x000543AAu);                                      /* 0x0543A4 jsr $561f4.l */
    if (Kk_0561F4(m, r) < 0) return -1;
    r->a[0] = a5 + 0x6335u;                                            /* 0x0543AA lea.l $6335(a5), a0 */
    wr16(m, r->a[0] + 0x3u, (uint16_t)r->d[0]);                        /* 0x0543AE move.w d0, $3(a0) */
    wr16(m, a5 + 0x6364u, 0x020Au);                                    /* 0x0543B2 move.w #$20a, $6364(a5) */
    push_word(m, r, rd16(m, a5 + 0x6364u));                            /* 0x0543B8 move.w $6364(a5), -(a7) */
    push_long(m, r, 0x000543C2u);                                      /* 0x0543BC jsr $96d0a.l */
    if (helper_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x0543C2 addq.l #$2, a7 */
    push_long(m, r, 0x00056ADEu);                                      /* 0x0543C4 move.l #$56ade, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x0543CA move.w #$3, -(a7) */
    push_long(m, r, 0x000543D2u);                                      /* 0x0543CE jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x0543D2 addq.l #$6, a7 */
    push_long(m, r, 0x00055254u);                                      /* 0x0543D4 move.l #$55254, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x0543DA move.w #$3, -(a7) */
    push_long(m, r, 0x000543E2u);                                      /* 0x0543DE jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x0543E2 addq.l #$6, a7 */
L_0543E4:
    push_word(m, r, 0x0001u);                                          /* 0x0543E4 move.w #$1, -(a7) */
    push_long(m, r, 0x000543ECu);                                      /* 0x0543E8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0543EC:
    r->a[7] += 2u;                                                     /* 0x0543EC addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x631Au) & 0x8u) != 0u) goto L_0543FA;            /* 0x0543EE..0x0543F4 btst.b #$3, $631a(a5) ; bne.b $543fa */
    goto L_0543E4;                                                     /* 0x0543F6 bra.w $543e4 */
L_0543FA:
    r->a[0] = a5 + 0x6335u;                                            /* 0x0543FA lea.l $6335(a5), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x3u));              /* 0x0543FE move.w $3(a0), d0 */
    push_long(m, r, 0x00054408u);                                      /* 0x054402 jsr $5c6d8.l */
    r->pc = 0x0005C6D8u;
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_054408:
    if ((int16_t)r->d[0] < 0) goto L_05441E;                           /* 0x054408..0x05440A tst.w d0 ; bmi.w $5441e */
    r->d[4] = 0u;                                                      /* 0x05440E moveq #$0, d4 */
    push_word(m, r, 0x0001u);                                          /* 0x054410 move.w #$1, -(a7) */
    push_long(m, r, 0x00054418u);                                      /* 0x054414 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054418:
    r->a[7] += 2u;                                                     /* 0x054418 addq.l #$2, a7 */
    goto L_0543FA;                                                     /* 0x05441A bra.w $543fa */
L_05441E:
    r->d[0] = set_word(r->d[0], 0xFF03u);                              /* 0x05441E move.w #$ff03, d0 */
    push_long(m, r, 0x00054428u);                                      /* 0x054422 jsr $5c3f8.l */
    negative = update_curtain(m, r);
    push_word(m, r, 0x0008u);                                          /* 0x054428 move.w #$8, -(a7) */
    push_long(m, r, 0x00054430u);                                      /* 0x05442C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054430:
    r->a[7] += 2u;                                                     /* 0x054430 addq.l #$2, a7 */
L_054432:
    r->d[0] = set_word(r->d[0], 0x0003u);                              /* 0x054432 move.w #$3, d0 */
    push_long(m, r, 0x0005443Cu);                                      /* 0x054436..0x05443C jsr $5c3f8.l ; bmi.w $54450 */
    negative = update_curtain(m, r);
    if (negative) goto L_054450;
    r->d[4] = 0u;                                                      /* 0x054440 moveq #$0, d4 */
    push_word(m, r, 0x0001u);                                          /* 0x054442 move.w #$1, -(a7) */
    push_long(m, r, 0x0005444Au);                                      /* 0x054446 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05444A:
    r->a[7] += 2u;                                                     /* 0x05444A addq.l #$2, a7 */
    goto L_054432;                                                     /* 0x05444C bra.w $54432 */
L_054450:
    if (rd8(m, a5 - 0x7EF4u) == 0u) goto L_054460;                     /* 0x054450..0x054454 tst.b -$7ef4(a5) ; beq.b $54460 */
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x40u));     /* 0x054456 bset.b #$6, $6316(a5) */
    wr8(m, a5 + 0x13CFu, 0xFFu);                                       /* 0x05445C st.b $13cf(a5) */
L_054460:
    push_word(m, r, 0x003Cu);                                          /* 0x054460 move.w #$3c, -(a7) */
    push_long(m, r, 0x00054468u);                                      /* 0x054464 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x054468 addq.l #$2, a7 */
    push_long(m, r, 0x00054470u);                                      /* 0x05446A jsr $5539e.l */
    if (Kk_05539E(m, r) < 0) return -1;
    wr32(m, a5 - 0x7EB4u, rd32(m, a5 - 0x7EE4u));                      /* 0x054470 move.l -$7ee4(a5), -$7eb4(a5) */
    wr32(m, a5 - 0x7EBCu, rd32(m, a5 - 0x7EECu));                      /* 0x054476 move.l -$7eec(a5), -$7ebc(a5) */
    push_word(m, r, 0x0004u);                                          /* 0x05447C move.w #$4, -(a7) */
    push_long(m, r, 0x00054484u);                                      /* 0x054480 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054484:
    r->a[7] += 2u;                                                     /* 0x054484 addq.l #$2, a7 */
    push_long(m, r, 0x0005448Cu);                                      /* 0x054486 jsr $5fd52.l */
    if (Kk_05FD52(m, r) < 0) return -1;
    push_long(m, r, 0x00054492u);                                      /* 0x05448C jsr $55c0a.l */
    if (Kk_055C0A(m, r) < 0) return -1;
    push_word(m, r, 0x0002u);                                          /* 0x054492 move.w #$2, -(a7) */
    push_long(m, r, 0x0005449Au);                                      /* 0x054496 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05449A:
    r->a[7] += 2u;                                                     /* 0x05449A addq.l #$2, a7 */
    push_long(m, r, 0x000544A2u);                                      /* 0x05449C jsr $56c00.l */
    if (Kk_056C00(m, r) < 0) return -1;
    push_word(m, r, 0x0002u);                                          /* 0x0544A2 move.w #$2, -(a7) */
    push_long(m, r, 0x000544AAu);                                      /* 0x0544A6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0544AA:
    r->a[7] += 2u;                                                     /* 0x0544AA addq.l #$2, a7 */
    wr32(m, a5 - 0x7EE4u, 0u);                                         /* 0x0544AC clr.l -$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, 0u);                                         /* 0x0544B0 clr.l -$7eec(a5) */
    if (rd8(m, a5 - 0x7EF4u) == 0u) goto L_0544DC;                     /* 0x0544B4..0x0544B8 tst.b -$7ef4(a5) ; beq.b $544dc */
L_0544BA:
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x631Eu));                /* 0x0544BA move.w $631e(a5), d0 */
    push_long(m, r, 0x000544C4u);                                      /* 0x0544BE jsr $5c6d8.l */
    r->pc = 0x0005C6D8u;
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_0544C4:
    push_word(m, r, 0x0001u);                                          /* 0x0544C4 move.w #$1, -(a7) */
    push_long(m, r, 0x000544CCu);                                      /* 0x0544C8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0544CC:
    r->a[7] += 2u;                                                     /* 0x0544CC addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x20u) != 0u) { r->pc = 0x0005452Eu; return 0; } /* 0x0544CE..0x0544D4 btst.b #$5, $6316(a5) ; bne.w $5452e */
    goto L_0544BA;                                                     /* 0x0544D8 bra.w $544ba */
L_0544DC:
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x631Eu));                /* 0x0544DC move.w $631e(a5), d0 */
    push_long(m, r, 0x000544E6u);                                      /* 0x0544E0 jsr $5c6d8.l */
    r->pc = 0x0005C6D8u;
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_0544E6:
    push_word(m, r, 0x0001u);                                          /* 0x0544E6 move.w #$1, -(a7) */
    push_long(m, r, 0x000544EEu);                                      /* 0x0544EA jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0544EE:
    r->a[7] += 2u;                                                     /* 0x0544EE addq.l #$2, a7 */
    if ((int16_t)r->d[0] >= 0) goto L_0544DC;                          /* 0x0544F0..0x0544F2 tst.w d0 ; bpl.b $544dc */
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x80u));     /* 0x0544F4 bset.b #$7, $6316(a5) */
L_0544FA:
    push_word(m, r, 0x0001u);                                          /* 0x0544FA move.w #$1, -(a7) */
    push_long(m, r, 0x00054502u);                                      /* 0x0544FE jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054502:
    r->a[7] += 2u;                                                     /* 0x054502 addq.l #$2, a7 */
    goto L_0544FA;                                                     /* 0x054504 bra.w $544fa */
    /* reached only from 0x054A2E and 0x054B7C (other routines) */
L_054508:
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) & ~0x4u));     /* 0x054508 bclr.b #$2, $6316(a5) */
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x80u));     /* 0x05450E bset.b #$7, $6316(a5) */
L_054514:
    push_long(m, r, 0x0005451Au);                                      /* 0x054514 jsr $54db0.l */
    if (Kk_054DB0(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
    push_long(m, r, 0x00054520u);                                      /* 0x05451A jsr $54e02.l */
    if (Kk_054E02(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
    push_word(m, r, 0x0001u);                                          /* 0x054520 move.w #$1, -(a7) */
    push_long(m, r, 0x00054528u);                                      /* 0x054524 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_054528:
    r->a[7] += 2u;                                                     /* 0x054528 addq.l #$2, a7 */
    goto L_054514;                                                     /* 0x05452A bra.w $54514 */
}
