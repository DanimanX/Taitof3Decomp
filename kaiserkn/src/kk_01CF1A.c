/* ROM 0x01CF1A, 0x01CF4C, 0x01CF7E, 0x01CFB0, 0x01CFE2, 0x01D014, 0x01D05C, 0x01D0A4, 0x01D0EC, 0x01D134, 0x01D17C, 0x01D1C6,
 * 0x01D228, 0x01D28A, 0x01D2D4, 0x01D31E, 0x01D350, 0x01D382, 0x01D3B4, 0x01D3E6, 0x01D418, 0x01D44A, 0x01D47C, 0x01D4AE,
 * 0x01D4E0, 0x01D540, 0x01D544, 0x01D548, 0x01D560, 0x01D574, 0x01D588: moves 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23,
 * 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42 of the fighter move table 0x01CC20. */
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

int Kk_01CF1A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01CF1Eu: goto L_01CF1E;
    case 0x01CF4Cu: goto L_01CF4C;
    case 0x01CF50u: goto L_01CF50;
    case 0x01CF7Eu: goto L_01CF7E;
    case 0x01CF82u: goto L_01CF82;
    case 0x01CFB0u: goto L_01CFB0;
    case 0x01CFB4u: goto L_01CFB4;
    case 0x01CFE2u: goto L_01CFE2;
    case 0x01CFE6u: goto L_01CFE6;
    case 0x01D014u: goto L_01D014;
    case 0x01D01Eu: goto L_01D01E;
    case 0x01D05Cu: goto L_01D05C;
    case 0x01D066u: goto L_01D066;
    case 0x01D0A4u: goto L_01D0A4;
    case 0x01D0AEu: goto L_01D0AE;
    case 0x01D0ECu: goto L_01D0EC;
    case 0x01D0F6u: goto L_01D0F6;
    case 0x01D134u: goto L_01D134;
    case 0x01D13Eu: goto L_01D13E;
    case 0x01D17Cu: goto L_01D17C;
    case 0x01D180u: goto L_01D180;
    case 0x01D1C6u: goto L_01D1C6;
    case 0x01D1CAu: goto L_01D1CA;
    case 0x01D228u: goto L_01D228;
    case 0x01D22Cu: goto L_01D22C;
    case 0x01D28Au: goto L_01D28A;
    case 0x01D28Eu: goto L_01D28E;
    case 0x01D2D4u: goto L_01D2D4;
    case 0x01D2D8u: goto L_01D2D8;
    case 0x01D31Eu: goto L_01D31E;
    case 0x01D322u: goto L_01D322;
    case 0x01D350u: goto L_01D350;
    case 0x01D354u: goto L_01D354;
    case 0x01D382u: goto L_01D382;
    case 0x01D386u: goto L_01D386;
    case 0x01D3B4u: goto L_01D3B4;
    case 0x01D3B8u: goto L_01D3B8;
    case 0x01D3E6u: goto L_01D3E6;
    case 0x01D3EAu: goto L_01D3EA;
    case 0x01D418u: goto L_01D418;
    case 0x01D44Au: goto L_01D44A;
    case 0x01D47Cu: goto L_01D47C;
    case 0x01D4AEu: goto L_01D4AE;
    case 0x01D4E0u: goto L_01D4E0;
    case 0x01D540u: goto L_01D540;
    case 0x01D544u: goto L_01D544;
    case 0x01D548u: goto L_01D548;
    case 0x01D560u: goto L_01D560;
    case 0x01D574u: goto L_01D574;
    case 0x01D588u: goto L_01D588;
    default: goto L_01CF1A;
    }
