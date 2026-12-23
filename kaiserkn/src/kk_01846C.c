/* ROM 0x01846C: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x0183E2: 0x01846C (move 44), 0x018470 (move 0), 0x018496 (move 1), 0x01849A (move 2), 0x01849E (move 3), 0x01851C (move 4),
 * 0x018538 (move 5), 0x018554 (move 6), 0x018570 (move 7), 0x0185C4 (move 8), 0x018630 (move 9). */
#include "kk_auto.h"

/* movem.l d0,-(a7) ; move.w #sound,d0 ; jsr $7c16.l ; movem.l (a7)+,d0 */
static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t ret)
{
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], sound);
    push_long(m, r, ret);
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x007A58: check whether the grounded opponent can be thrown. */
static int check_ground_throw(const f3mem_t *m, f3regs_t *r)
{
    uint32_t fighter = r->a[2];
    uint32_t target = rd32(m, fighter + 0x6Cu);                /* 0x007A58 */
    uint8_t flags = rd8(m, target);
    r->a[3] = target;
    if ((flags & 0x80u) ||                                    /* 0x007A5C..0x007A62 */
        ((flags & 0x10u) && rd16(m, target + 0x1Au)) ||      /* 0x007A64..0x007A70 */
        ((uint16_t)r->d[1] != 3u && (rd8(m, target + 1u) & 4u)) || /* 0x007A72..0x007A7E */
        (flags & 4u) || rd16(m, target + 0xA6u))             /* 0x007A80..0x007A8C */
        goto reject;

    uint16_t mode = (uint16_t)r->d[1];
    if ((int16_t)mode < 2) {                                 /* 0x007A8E..0x007A90, 0x007AC8..0x007ACC */
        uint8_t direction = (uint8_t)(~rd8(m, fighter + 0x67u) & 0xFu);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | direction;       /* 0x007A92..0x007A98, 0x007ACE..0x007AD4 */
        if (direction != 4u && direction != 8u)              /* 0x007A9C..0x007AA6, 0x007AD8..0x007AE2 */
            goto reject;
    }
    uint8_t facing;
    if (mode == 0u) {
        facing = (uint8_t)r->d[1] == 8u;                     /* 0x007AA0..0x007AA6 */
    } else {
        uint16_t dx = rd16(m, fighter + 4u) - rd16(m, target + 4u);
        r->d[2] = set_word(r->d[2], dx);                     /* 0x007AE6..0x007AEA */
        facing = (int16_t)dx >= 0;                           /* 0x007AEE */
    }
    wr8(m, fighter + 0xCu, (rd8(m, fighter + 0xCu) & 0xFEu) | facing); /* 0x007AA8 / 0x007AB8 / 0x007AF0 */
    wr8(m, target + 0x84u, (rd8(m, target + 0x84u) & 0xFEu) | (facing ^ 1u)); /* 0x007AAE / 0x007ABE / 0x007AF6 */

    push_word(m, r, rd16(m, target + 0x14u));                 /* 0x007B4A */
    push_long(m, r, 0x007B52u);                              /* 0x007B4E */
    if (Kk_000B98(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                          /* 0x007B52 */
    push_word(m, r, 0x10u);                                  /* 0x007B54 */
    push_long(m, r, 0x007B5Cu);                              /* 0x007B58 */
    if (Kk_000B56(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                          /* 0x007B5C */
    wr8(m, fighter + 2u, rd8(m, fighter + 2u) & 0xEFu);      /* 0x007B5E */
    wr16(m, target + 0x12u, 0x10u);                          /* 0x007B64 */
    if (rd16(m, target + 0x14u) != 6u)                       /* 0x007B6A..0x007B70 */
        wr16(m, target + 0x12u, 0x12u);                      /* 0x007B72 */
    uint32_t scripts = rd32(m, 0x08B250u + (uint32_t)((int16_t)r->d[0] * 4)); /* 0x007B76..0x007B7C */
    uint16_t character = rd16(m, target + 0x56u);             /* 0x007B80 */
    r->d[0] = set_word(r->d[0], character);
    r->a[1] = rd32(m, scripts + (uint32_t)((int16_t)character * 4)); /* 0x007B84 */
    r->a[7] += 4u;                                          /* 0x007B88 */
    return 0;

reject:
    r->d[0] = UINT32_MAX;                                   /* 0x007A54 */
    r->a[7] += 4u;                                          /* 0x007A56 */
    return 0;
}

int Kk_01846C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x018528u: goto L_018528;
    case 0x018544u: goto L_018544;
    case 0x018560u: goto L_018560;
    case 0x018470u: goto L_018470;
    case 0x018496u: goto L_018496;
    case 0x01849Au: goto L_01849A;
    case 0x01849Eu: goto L_01849E;
    case 0x01851Cu: goto L_01851C;
    case 0x018538u: goto L_018538;
    case 0x018554u: goto L_018554;
    case 0x018570u: goto L_018570;
    case 0x0185C4u: goto L_0185C4;
    case 0x018630u: goto L_018630;
    case 0x01851Au: goto L_01851A;
    default: goto L_01846C;
    }
L_01846C:
    r->pc = 0x006640u; return 0;                                       /* 0x01846C jmp $6640.w */
L_018470:
    if (rd16(m, a2 + 0x96u) == 0x00B1u) goto L_018480;                 /* 0x018470..0x018476 cmpi.w #$b1, $96(a2) ; beq.b $18480 */
    if (rd16(m, a2 + 0x96u) != 0x00C1u) goto L_018492;                 /* 0x018478..0x01847E cmpi.w #$c1, $96(a2) ; bne.b $18492 */
L_018480:
    if (play_sound(m, r, 0xBFu, 0x01848Eu) < 0) return -1;             /* 0x018480..0x01848E jsr $7c16.l, sound 0xBF */
L_018492:
    r->pc = 0x005606u; return 0;                                       /* 0x018492 jmp $5606.w */
L_018496:
    r->pc = 0x005690u; return 0;                                       /* 0x018496 jmp $5690.w */
L_01849A:
    r->pc = 0x00569Cu; return 0;                                       /* 0x01849A jmp $569c.w */
L_01849E:
    r->pc = 0x005768u; return 0;                                       /* 0x01849E jmp $5768.w */
L_0184A2:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x04u));         /* 0x0184A2 bset.b #$2, $3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x0184A8 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0184AC clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x0184B0 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x0184B4 clr.l $40(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                           /* 0x0184B8 clr.w $a2(a2) */
    wr16(m, a2 + 0x5Au, 0x0047u);                                      /* 0x0184BC move.w #$47, $5a(a2) */
    push_long(m, r, 0x0184C6u);                                        /* 0x0184C2 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0184C6 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x0184CA move.w #$a, $10(a2) */
    push_long(m, r, 0x0184D4u);                                        /* 0x0184D0 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_0184D4:
    wr8(m, a2, (uint8_t)(rd8(m, a2) & 0x7Fu));                         /* 0x0184D4 bclr.b #$7, $0(a2) */
    push_long(m, r, 0x0184DEu);                                        /* 0x0184DA jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    wr8(m, a2, (uint8_t)(rd8(m, a2) | 0x80u));                         /* 0x0184DE bset.b #$7, $0(a2) */
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_0184FC;             /* 0x0184E4..0x0184EA btst.b #$5, $1(a2) ; beq.b $184fc */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x0184EC bclr.b #$5, $1(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x0184F2 bclr.b #$2, $3(a2) */
    r->d[0] = 0x0u;                                                    /* 0x0184F8 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x0184FA rts */
    r->a[7] += 4u;
    if (r->pc == 0x018528u) goto L_018528;
    if (r->pc == 0x018544u) goto L_018544;
    if (r->pc == 0x018560u) goto L_018560;
    return 0;
L_0184FC:
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_018510;                      /* 0x0184FC..0x018500 tst.w $5e(a2) ; beq.b $18510 */
    wr8(m, a2, (uint8_t)(rd8(m, a2) & 0x7Fu));                         /* 0x018502 bclr.b #$7, $0(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x018508 clr.w $5e(a2) */
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x01850C moveq #$ff, d0 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x01850E rts */
    r->a[7] += 4u;
    if (r->pc == 0x018528u) goto L_018528;
    if (r->pc == 0x018544u) goto L_018544;
    if (r->pc == 0x018560u) goto L_018560;
    return 0;
L_018510:
    wr8(m, a2 + 0x67u, (uint8_t)(rd8(m, a2 + 0x67u) | 0x0Fu));         /* 0x018510 ori.b #$f, $67(a2) */
    push_long(m, r, 0x01851Au);                                        /* 0x018516 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01851A:
    goto L_0184D4;                                                     /* 0x01851A bra.b $184d4 */
L_01851C:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_018534;                     /* 0x01851C..0x018522 btst.b #$7, $0(a2) ; bne.b $18534 */
    push_long(m, r, 0x018528u);                                        /* 0x018524 jsr $184a2(pc) */
    goto L_0184A2;
L_018528:
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x0183D4u; return 0; } /* 0x018528..0x01852A tst.w d0 ; bpl.w $183d4 */
    wr16(m, a2 + 0x58u, 0x0004u);                                      /* 0x01852E move.w #$4, $58(a2) */
