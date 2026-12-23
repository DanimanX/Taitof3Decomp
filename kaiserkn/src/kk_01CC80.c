/* ROM 0x01CC80, 0x01CC84, 0x01CC88, 0x01CC8C, 0x01CC90, 0x01CC94, 0x01CD00, 0x01CD16, 0x01CD2C, 0x01CD42, 0x01CD96, 0x01CE02,
 * 0x01CE6E, 0x01CEC2: moves 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 47 of the fighter move table 0x01CC20. */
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

int Kk_01CC80(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01CD0Cu: goto L_01CD0C;
    case 0x01CD22u: goto L_01CD22;
    case 0x01CD38u: goto L_01CD38;
    case 0x01CC84u: goto L_01CC84;
    case 0x01CC88u: goto L_01CC88;
    case 0x01CC8Cu: goto L_01CC8C;
    case 0x01CC90u: goto L_01CC90;
    case 0x01CC94u: goto L_01CC94;
    case 0x01CD00u: goto L_01CD00;
    case 0x01CD16u: goto L_01CD16;
    case 0x01CD2Cu: goto L_01CD2C;
    case 0x01CD42u: goto L_01CD42;
    case 0x01CD96u: goto L_01CD96;
    case 0x01CE02u: goto L_01CE02;
    case 0x01CE6Eu: goto L_01CE6E;
    case 0x01CEC2u: goto L_01CEC2;
    case 0x01CCFEu: goto L_01CCFE;
    default: goto L_01CC80;
    }
L_01CC80:
    r->pc = 0x006640u; return 0;                                       /* 0x01CC80 jmp $6640.w */
L_01CC84:
    r->pc = 0x005606u; return 0;                                       /* 0x01CC84 jmp $5606.w */
L_01CC88:
    r->pc = 0x005690u; return 0;                                       /* 0x01CC88 jmp $5690.w */
L_01CC8C:
    r->pc = 0x00569Cu; return 0;                                       /* 0x01CC8C jmp $569c.w */
L_01CC90:
    r->pc = 0x005768u; return 0;                                       /* 0x01CC90 jmp $5768.w */
L_01CC94:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x04u));         /* 0x01CC94 bset.b #$2, $3(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFDu));         /* 0x01CC9A bclr.b #$1, $3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01CCA0 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01CCA4 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01CCA8 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01CCAC clr.l $40(a2) */
    wr16(m, a2 + 0x96u, 0u);                                           /* 0x01CCB0 clr.w $96(a2) */
    wr16(m, a2 + 0x98u, 0u);                                           /* 0x01CCB4 clr.w $98(a2) */
    wr16(m, a2 + 0x9Cu, 0u);                                           /* 0x01CCB8 clr.w $9c(a2) */
    wr16(m, a2 + 0xA0u, 0u);                                           /* 0x01CCBC clr.w $a0(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                           /* 0x01CCC0 clr.w $a2(a2) */
    wr16(m, a2 + 0xA4u, 0u);                                           /* 0x01CCC4 clr.w $a4(a2) */
    wr16(m, a2 + 0x5Au, 0x0047u);                                      /* 0x01CCC8 move.w #$47, $5a(a2) */
    push_long(m, r, 0x01CCD2u);                                        /* 0x01CCCE jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01CCD2 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x01CCD6 move.w #$a, $10(a2) */
    push_long(m, r, 0x01CCE0u);                                        /* 0x01CCDC jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_01CCE0:
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_01CCF4;                      /* 0x01CCE0..0x01CCE4 tst.w $5e(a2) ; beq.b $1ccf4 */
    wr8(m, a2, (uint8_t)(rd8(m, a2) & 0x7Fu));                         /* 0x01CCE6 bclr.b #$7, $0(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01CCEC clr.w $5e(a2) */
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x01CCF0 moveq #$ff, d0 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x01CCF2 rts */
    r->a[7] += 4u;
    if (r->pc == 0x01CD0Cu) goto L_01CD0C;
    if (r->pc == 0x01CD22u) goto L_01CD22;
    if (r->pc == 0x01CD38u) goto L_01CD38;
    return 0;