L_01CF1A:
    push_long(m, r, 0x01CF1Eu);                                        /* 0x01CF1A jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
L_01CF1E:
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01CF30;             /* 0x01CF1E..0x01CF24 btst.b #$5, $1(a2) ; beq.b $1cf30 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01CF26..0x01CF2C bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01CF30:
    if (play_sound(m, r, 0xACu, 0x01CF3Eu) < 0) return -1;             /* 0x01CF30..0x01CF3E jsr $7c16.l, sound 0xAC */
    wr16(m, a2 + 0x5Au, 0x0029u);                                      /* 0x01CF42..0x01CF48 move.w #$29, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_01CF4C:
    push_long(m, r, 0x01CF50u);                                        /* 0x01CF4C jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
L_01CF50:
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01CF62;             /* 0x01CF50..0x01CF56 btst.b #$5, $1(a2) ; beq.b $1cf62 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01CF58..0x01CF5E bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01CF62:
    if (play_sound(m, r, 0xADu, 0x01CF70u) < 0) return -1;             /* 0x01CF62..0x01CF70 jsr $7c16.l, sound 0xAD */
    wr16(m, a2 + 0x5Au, 0x002Au);                                      /* 0x01CF74..0x01CF7A move.w #$2a, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_01CF7E:
    push_long(m, r, 0x01CF82u);                                        /* 0x01CF7E jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
L_01CF82:
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01CF94;             /* 0x01CF82..0x01CF88 btst.b #$5, $1(a2) ; beq.b $1cf94 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01CF8A..0x01CF90 bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01CF94:
    if (play_sound(m, r, 0xAEu, 0x01CFA2u) < 0) return -1;             /* 0x01CF94..0x01CFA2 jsr $7c16.l, sound 0xAE */
    wr16(m, a2 + 0x5Au, 0x002Bu);                                      /* 0x01CFA6..0x01CFAC move.w #$2b, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_01CFB0:
    push_long(m, r, 0x01CFB4u);                                        /* 0x01CFB0 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
L_01CFB4:
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01CFC6;             /* 0x01CFB4..0x01CFBA btst.b #$5, $1(a2) ; beq.b $1cfc6 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01CFBC..0x01CFC2 bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01CFC6:
    if (play_sound(m, r, 0xAEu, 0x01CFD4u) < 0) return -1;             /* 0x01CFC6..0x01CFD4 jsr $7c16.l, sound 0xAE */
    wr16(m, a2 + 0x5Au, 0x002Cu);                                      /* 0x01CFD8..0x01CFDE move.w #$2c, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_01CFE2:
    push_long(m, r, 0x01CFE6u);                                        /* 0x01CFE2 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
L_01CFE6:
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01CFF8;             /* 0x01CFE6..0x01CFEC btst.b #$5, $1(a2) ; beq.b $1cff8 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01CFEE..0x01CFF4 bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01CFF8:
    if (play_sound(m, r, 0xAEu, 0x01D006u) < 0) return -1;             /* 0x01CFF8..0x01D006 jsr $7c16.l, sound 0xAE */
    wr16(m, a2 + 0x5Au, 0x002Du);                                      /* 0x01D00A..0x01D010 move.w #$2d, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
L_01D014:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01CD42u; return 0; }      /* 0x01D014..0x01D016 tst.b (a2) ; bpl.w $1cd42 */
    push_long(m, r, 0x01D01Eu);                                        /* 0x01D01A jsr $74ee.w */
    if (Kk_0074EE(m, r) < 0) return -1;
L_01D01E:
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01D030;             /* 0x01D01E..0x01D024 btst.b #$5, $1(a2) ; beq.b $1d030 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01D026..0x01D02C bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01D030:
    if (play_sound(m, r, 0xABu, 0x01D03Eu) < 0) return -1;             /* 0x01D030..0x01D03E jsr $7c16.l, sound 0xAB */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01D052;                      /* 0x01D042..0x01D046 tst.l $34(a2) ; bne.b $1d052 */
    wr16(m, a2 + 0x5Au, 0x0033u);                                      /* 0x01D048..0x01D04E move.w #$33, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_01D052:
    wr16(m, a2 + 0x5Au, 0x003Du);                                      /* 0x01D052..0x01D058 move.w #$3d, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_01D05C:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01CD96u; return 0; }      /* 0x01D05C..0x01D05E tst.b (a2) ; bpl.w $1cd96 */
    push_long(m, r, 0x01D066u);                                        /* 0x01D062 jsr $74ee.w */
    if (Kk_0074EE(m, r) < 0) return -1;