L_018534:
    r->pc = 0x0058A2u; return 0;                                       /* 0x018534 jmp $58a2.w */
L_018538:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_018550;                     /* 0x018538..0x01853E btst.b #$7, $0(a2) ; bne.b $18550 */
    push_long(m, r, 0x018544u);                                        /* 0x018540 jsr $184a2(pc) */
    goto L_0184A2;
L_018544:
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x0183D4u; return 0; } /* 0x018544..0x018546 tst.w d0 ; bpl.w $183d4 */
    wr16(m, a2 + 0x58u, 0x0005u);                                      /* 0x01854A move.w #$5, $58(a2) */
L_018550:
    r->pc = 0x0058B8u; return 0;                                       /* 0x018550 jmp $58b8.w */
L_018554:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_01856C;                     /* 0x018554..0x01855A btst.b #$7, $0(a2) ; bne.b $1856c */
    push_long(m, r, 0x018560u);                                        /* 0x01855C jsr $184a2(pc) */
    goto L_0184A2;
L_018560:
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x0183D4u; return 0; } /* 0x018560..0x018562 tst.w d0 ; bpl.w $183d4 */
    wr16(m, a2 + 0x58u, 0x0006u);                                      /* 0x018566 move.w #$6, $58(a2) */
L_01856C:
    r->pc = 0x0058CCu; return 0;                                       /* 0x01856C jmp $58cc.w */
