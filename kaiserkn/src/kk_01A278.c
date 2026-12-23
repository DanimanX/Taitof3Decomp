/* ROM 0x01A278: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01A0F8: 0x01A278 (move 7), 0x01A2B4 (move 8), 0x01A320 (move 9), 0x01A38C (move A). */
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

int Kk_01A278(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01A2B4u: goto L_01A2B4;
    case 0x01A320u: goto L_01A320;
    case 0x01A38Cu: goto L_01A38C;
    case 0x01AECEu: goto L_01AECE;
    default: goto L_01A278;
    }
L_01A278:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x01A55Eu; return 0; }   /* 0x01A278..0x01A27E btst.b #$7, $0(a2) ; bne.w $1a55e */
    push_long(m, r, 0x01A286u);                                        /* 0x01A282 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01A298;             /* 0x01A286..0x01A28C btst.b #$5, $1(a2) ; beq.b $1a298 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01A28E..0x01A294 bclr.b #$5, $1(a2) ; bra.w $1a0ea */
    r->pc = 0x01A0EAu; return 0;
L_01A298:
    if (play_sound(m, r, 0xAFu, 0x01A2A6u) < 0) return -1;             /* 0x01A298..0x01A2A6 jsr $7c16.l, sound 0xAF */
    wr16(m, a2 + 0x5Au, 0x0015u);                                      /* 0x01A2AA..0x01A2B0 move.w #$15, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_01A2B4:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x01A590u; return 0; }   /* 0x01A2B4..0x01A2BA btst.b #$7, $0(a2) ; bne.w $1a590 */
    push_long(m, r, 0x01A2C2u);                                        /* 0x01A2BE jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01A2D4;             /* 0x01A2C2..0x01A2C8 btst.b #$5, $1(a2) ; beq.b $1a2d4 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01A2CA..0x01A2D0 bclr.b #$5, $1(a2) ; bra.w $1a0ea */
    r->pc = 0x01A0EAu; return 0;
L_01A2D4:
    push_long(m, r, 0x01A2D8u);                                        /* 0x01A2D4 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x40) goto L_01A2EC;              /* 0x01A2D8..0x01A2DC cmpi.w #$40, d0 ; bgt.b $1a2ec */
    r->d[0] = 0x18u;                                                   /* 0x01A2DE moveq #$18, d0 */
    r->d[1] = 0x0u;                                                    /* 0x01A2E0 moveq #$0, d1 */
    push_long(m, r, 0x01A2E6u);                                        /* 0x01A2E2 jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x01ADFEu; return 0; } /* 0x01A2E6..0x01A2E8 tst.w d0 ; bpl.w $1adfe */
L_01A2EC:
    if (play_sound(m, r, 0xB0u, 0x01A2FAu) < 0) return -1;             /* 0x01A2EC..0x01A2FA jsr $7c16.l, sound 0xB0 */
    push_long(m, r, 0x01A302u);                                        /* 0x01A2FE jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01A306u);                                        /* 0x01A302 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x48) goto L_01A316;             /* 0x01A306..0x01A30A cmpi.w #$48, d0 ; ble.b $1a316 */
    wr16(m, a2 + 0x5Au, 0x0020u);                                      /* 0x01A30C..0x01A312 move.w #$20, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_01A316:
    wr16(m, a2 + 0x5Au, 0x0016u);                                      /* 0x01A316..0x01A31C move.w #$16, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_01A320:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x01A5CCu; return 0; }   /* 0x01A320..0x01A326 btst.b #$7, $0(a2) ; bne.w $1a5cc */
    push_long(m, r, 0x01A32Eu);                                        /* 0x01A32A jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01A340;             /* 0x01A32E..0x01A334 btst.b #$5, $1(a2) ; beq.b $1a340 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01A336..0x01A33C bclr.b #$5, $1(a2) ; bra.w $1a0ea */
    r->pc = 0x01A0EAu; return 0;
L_01A340:
    push_long(m, r, 0x01A344u);                                        /* 0x01A340 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x40) goto L_01A358;              /* 0x01A344..0x01A348 cmpi.w #$40, d0 ; bgt.b $1a358 */
    r->d[0] = 0x1Bu;                                                   /* 0x01A34A moveq #$1b, d0 */
    r->d[1] = 0x0u;                                                    /* 0x01A34C moveq #$0, d1 */
    push_long(m, r, 0x01A352u);                                        /* 0x01A34E jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) goto L_01AECE; /* 0x01A352..0x01A354 tst.w d0 ; bpl.w $1aece */