L_01D066:
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01D078;             /* 0x01D066..0x01D06C btst.b #$5, $1(a2) ; beq.b $1d078 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01D06E..0x01D074 bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01D078:
    if (play_sound(m, r, 0xADu, 0x01D086u) < 0) return -1;             /* 0x01D078..0x01D086 jsr $7c16.l, sound 0xAD */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01D09A;                      /* 0x01D08A..0x01D08E tst.l $34(a2) ; bne.b $1d09a */
    wr16(m, a2 + 0x5Au, 0x0034u);                                      /* 0x01D090..0x01D096 move.w #$34, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
L_01D09A:
    wr16(m, a2 + 0x5Au, 0x003Eu);                                      /* 0x01D09A..0x01D0A0 move.w #$3e, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
L_01D0A4:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01CE02u; return 0; }      /* 0x01D0A4..0x01D0A6 tst.b (a2) ; bpl.w $1ce02 */
    push_long(m, r, 0x01D0AEu);                                        /* 0x01D0AA jsr $74ee.w */
    if (Kk_0074EE(m, r) < 0) return -1;
L_01D0AE:
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01D0C0;             /* 0x01D0AE..0x01D0B4 btst.b #$5, $1(a2) ; beq.b $1d0c0 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01D0B6..0x01D0BC bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01D0C0:
    if (play_sound(m, r, 0xAEu, 0x01D0CEu) < 0) return -1;             /* 0x01D0C0..0x01D0CE jsr $7c16.l, sound 0xAE */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01D0E2;                      /* 0x01D0D2..0x01D0D6 tst.l $34(a2) ; bne.b $1d0e2 */
    wr16(m, a2 + 0x5Au, 0x0035u);                                      /* 0x01D0D8..0x01D0DE move.w #$35, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_01D0E2:
    wr16(m, a2 + 0x5Au, 0x003Fu);                                      /* 0x01D0E2..0x01D0E8 move.w #$3f, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_01D0EC:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01CE6Eu; return 0; }      /* 0x01D0EC..0x01D0EE tst.b (a2) ; bpl.w $1ce6e */
    push_long(m, r, 0x01D0F6u);                                        /* 0x01D0F2 jsr $74ee.w */
    if (Kk_0074EE(m, r) < 0) return -1;
L_01D0F6:
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01D108;             /* 0x01D0F6..0x01D0FC btst.b #$5, $1(a2) ; beq.b $1d108 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01D0FE..0x01D104 bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01D108:
    if (play_sound(m, r, 0xAEu, 0x01D116u) < 0) return -1;             /* 0x01D108..0x01D116 jsr $7c16.l, sound 0xAE */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01D12A;                      /* 0x01D11A..0x01D11E tst.l $34(a2) ; bne.b $1d12a */
    wr16(m, a2 + 0x5Au, 0x0036u);                                      /* 0x01D120..0x01D126 move.w #$36, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
L_01D12A:
    wr16(m, a2 + 0x5Au, 0x0040u);                                      /* 0x01D12A..0x01D130 move.w #$40, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
L_01D134:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01CEC2u; return 0; }      /* 0x01D134..0x01D136 tst.b (a2) ; bpl.w $1cec2 */
    push_long(m, r, 0x01D13Eu);                                        /* 0x01D13A jsr $74ee.w */
    if (Kk_0074EE(m, r) < 0) return -1;