L_018570:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x01891Au; return 0; }   /* 0x018570..0x018576 btst.b #$7, $0(a2) ; bne.w $1891a */
    push_long(m, r, 0x01857Eu);                                        /* 0x01857A jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_018590;             /* 0x01857E..0x018584 btst.b #$5, $1(a2) ; beq.b $18590 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x018586..0x01858C bclr.b #$5, $1(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_018590:
    if (play_sound(m, r, 0xABu, 0x01859Eu) < 0) return -1;             /* 0x018590..0x01859E jsr $7c16.l, sound 0xAB */
    push_long(m, r, 0x0185A6u);                                        /* 0x0185A2 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x0185AAu);                                        /* 0x0185A6 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x4E) goto L_0185BA;             /* 0x0185AA..0x0185AE cmpi.w #$4e, d0 ; ble.b $185ba */
    wr16(m, a2 + 0x5Au, 0x001Fu);                                      /* 0x0185B0..0x0185B6 move.w #$1f, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_0185BA:
    wr16(m, a2 + 0x5Au, 0x0015u);                                      /* 0x0185BA..0x0185C0 move.w #$15, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_0185C4:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x01894Cu; return 0; }   /* 0x0185C4..0x0185CA btst.b #$7, $0(a2) ; bne.w $1894c */
    push_long(m, r, 0x0185D2u);                                        /* 0x0185CE jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_0185E4;             /* 0x0185D2..0x0185D8 btst.b #$5, $1(a2) ; beq.b $185e4 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x0185DA..0x0185E0 bclr.b #$5, $1(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_0185E4:
    push_long(m, r, 0x0185E8u);                                        /* 0x0185E4 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x3C) goto L_0185FC;              /* 0x0185E8..0x0185EC cmpi.w #$3c, d0 ; bgt.b $185fc */
    r->d[0] = 0x16u;                                                   /* 0x0185EE moveq #$16, d0 */
    r->d[1] = 0x1u;                                                    /* 0x0185F0 moveq #$1, d1 */
    push_long(m, r, 0x0185F6u);                                        /* 0x0185F2 jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x01920Cu; return 0; } /* 0x0185F6..0x0185F8 tst.w d0 ; bpl.w $1920c */
L_0185FC:
    if (play_sound(m, r, 0xACu, 0x01860Au) < 0) return -1;             /* 0x0185FC..0x01860A jsr $7c16.l, sound 0xAC */
    push_long(m, r, 0x018612u);                                        /* 0x01860E jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x018616u);                                        /* 0x018612 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x52) goto L_018626;             /* 0x018616..0x01861A cmpi.w #$52, d0 ; ble.b $18626 */
    wr16(m, a2 + 0x5Au, 0x0020u);                                      /* 0x01861C..0x018622 move.w #$20, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_018626:
    wr16(m, a2 + 0x5Au, 0x0016u);                                      /* 0x018626..0x01862C move.w #$16, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_018630:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x01897Eu; return 0; }   /* 0x018630..0x018636 btst.b #$7, $0(a2) ; bne.w $1897e */
    push_long(m, r, 0x01863Eu);                                        /* 0x01863A jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_018650;             /* 0x01863E..0x018644 btst.b #$5, $1(a2) ; beq.b $18650 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x018646..0x01864C bclr.b #$5, $1(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_018650:
    push_long(m, r, 0x018654u);                                        /* 0x018650 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x40) goto L_018668;              /* 0x018654..0x018658 cmpi.w #$40, d0 ; bgt.b $18668 */
    r->d[0] = 0x15u;                                                   /* 0x01865A moveq #$15, d0 */
    r->d[1] = 0x0u;                                                    /* 0x01865C moveq #$0, d1 */
    push_long(m, r, 0x018662u);                                        /* 0x01865E jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x0191C0u; return 0; } /* 0x018662..0x018664 tst.w d0 ; bpl.w $191c0 */
L_018668:
    if (play_sound(m, r, 0xADu, 0x018676u) < 0) return -1;             /* 0x018668..0x018676 jsr $7c16.l, sound 0xAD */
    push_long(m, r, 0x01867Eu);                                        /* 0x01867A jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x018682u);                                        /* 0x01867E jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x5C) goto L_018692;             /* 0x018682..0x018686 cmpi.w #$5c, d0 ; ble.b $18692 */
    wr16(m, a2 + 0x5Au, 0x0021u);                                      /* 0x018688..0x01868E move.w #$21, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_018692:
    wr16(m, a2 + 0x5Au, 0x0017u);                                      /* 0x018692..0x018698 move.w #$17, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
}