L_01A358:
    if (play_sound(m, r, 0xB1u, 0x01A366u) < 0) return -1;             /* 0x01A358..0x01A366 jsr $7c16.l, sound 0xB1 */
    push_long(m, r, 0x01A36Eu);                                        /* 0x01A36A jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01A372u);                                        /* 0x01A36E jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x50) goto L_01A382;             /* 0x01A372..0x01A376 cmpi.w #$50, d0 ; ble.b $1a382 */
    wr16(m, a2 + 0x5Au, 0x0021u);                                      /* 0x01A378..0x01A37E move.w #$21, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_01A382:
    wr16(m, a2 + 0x5Au, 0x0017u);                                      /* 0x01A382..0x01A388 move.w #$17, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_01A38C:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x01A5FEu; return 0; }   /* 0x01A38C..0x01A392 btst.b #$7, $0(a2) ; bne.w $1a5fe */
    push_long(m, r, 0x01A39Au);                                        /* 0x01A396 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01A3AC;             /* 0x01A39A..0x01A3A0 btst.b #$5, $1(a2) ; beq.b $1a3ac */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01A3A2..0x01A3A8 bclr.b #$5, $1(a2) ; bra.w $1a0ea */
    r->pc = 0x01A0EAu; return 0;
L_01A3AC:
    if (play_sound(m, r, 0xB2u, 0x01A3BAu) < 0) return -1;             /* 0x01A3AC..0x01A3BA jsr $7c16.l, sound 0xB2 */
    if (play_sound(m, r, 0x40u, 0x01A3CCu) < 0) return -1;             /* 0x01A3BE..0x01A3CC jsr $7c16.l, sound 0x40 */
    wr16(m, a2 + 0x5Au, 0x0018u);                                      /* 0x01A3D0..0x01A3D6 move.w #$18, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;

L_01AECE: {     /* the throw succeeded: A3 = the opponent, A1 = its thrown script */
    const uint32_t a3 = r->a[3];
    push_long(m, r, a2);                                               /* 0x01AECE move.l a2, -(a7) */
    push_word(m, r, 0x0022u);                                          /* 0x01AED0 move.w #$22, -(a7) */
    push_long(m, r, 0x01AED8u);                                        /* 0x01AED4 jsr $c3e.w: start task 0x22 for A2 */
    if (Kk_000C3E(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x01AED8 addq.l #$6, a7 */
    wr16(m, a3 + 0x0Cu, rd16(m, a2 + 0x0Cu));                          /* 0x01AEDA move.w $c(a2), $c(a3) */
    wr16(m, a3 + 0x0Cu, rd16(m, a3 + 0x0Cu) ^ 0x0100u);                /* 0x01AEE0 eori.w #$100, $c(a3) */
    wr16(m, a3 + 0x84u, rd16(m, a3 + 0x0Cu));                          /* 0x01AEE6 move.w $c(a3), $84(a3) */
    wr16(m, a3 + 0x1Au, 0x0029u);                                      /* 0x01AEEC move.w #$29, $1a(a3) */
    wr16(m, a2 + 0x5Au, 0x004Cu);                                      /* 0x01AEF2 move.w #$4c, $5a(a2) */
    wr16(m, a3 + 0x5Au, 0u);                                           /* 0x01AEF8 clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01AEFC move.w #$b, $10(a2) */
    wr16(m, a3 + 0x10u, 0x000Au);                                      /* 0x01AF02 move.w #$a, $10(a3) */
    wr16(m, a2 + 0xB0u, 0u);                                           /* 0x01AF08 clr.w $b0(a2) */
    wr16(m, a2 + 0xB2u, 0u);                                           /* 0x01AF0C clr.w $b2(a2) */
    wr32(m, a2 + 0xB8u, 0x01AF1Cu);                                    /* 0x01AF10 move.l #$1af1c, $b8(a2) ; DATA 0x01AF1C-0x01AF25: word table that $b8(a2) points to */
    r->pc = 0x005D7Au; return 0;                                       /* 0x01AF18 jmp $5d7a.w */
    }
}