L_01D13E:
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01D150;             /* 0x01D13E..0x01D144 btst.b #$5, $1(a2) ; beq.b $1d150 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01D146..0x01D14C bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01D150:
    if (play_sound(m, r, 0xAEu, 0x01D15Eu) < 0) return -1;             /* 0x01D150..0x01D15E jsr $7c16.l, sound 0xAE */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01D172;                      /* 0x01D162..0x01D166 tst.l $34(a2) ; bne.b $1d172 */
    wr16(m, a2 + 0x5Au, 0x0037u);                                      /* 0x01D168..0x01D16E move.w #$37, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_01D172:
    wr16(m, a2 + 0x5Au, 0x0041u);                                      /* 0x01D172..0x01D178 move.w #$41, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_01D17C:
    push_long(m, r, 0x01D180u);                                        /* 0x01D17C jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
L_01D180:
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01D192;             /* 0x01D180..0x01D186 btst.b #$5, $1(a2) ; beq.b $1d192 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01D188..0x01D18E bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01D192:
    if (play_sound(m, r, 0xADu, 0x01D1A0u) < 0) return -1;             /* 0x01D192..0x01D1A0 jsr $7c16.l, sound 0xAD */
    push_long(m, r, 0x01D1A8u);                                        /* 0x01D1A4 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01D1ACu);                                        /* 0x01D1A8 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x4E) goto L_01D1BC;             /* 0x01D1AC..0x01D1B0 cmpi.w #$4e, d0 ; ble.b $1d1bc */
    wr16(m, a2 + 0x5Au, 0x0024u);                                      /* 0x01D1B2..0x01D1B8 move.w #$24, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_01D1BC:
    wr16(m, a2 + 0x5Au, 0x001Au);                                      /* 0x01D1BC..0x01D1C2 move.w #$1a, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_01D1C6:
    push_long(m, r, 0x01D1CAu);                                        /* 0x01D1C6 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
L_01D1CA:
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01D1DC;             /* 0x01D1CA..0x01D1D0 btst.b #$5, $1(a2) ; beq.b $1d1dc */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01D1D2..0x01D1D8 bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01D1DC:
    push_long(m, r, 0x01D1E0u);                                        /* 0x01D1DC jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x78) goto L_01D1F4;              /* 0x01D1E0..0x01D1E4 cmpi.w #$78, d0 ; bgt.b $1d1f4 */
    r->d[0] = 0x25u;                                                   /* 0x01D1E6 moveq #$25, d0 */
    r->d[1] = 0x1u;                                                    /* 0x01D1E8 moveq #$1, d1 */
    push_long(m, r, 0x01D1EEu);                                        /* 0x01D1EA jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x01D97Cu; return 0; } /* 0x01D1EE..0x01D1F0 tst.w d0 ; bpl.w $1d97c */
L_01D1F4:
    if (play_sound(m, r, 0xAEu, 0x01D202u) < 0) return -1;             /* 0x01D1F4..0x01D202 jsr $7c16.l, sound 0xAE */
    push_long(m, r, 0x01D20Au);                                        /* 0x01D206 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01D20Eu);                                        /* 0x01D20A jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x4E) goto L_01D21E;             /* 0x01D20E..0x01D212 cmpi.w #$4e, d0 ; ble.b $1d21e */
    wr16(m, a2 + 0x5Au, 0x0025u);                                      /* 0x01D214..0x01D21A move.w #$25, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_01D21E:
    wr16(m, a2 + 0x5Au, 0x001Bu);                                      /* 0x01D21E..0x01D224 move.w #$1b, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_01D228:
    push_long(m, r, 0x01D22Cu);                                        /* 0x01D228 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
L_01D22C:
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01D23E;             /* 0x01D22C..0x01D232 btst.b #$5, $1(a2) ; beq.b $1d23e */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01D234..0x01D23A bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01D23E:
    push_long(m, r, 0x01D242u);                                        /* 0x01D23E jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x78) goto L_01D256;              /* 0x01D242..0x01D246 cmpi.w #$78, d0 ; bgt.b $1d256 */
    r->d[0] = 0x27u;                                                   /* 0x01D248 moveq #$27, d0 */
    r->d[1] = 0x1u;                                                    /* 0x01D24A moveq #$1, d1 */
    push_long(m, r, 0x01D250u);                                        /* 0x01D24C jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x01DC8Cu; return 0; } /* 0x01D250..0x01D252 tst.w d0 ; bpl.w $1dc8c */