L_01CCF4:
    wr8(m, a2 + 0x67u, (uint8_t)(rd8(m, a2 + 0x67u) | 0x0Fu));         /* 0x01CCF4 ori.b #$f, $67(a2) */
    push_long(m, r, 0x01CCFEu);                                        /* 0x01CCFA jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01CCFE:
    goto L_01CCE0;                                                     /* 0x01CCFE bra.b $1cce0 */
L_01CD00:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_01CD12;                     /* 0x01CD00..0x01CD06 btst.b #$7, $0(a2) ; bne.b $1cd12 */
    push_long(m, r, 0x01CD0Cu);                                        /* 0x01CD08 jsr $1cc94(pc) */
    goto L_01CC94;
L_01CD0C:
    wr16(m, a2 + 0x58u, 0x0004u);                                      /* 0x01CD0C move.w #$4, $58(a2) */
L_01CD12:
    r->pc = 0x0058A2u; return 0;                                       /* 0x01CD12 jmp $58a2.w */
L_01CD16:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_01CD28;                     /* 0x01CD16..0x01CD1C btst.b #$7, $0(a2) ; bne.b $1cd28 */
    push_long(m, r, 0x01CD22u);                                        /* 0x01CD1E jsr $1cc94(pc) */
    goto L_01CC94;
L_01CD22:
    wr16(m, a2 + 0x58u, 0x0005u);                                      /* 0x01CD22 move.w #$5, $58(a2) */
L_01CD28:
    r->pc = 0x0058B8u; return 0;                                       /* 0x01CD28 jmp $58b8.w */
L_01CD2C:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_01CD3E;                     /* 0x01CD2C..0x01CD32 btst.b #$7, $0(a2) ; bne.b $1cd3e */
    push_long(m, r, 0x01CD38u);                                        /* 0x01CD34 jsr $1cc94(pc) */
    goto L_01CC94;
L_01CD38:
    wr16(m, a2 + 0x58u, 0x0006u);                                      /* 0x01CD38 move.w #$6, $58(a2) */
L_01CD3E:
    r->pc = 0x0058CCu; return 0;                                       /* 0x01CD3E jmp $58cc.w */
L_01CD42:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x01D014u; return 0; }   /* 0x01CD42..0x01CD48 btst.b #$7, $0(a2) ; bne.w $1d014 */
    push_long(m, r, 0x01CD50u);                                        /* 0x01CD4C jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01CD62;             /* 0x01CD50..0x01CD56 btst.b #$5, $1(a2) ; beq.b $1cd62 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01CD58..0x01CD5E bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01CD62:
    if (play_sound(m, r, 0xACu, 0x01CD70u) < 0) return -1;             /* 0x01CD62..0x01CD70 jsr $7c16.l, sound 0xAC */
    push_long(m, r, 0x01CD78u);                                        /* 0x01CD74 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01CD7Cu);                                        /* 0x01CD78 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x42) goto L_01CD8C;             /* 0x01CD7C..0x01CD80 cmpi.w #$42, d0 ; ble.b $1cd8c */
    wr16(m, a2 + 0x5Au, 0x001Fu);                                      /* 0x01CD82..0x01CD88 move.w #$1f, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_01CD8C:
    wr16(m, a2 + 0x5Au, 0x0015u);                                      /* 0x01CD8C..0x01CD92 move.w #$15, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_01CD96:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x01D05Cu; return 0; }   /* 0x01CD96..0x01CD9C btst.b #$7, $0(a2) ; bne.w $1d05c */
    push_long(m, r, 0x01CDA4u);                                        /* 0x01CDA0 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01CDB6;             /* 0x01CDA4..0x01CDAA btst.b #$5, $1(a2) ; beq.b $1cdb6 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01CDAC..0x01CDB2 bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01CDB6:
    push_long(m, r, 0x01CDBAu);                                        /* 0x01CDB6 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x44) goto L_01CDCE;              /* 0x01CDBA..0x01CDBE cmpi.w #$44, d0 ; bgt.b $1cdce */
    r->d[0] = 0x23u;                                                   /* 0x01CDC0 moveq #$23, d0 */
    r->d[1] = 0x1u;                                                    /* 0x01CDC2 moveq #$1, d1 */
    push_long(m, r, 0x01CDC8u);                                        /* 0x01CDC4 jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x01D930u; return 0; } /* 0x01CDC8..0x01CDCA tst.w d0 ; bpl.w $1d930 */
