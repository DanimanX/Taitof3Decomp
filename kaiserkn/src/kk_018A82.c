/* ROM 0x018A82: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x0183E2: 0x018A82 (move 17), 0x018ACC (move 18), 0x018B16 (move 19), 0x018B5A (move 1A). */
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

int Kk_018A82(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x018ACCu: goto L_018ACC;
    case 0x018B16u: goto L_018B16;
    case 0x018B5Au: goto L_018B5A;
    default: goto L_018A82;
    }
L_018A82:
    push_long(m, r, 0x018A86u);                                        /* 0x018A82 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_018A98;             /* 0x018A86..0x018A8C btst.b #$5, $1(a2) ; beq.b $18a98 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x018A8E..0x018A94 bclr.b #$5, $1(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_018A98:
    push_long(m, r, 0x018A9Cu);                                        /* 0x018A98 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x3C) goto L_018AB0;              /* 0x018A9C..0x018AA0 cmpi.w #$3c, d0 ; bgt.b $18ab0 */
    r->d[0] = 0x17u;                                                   /* 0x018AA2 moveq #$17, d0 */
    r->d[1] = 0x1u;                                                    /* 0x018AA4 moveq #$1, d1 */
    push_long(m, r, 0x018AAAu);                                        /* 0x018AA6 jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x01925Au; return 0; } /* 0x018AAA..0x018AAC tst.w d0 ; bpl.w $1925a */
L_018AB0:
    if (play_sound(m, r, 0xB0u, 0x018ABEu) < 0) return -1;             /* 0x018AB0..0x018ABE jsr $7c16.l, sound 0xB0 */
    wr16(m, a2 + 0x5Au, 0x001Bu);                                      /* 0x018AC2..0x018AC8 move.w #$1b, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_018ACC:
    push_long(m, r, 0x018AD0u);                                        /* 0x018ACC jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_018AE2;             /* 0x018AD0..0x018AD6 btst.b #$5, $1(a2) ; beq.b $18ae2 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x018AD8..0x018ADE bclr.b #$5, $1(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_018AE2:
    push_long(m, r, 0x018AE6u);                                        /* 0x018AE2 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x3C) goto L_018AFA;              /* 0x018AE6..0x018AEA cmpi.w #$3c, d0 ; bgt.b $18afa */
    r->d[0] = 0x17u;                                                   /* 0x018AEC moveq #$17, d0 */
    r->d[1] = 0x1u;                                                    /* 0x018AEE moveq #$1, d1 */
    push_long(m, r, 0x018AF4u);                                        /* 0x018AF0 jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x01925Au; return 0; } /* 0x018AF4..0x018AF6 tst.w d0 ; bpl.w $1925a */
L_018AFA:
    if (play_sound(m, r, 0xB1u, 0x018B08u) < 0) return -1;             /* 0x018AFA..0x018B08 jsr $7c16.l, sound 0xB1 */
    wr16(m, a2 + 0x5Au, 0x001Cu);                                      /* 0x018B0C..0x018B12 move.w #$1c, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_018B16:
    push_long(m, r, 0x018B1Au);                                        /* 0x018B16 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_018B2C;             /* 0x018B1A..0x018B20 btst.b #$5, $1(a2) ; beq.b $18b2c */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x018B22..0x018B28 bclr.b #$5, $1(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_018B2C:
    if (play_sound(m, r, 0xB2u, 0x018B3Au) < 0) return -1;             /* 0x018B2C..0x018B3A jsr $7c16.l, sound 0xB2 */
    if (play_sound(m, r, 0x54u, 0x018B4Cu) < 0) return -1;             /* 0x018B3E..0x018B4C jsr $7c16.l, sound 0x54 */
    wr16(m, a2 + 0x5Au, 0x001Du);                                      /* 0x018B50..0x018B56 move.w #$1d, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_018B5A:
    push_long(m, r, 0x018B5Eu);                                        /* 0x018B5A jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_018B70;             /* 0x018B5E..0x018B64 btst.b #$5, $1(a2) ; beq.b $18b70 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x018B66..0x018B6C bclr.b #$5, $1(a2) ; bra.w $183d4 */
    r->pc = 0x0183D4u; return 0;
L_018B70:
    if (play_sound(m, r, 0xB2u, 0x018B7Eu) < 0) return -1;             /* 0x018B70..0x018B7E jsr $7c16.l, sound 0xB2 */
    push_long(m, r, r->d[0]);                                          /* 0x018B82 movem.l d0, -(a7) */
    r->pc = 0x018B86u; return 0;
}