L_01D256:
    if (play_sound(m, r, 0xAEu, 0x01D264u) < 0) return -1;             /* 0x01D256..0x01D264 jsr $7c16.l, sound 0xAE */
    push_long(m, r, 0x01D26Cu);                                        /* 0x01D268 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01D270u);                                        /* 0x01D26C jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x4E) goto L_01D280;             /* 0x01D270..0x01D274 cmpi.w #$4e, d0 ; ble.b $1d280 */
    wr16(m, a2 + 0x5Au, 0x0026u);                                      /* 0x01D276..0x01D27C move.w #$26, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_01D280:
    wr16(m, a2 + 0x5Au, 0x001Cu);                                      /* 0x01D280..0x01D286 move.w #$1c, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_01D28A:
    push_long(m, r, 0x01D28Eu);                                        /* 0x01D28A jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
L_01D28E:
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01D2A0;             /* 0x01D28E..0x01D294 btst.b #$5, $1(a2) ; beq.b $1d2a0 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01D296..0x01D29C bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01D2A0:
    if (play_sound(m, r, 0xAEu, 0x01D2AEu) < 0) return -1;             /* 0x01D2A0..0x01D2AE jsr $7c16.l, sound 0xAE */
    push_long(m, r, 0x01D2B6u);                                        /* 0x01D2B2 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01D2BAu);                                        /* 0x01D2B6 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x46) goto L_01D2CA;             /* 0x01D2BA..0x01D2BE cmpi.w #$46, d0 ; ble.b $1d2ca */
    wr16(m, a2 + 0x5Au, 0x0027u);                                      /* 0x01D2C0..0x01D2C6 move.w #$27, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_01D2CA:
    wr16(m, a2 + 0x5Au, 0x001Du);                                      /* 0x01D2CA..0x01D2D0 move.w #$1d, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_01D2D4:
    push_long(m, r, 0x01D2D8u);                                        /* 0x01D2D4 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
L_01D2D8:
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01D2EA;             /* 0x01D2D8..0x01D2DE btst.b #$5, $1(a2) ; beq.b $1d2ea */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01D2E0..0x01D2E6 bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01D2EA:
    if (play_sound(m, r, 0xAEu, 0x01D2F8u) < 0) return -1;             /* 0x01D2EA..0x01D2F8 jsr $7c16.l, sound 0xAE */
    push_long(m, r, 0x01D300u);                                        /* 0x01D2FC jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01D304u);                                        /* 0x01D300 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x55) goto L_01D314;             /* 0x01D304..0x01D308 cmpi.w #$55, d0 ; ble.b $1d314 */
    wr16(m, a2 + 0x5Au, 0x0028u);                                      /* 0x01D30A..0x01D310 move.w #$28, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
L_01D314:
    wr16(m, a2 + 0x5Au, 0x001Eu);                                      /* 0x01D314..0x01D31A move.w #$1e, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
L_01D31E:
    push_long(m, r, 0x01D322u);                                        /* 0x01D31E jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
L_01D322:
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01D334;             /* 0x01D322..0x01D328 btst.b #$5, $1(a2) ; beq.b $1d334 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01D32A..0x01D330 bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01D334:
    if (play_sound(m, r, 0xABu, 0x01D342u) < 0) return -1;             /* 0x01D334..0x01D342 jsr $7c16.l, sound 0xAB */
    wr16(m, a2 + 0x5Au, 0x002Eu);                                      /* 0x01D346..0x01D34C move.w #$2e, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_01D350:
    push_long(m, r, 0x01D354u);                                        /* 0x01D350 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
L_01D354:
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01D366;             /* 0x01D354..0x01D35A btst.b #$5, $1(a2) ; beq.b $1d366 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01D35C..0x01D362 bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01D366:
    if (play_sound(m, r, 0xACu, 0x01D374u) < 0) return -1;             /* 0x01D366..0x01D374 jsr $7c16.l, sound 0xAC */
    wr16(m, a2 + 0x5Au, 0x002Fu);                                      /* 0x01D378..0x01D37E move.w #$2f, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_01D382:
    push_long(m, r, 0x01D386u);                                        /* 0x01D382 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
L_01D386:
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01D398;             /* 0x01D386..0x01D38C btst.b #$5, $1(a2) ; beq.b $1d398 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01D38E..0x01D394 bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01D398:
    if (play_sound(m, r, 0xADu, 0x01D3A6u) < 0) return -1;             /* 0x01D398..0x01D3A6 jsr $7c16.l, sound 0xAD */
    wr16(m, a2 + 0x5Au, 0x0030u);                                      /* 0x01D3AA..0x01D3B0 move.w #$30, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_01D3B4:
    push_long(m, r, 0x01D3B8u);                                        /* 0x01D3B4 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
L_01D3B8:
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01D3CA;             /* 0x01D3B8..0x01D3BE btst.b #$5, $1(a2) ; beq.b $1d3ca */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01D3C0..0x01D3C6 bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01D3CA:
    if (play_sound(m, r, 0xAEu, 0x01D3D8u) < 0) return -1;             /* 0x01D3CA..0x01D3D8 jsr $7c16.l, sound 0xAE */
    wr16(m, a2 + 0x5Au, 0x0031u);                                      /* 0x01D3DC..0x01D3E2 move.w #$31, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_01D3E6:
    push_long(m, r, 0x01D3EAu);                                        /* 0x01D3E6 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
L_01D3EA:
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01D3FC;             /* 0x01D3EA..0x01D3F0 btst.b #$5, $1(a2) ; beq.b $1d3fc */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01D3F2..0x01D3F8 bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01D3FC:
    if (play_sound(m, r, 0xAEu, 0x01D40Au) < 0) return -1;             /* 0x01D3FC..0x01D40A jsr $7c16.l, sound 0xAE */
    wr16(m, a2 + 0x5Au, 0x0032u);                                      /* 0x01D40E..0x01D414 move.w #$32, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
L_01D418:
    if ((int8_t)rd8(m, a2) >= 0) goto L_01D17C;                        /* 0x01D418..0x01D41A tst.b (a2) ; bpl.w $1d17c */
    if (play_sound(m, r, 0xADu, 0x01D42Cu) < 0) return -1;             /* 0x01D41E..0x01D42C jsr $7c16.l, sound 0xAD */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01D440;                      /* 0x01D430..0x01D434 tst.l $34(a2) ; bne.b $1d440 */
    wr16(m, a2 + 0x5Au, 0x0038u);                                      /* 0x01D436..0x01D43C move.w #$38, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_01D440:
    wr16(m, a2 + 0x5Au, 0x0042u);                                      /* 0x01D440..0x01D446 move.w #$42, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_01D44A:
    if ((int8_t)rd8(m, a2) >= 0) goto L_01D1C6;                        /* 0x01D44A..0x01D44C tst.b (a2) ; bpl.w $1d1c6 */
    if (play_sound(m, r, 0xADu, 0x01D45Eu) < 0) return -1;             /* 0x01D450..0x01D45E jsr $7c16.l, sound 0xAD */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01D472;                      /* 0x01D462..0x01D466 tst.l $34(a2) ; bne.b $1d472 */
    wr16(m, a2 + 0x5Au, 0x0039u);                                      /* 0x01D468..0x01D46E move.w #$39, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
L_01D472:
    wr16(m, a2 + 0x5Au, 0x0043u);                                      /* 0x01D472..0x01D478 move.w #$43, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
L_01D47C:
    if ((int8_t)rd8(m, a2) >= 0) goto L_01D228;                        /* 0x01D47C..0x01D47E tst.b (a2) ; bpl.w $1d228 */
    if (play_sound(m, r, 0xADu, 0x01D490u) < 0) return -1;             /* 0x01D482..0x01D490 jsr $7c16.l, sound 0xAD */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01D4A4;                      /* 0x01D494..0x01D498 tst.l $34(a2) ; bne.b $1d4a4 */
    wr16(m, a2 + 0x5Au, 0x003Au);                                      /* 0x01D49A..0x01D4A0 move.w #$3a, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_01D4A4:
    wr16(m, a2 + 0x5Au, 0x0044u);                                      /* 0x01D4A4..0x01D4AA move.w #$44, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_01D4AE:
    if ((int8_t)rd8(m, a2) >= 0) goto L_01D28A;                        /* 0x01D4AE..0x01D4B0 tst.b (a2) ; bpl.w $1d28a */
    if (play_sound(m, r, 0xADu, 0x01D4C2u) < 0) return -1;             /* 0x01D4B4..0x01D4C2 jsr $7c16.l, sound 0xAD */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01D4D6;                      /* 0x01D4C6..0x01D4CA tst.l $34(a2) ; bne.b $1d4d6 */
    wr16(m, a2 + 0x5Au, 0x003Bu);                                      /* 0x01D4CC..0x01D4D2 move.w #$3b, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
L_01D4D6:
    wr16(m, a2 + 0x5Au, 0x0045u);                                      /* 0x01D4D6..0x01D4DC move.w #$45, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
L_01D4E0:
    if ((int8_t)rd8(m, a2) >= 0) goto L_01D2D4;                        /* 0x01D4E0..0x01D4E2 tst.b (a2) ; bpl.w $1d2d4 */
    if ((int32_t)rd32(m, a2 + 0x08u) < 0x4C0000) goto L_01D514;        /* 0x01D4E6..0x01D4EE cmpi.l #$4c0000, $8(a2) ; blt.b $1d514 */
    if ((rd8(m, a2 + 0x03u) & 0x02u) != 0u) goto L_01D514;             /* 0x01D4F0..0x01D4F6 btst.b #$1, $3(a2) ; bne.b $1d514 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x69u);            /* 0x01D4F8 move.b $69(a2), d0 */
    if ((r->d[0] & 0x01u) != 0u) goto L_01D514;                        /* 0x01D4FC..0x01D500 btst.b #$0, d0 ; bne.b $1d514 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x67u);            /* 0x01D502 move.b $67(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[0];    /* 0x01D506 not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x0Fu); /* 0x01D508 andi.b #$f, d0 */
    if ((r->d[0] & 0x02u) != 0u) { r->pc = 0x01D60Au; return 0; }      /* 0x01D50C..0x01D510 btst.b #$1, d0 ; bne.w $1d60a */