L_01CDCE:
    if (play_sound(m, r, 0xADu, 0x01CDDCu) < 0) return -1;             /* 0x01CDCE..0x01CDDC jsr $7c16.l, sound 0xAD */
    push_long(m, r, 0x01CDE4u);                                        /* 0x01CDE0 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01CDE8u);                                        /* 0x01CDE4 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x4D) goto L_01CDF8;             /* 0x01CDE8..0x01CDEC cmpi.w #$4d, d0 ; ble.b $1cdf8 */
    wr16(m, a2 + 0x5Au, 0x0020u);                                      /* 0x01CDEE..0x01CDF4 move.w #$20, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_01CDF8:
    wr16(m, a2 + 0x5Au, 0x0016u);                                      /* 0x01CDF8..0x01CDFE move.w #$16, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_01CE02:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x01D0A4u; return 0; }   /* 0x01CE02..0x01CE08 btst.b #$7, $0(a2) ; bne.w $1d0a4 */
    push_long(m, r, 0x01CE10u);                                        /* 0x01CE0C jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01CE22;             /* 0x01CE10..0x01CE16 btst.b #$5, $1(a2) ; beq.b $1ce22 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01CE18..0x01CE1E bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01CE22:
    push_long(m, r, 0x01CE26u);                                        /* 0x01CE22 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x44) goto L_01CE3A;              /* 0x01CE26..0x01CE2A cmpi.w #$44, d0 ; bgt.b $1ce3a */
    r->d[0] = 0x22u;                                                   /* 0x01CE2C moveq #$22, d0 */
    r->d[1] = 0x0u;                                                    /* 0x01CE2E moveq #$0, d1 */
    push_long(m, r, 0x01CE34u);                                        /* 0x01CE30 jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x01D6F6u; return 0; } /* 0x01CE34..0x01CE36 tst.w d0 ; bpl.w $1d6f6 */
L_01CE3A:
    if (play_sound(m, r, 0xADu, 0x01CE48u) < 0) return -1;             /* 0x01CE3A..0x01CE48 jsr $7c16.l, sound 0xAD */
    push_long(m, r, 0x01CE50u);                                        /* 0x01CE4C jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01CE54u);                                        /* 0x01CE50 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x4D) goto L_01CE64;             /* 0x01CE54..0x01CE58 cmpi.w #$4d, d0 ; ble.b $1ce64 */
    wr16(m, a2 + 0x5Au, 0x0021u);                                      /* 0x01CE5A..0x01CE60 move.w #$21, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_01CE64:
    wr16(m, a2 + 0x5Au, 0x0017u);                                      /* 0x01CE64..0x01CE6A move.w #$17, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_01CE6E:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x01D0ECu; return 0; }   /* 0x01CE6E..0x01CE74 btst.b #$7, $0(a2) ; bne.w $1d0ec */
    push_long(m, r, 0x01CE7Cu);                                        /* 0x01CE78 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01CE8E;             /* 0x01CE7C..0x01CE82 btst.b #$5, $1(a2) ; beq.b $1ce8e */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01CE84..0x01CE8A bclr.b #$5, $1(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
L_01CE8E:
    if (play_sound(m, r, 0xADu, 0x01CE9Cu) < 0) return -1;             /* 0x01CE8E..0x01CE9C jsr $7c16.l, sound 0xAD */
    push_long(m, r, 0x01CEA4u);                                        /* 0x01CEA0 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01CEA8u);                                        /* 0x01CEA4 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x43) goto L_01CEB8;             /* 0x01CEA8..0x01CEAC cmpi.w #$43, d0 ; ble.b $1ceb8 */
    wr16(m, a2 + 0x5Au, 0x0022u);                                      /* 0x01CEAE..0x01CEB4 move.w #$22, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_01CEB8:
    wr16(m, a2 + 0x5Au, 0x0018u);                                      /* 0x01CEB8..0x01CEBE move.w #$18, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_01CEC2:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x01D134u; return 0; }   /* 0x01CEC2..0x01CEC8 btst.b #$7, $0(a2) ; bne.w $1d134 */
    r->pc = 0x01DFD6u; return 0;                                       /* 0x01CECC bra.w $1dfd6 */
}