L_01D514:
    if (play_sound(m, r, 0xADu, 0x01D522u) < 0) return -1;             /* 0x01D514..0x01D522 jsr $7c16.l, sound 0xAD */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01D536;                      /* 0x01D526..0x01D52A tst.l $34(a2) ; bne.b $1d536 */
    wr16(m, a2 + 0x5Au, 0x003Cu);                                      /* 0x01D52C..0x01D532 move.w #$3c, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_01D536:
    wr16(m, a2 + 0x5Au, 0x0046u);                                      /* 0x01D536..0x01D53C move.w #$46, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_01D540:
    r->pc = 0x005FA4u; return 0;                                       /* 0x01D540 jmp $5fa4.w */
L_01D544:
    r->pc = 0x005FA4u; return 0;                                       /* 0x01D544 jmp $5fa4.w */
L_01D548:
    wr32(m, a2 + 0xB8u, 0x1D59Cu);                                     /* 0x01D548 move.l #$1d59c, $b8(a2) */
    wr16(m, a2 + 0x5Au, 0x0010u);                                      /* 0x01D550 move.w #$10, $5a(a2) */
    wr16(m, a2 + 0x10u, 0x000Cu);                                      /* 0x01D556..0x01D55C move.w #$c, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_01D560:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01D560 clr.l $b8(a2) */
    wr16(m, a2 + 0x5Au, 0x0011u);                                      /* 0x01D564 move.w #$11, $5a(a2) */
    wr16(m, a2 + 0x10u, 0x000Cu);                                      /* 0x01D56A..0x01D570 move.w #$c, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_01D574:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01D574 clr.l $b8(a2) */
    wr16(m, a2 + 0x5Au, 0x0012u);                                      /* 0x01D578 move.w #$12, $5a(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x01D57E..0x01D584 move.w #$a, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_01D588:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01D588 clr.l $b8(a2) */
    wr16(m, a2 + 0x5Au, 0x0013u);                                      /* 0x01D58C move.w #$13, $5a(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x01D592..0x01D598 move.w #$a, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
}
