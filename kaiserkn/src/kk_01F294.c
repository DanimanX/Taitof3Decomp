/* ROM 0x01F294, 0x01F2E2, 0x01F2E6, 0x01F2EA, 0x01F2EE, 0x01F2F2, 0x01F36C, 0x01F388, 0x01F3A4, 0x01F3C0, 0x01F414, 0x01F480,
 * 0x01F4EC, 0x01F54C, 0x01F5AC, 0x01F5DE, 0x01F610, 0x01F642, 0x01F674: moves 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14,
 * 15, 16, 46 of the fighter move table 0x01F236. */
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

int Kk_01F294(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01F378u: goto L_01F378;
    case 0x01F394u: goto L_01F394;
    case 0x01F3B0u: goto L_01F3B0;
    case 0x01F2E2u: goto L_01F2E2;
    case 0x01F2E6u: goto L_01F2E6;
    case 0x01F2EAu: goto L_01F2EA;
    case 0x01F2EEu: goto L_01F2EE;
    case 0x01F2F2u: goto L_01F2F2;
    case 0x01F36Cu: goto L_01F36C;
    case 0x01F388u: goto L_01F388;
    case 0x01F3A4u: goto L_01F3A4;
    case 0x01F3C0u: goto L_01F3C0;
    case 0x01F414u: goto L_01F414;
    case 0x01F480u: goto L_01F480;
    case 0x01F4ECu: goto L_01F4EC;
    case 0x01F54Cu: goto L_01F54C;
    case 0x01F5ACu: goto L_01F5AC;
    case 0x01F5DEu: goto L_01F5DE;
    case 0x01F610u: goto L_01F610;
    case 0x01F642u: goto L_01F642;
    case 0x01F674u: goto L_01F674;
    case 0x01F2C6u: goto L_01F2C6;
    case 0x01F2DCu: goto L_01F2DC;
    case 0x01F36Au: goto L_01F36A;
    default: goto L_01F294;
    }
L_01F294:
    wr16(m, a2 + 0x5Au, 0x0005u);                                      /* 0x01F294 move.w #$5, $5a(a2) */
    push_long(m, r, 0x01F29Eu);                                        /* 0x01F29A jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr16(m, a2 + 0x08u, 0x0180u);                                      /* 0x01F29E move.w #$180, $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01F2A4 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01F2A8 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01F2AC clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01F2B0 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01F2B4 clr.w $62(a2) */
L_01F2B8:
    if (rd8(m, r->a[5] + 0x75E7u) != 0u) goto L_01F2CA;                /* 0x01F2B8..0x01F2BC tst.b $75e7(a5) ; bne.b $1f2ca */
    push_word(m, r, 0x0001u);                                          /* 0x01F2BE move.w #$1, -(a7) */
    push_long(m, r, 0x01F2C6u);                                        /* 0x01F2C2 jsr $a86.w (yield) */
    r->pc = 0x000A86u;
    return 0;
L_01F2C6:
    r->a[7] += 0x2u;                                                   /* 0x01F2C6..0x01F2C8 addq.l #$2, a7 ; bra.b $1f2b8 */
    goto L_01F2B8;
L_01F2CA:
    wr32(m, a2 + 0x40u, 0xFFFFD000u);                                  /* 0x01F2CA move.l #$ffffd000, $40(a2) */
L_01F2D2:
    if (rd32(m, a2 + 0x08u) == 0u) goto L_01F2DE;                      /* 0x01F2D2..0x01F2D6 tst.l $8(a2) ; beq.b $1f2de */
    push_long(m, r, 0x01F2DCu);                                        /* 0x01F2D8 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01F2DC:
    goto L_01F2D2;                                                     /* 0x01F2DC bra.b $1f2d2 */
L_01F2DE:
    r->pc = 0x005A70u; return 0;                                       /* 0x01F2DE jmp $5a70.w */
L_01F2E2:
    r->pc = 0x005606u; return 0;                                       /* 0x01F2E2 jmp $5606.w */
L_01F2E6:
    r->pc = 0x005690u; return 0;                                       /* 0x01F2E6 jmp $5690.w */
L_01F2EA:
    r->pc = 0x00569Cu; return 0;                                       /* 0x01F2EA jmp $569c.w */
L_01F2EE:
    r->pc = 0x005768u; return 0;                                       /* 0x01F2EE jmp $5768.w */
L_01F2F2:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x04u));         /* 0x01F2F2 bset.b #$2, $3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01F2F8 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01F2FC clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01F300 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01F304 clr.l $40(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                           /* 0x01F308 clr.w $a2(a2) */
    wr16(m, a2 + 0x5Au, 0x0047u);                                      /* 0x01F30C move.w #$47, $5a(a2) */
    push_long(m, r, 0x01F316u);                                        /* 0x01F312 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01F316 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x01F31A move.w #$a, $10(a2) */
    push_long(m, r, 0x01F324u);                                        /* 0x01F320 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_01F324:
    wr8(m, a2, (uint8_t)(rd8(m, a2) & 0x7Fu));                         /* 0x01F324 bclr.b #$7, $0(a2) */
    push_long(m, r, 0x01F32Eu);                                        /* 0x01F32A jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    wr8(m, a2, (uint8_t)(rd8(m, a2) | 0x80u));                         /* 0x01F32E bset.b #$7, $0(a2) */
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01F34C;             /* 0x01F334..0x01F33A btst.b #$5, $1(a2) ; beq.b $1f34c */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01F33C bclr.b #$5, $1(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x01F342 bclr.b #$2, $3(a2) */
    r->d[0] = 0x0u;                                                    /* 0x01F348 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x01F34A rts */
    r->a[7] += 4u;
    if (r->pc == 0x01F378u) goto L_01F378;
    if (r->pc == 0x01F394u) goto L_01F394;
    if (r->pc == 0x01F3B0u) goto L_01F3B0;
    return 0;
L_01F34C:
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_01F360;                      /* 0x01F34C..0x01F350 tst.w $5e(a2) ; beq.b $1f360 */
    wr8(m, a2, (uint8_t)(rd8(m, a2) & 0x7Fu));                         /* 0x01F352 bclr.b #$7, $0(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01F358 clr.w $5e(a2) */
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x01F35C moveq #$ff, d0 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x01F35E rts */
    r->a[7] += 4u;
    if (r->pc == 0x01F378u) goto L_01F378;
    if (r->pc == 0x01F394u) goto L_01F394;
    if (r->pc == 0x01F3B0u) goto L_01F3B0;
    return 0;
L_01F360:
    wr8(m, a2 + 0x67u, (uint8_t)(rd8(m, a2 + 0x67u) | 0x0Fu));         /* 0x01F360 ori.b #$f, $67(a2) */
    push_long(m, r, 0x01F36Au);                                        /* 0x01F366 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01F36A:
    goto L_01F324;                                                     /* 0x01F36A bra.b $1f324 */
L_01F36C:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_01F384;                     /* 0x01F36C..0x01F372 btst.b #$7, $0(a2) ; bne.b $1f384 */
    push_long(m, r, 0x01F378u);                                        /* 0x01F374 jsr $1f2f2(pc) */
    goto L_01F2F2;
L_01F378:
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x01F228u; return 0; } /* 0x01F378..0x01F37A tst.w d0 ; bpl.w $1f228 */
    wr16(m, a2 + 0x58u, 0x0004u);                                      /* 0x01F37E move.w #$4, $58(a2) */
L_01F384:
    r->pc = 0x0058A2u; return 0;                                       /* 0x01F384 jmp $58a2.w */
L_01F388:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_01F3A0;                     /* 0x01F388..0x01F38E btst.b #$7, $0(a2) ; bne.b $1f3a0 */
    push_long(m, r, 0x01F394u);                                        /* 0x01F390 jsr $1f2f2(pc) */
    goto L_01F2F2;
L_01F394:
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x01F228u; return 0; } /* 0x01F394..0x01F396 tst.w d0 ; bpl.w $1f228 */
    wr16(m, a2 + 0x58u, 0x0005u);                                      /* 0x01F39A move.w #$5, $58(a2) */
L_01F3A0:
    r->pc = 0x0058B8u; return 0;                                       /* 0x01F3A0 jmp $58b8.w */
L_01F3A4:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_01F3BC;                     /* 0x01F3A4..0x01F3AA btst.b #$7, $0(a2) ; bne.b $1f3bc */
    push_long(m, r, 0x01F3B0u);                                        /* 0x01F3AC jsr $1f2f2(pc) */
    goto L_01F2F2;
L_01F3B0:
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x01F228u; return 0; } /* 0x01F3B0..0x01F3B2 tst.w d0 ; bpl.w $1f228 */
    wr16(m, a2 + 0x58u, 0x0006u);                                      /* 0x01F3B6 move.w #$6, $58(a2) */
L_01F3BC:
    r->pc = 0x0058CCu; return 0;                                       /* 0x01F3BC jmp $58cc.w */
L_01F3C0:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x01F6B2u; return 0; }   /* 0x01F3C0..0x01F3C6 btst.b #$7, $0(a2) ; bne.w $1f6b2 */
    push_long(m, r, 0x01F3CEu);                                        /* 0x01F3CA jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01F3E0;             /* 0x01F3CE..0x01F3D4 btst.b #$5, $1(a2) ; beq.b $1f3e0 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01F3D6..0x01F3DC bclr.b #$5, $1(a2) ; bra.w $1f228 */
    r->pc = 0x01F228u; return 0;
L_01F3E0:
    if (play_sound(m, r, 0xABu, 0x01F3EEu) < 0) return -1;             /* 0x01F3E0..0x01F3EE jsr $7c16.l, sound 0xAB */
    push_long(m, r, 0x01F3F6u);                                        /* 0x01F3F2 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01F3FAu);                                        /* 0x01F3F6 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x3B) goto L_01F40A;             /* 0x01F3FA..0x01F3FE cmpi.w #$3b, d0 ; ble.b $1f40a */
    wr16(m, a2 + 0x5Au, 0x001Fu);                                      /* 0x01F400..0x01F406 move.w #$1f, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_01F40A:
    wr16(m, a2 + 0x5Au, 0x0015u);                                      /* 0x01F40A..0x01F410 move.w #$15, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_01F414:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x01F6E4u; return 0; }   /* 0x01F414..0x01F41A btst.b #$7, $0(a2) ; bne.w $1f6e4 */
    push_long(m, r, 0x01F422u);                                        /* 0x01F41E jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01F434;             /* 0x01F422..0x01F428 btst.b #$5, $1(a2) ; beq.b $1f434 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01F42A..0x01F430 bclr.b #$5, $1(a2) ; bra.w $1f228 */
    r->pc = 0x01F228u; return 0;
L_01F434:
    push_long(m, r, 0x01F438u);                                        /* 0x01F434 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x48) goto L_01F44C;              /* 0x01F438..0x01F43C cmpi.w #$48, d0 ; bgt.b $1f44c */
    r->d[0] = 0x29u;                                                   /* 0x01F43E moveq #$29, d0 */
    r->d[1] = 0x0u;                                                    /* 0x01F440 moveq #$0, d1 */
    push_long(m, r, 0x01F446u);                                        /* 0x01F442 jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x01FD4Au; return 0; } /* 0x01F446..0x01F448 tst.w d0 ; bpl.w $1fd4a */
L_01F44C:
    if (play_sound(m, r, 0xACu, 0x01F45Au) < 0) return -1;             /* 0x01F44C..0x01F45A jsr $7c16.l, sound 0xAC */
    push_long(m, r, 0x01F462u);                                        /* 0x01F45E jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01F466u);                                        /* 0x01F462 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x56) goto L_01F476;             /* 0x01F466..0x01F46A cmpi.w #$56, d0 ; ble.b $1f476 */
    wr16(m, a2 + 0x5Au, 0x0020u);                                      /* 0x01F46C..0x01F472 move.w #$20, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_01F476:
    wr16(m, a2 + 0x5Au, 0x0016u);                                      /* 0x01F476..0x01F47C move.w #$16, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_01F480:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x01F716u; return 0; }   /* 0x01F480..0x01F486 btst.b #$7, $0(a2) ; bne.w $1f716 */
    push_long(m, r, 0x01F48Eu);                                        /* 0x01F48A jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01F4A0;             /* 0x01F48E..0x01F494 btst.b #$5, $1(a2) ; beq.b $1f4a0 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01F496..0x01F49C bclr.b #$5, $1(a2) ; bra.w $1f228 */
    r->pc = 0x01F228u; return 0;
L_01F4A0:
    push_long(m, r, 0x01F4A4u);                                        /* 0x01F4A0 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x48) goto L_01F4B8;              /* 0x01F4A4..0x01F4A8 cmpi.w #$48, d0 ; bgt.b $1f4b8 */
    r->d[0] = 0x29u;                                                   /* 0x01F4AA moveq #$29, d0 */
    r->d[1] = 0x0u;                                                    /* 0x01F4AC moveq #$0, d1 */
    push_long(m, r, 0x01F4B2u);                                        /* 0x01F4AE jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x01FD4Au; return 0; } /* 0x01F4B2..0x01F4B4 tst.w d0 ; bpl.w $1fd4a */
L_01F4B8:
    if (play_sound(m, r, 0xADu, 0x01F4C6u) < 0) return -1;             /* 0x01F4B8..0x01F4C6 jsr $7c16.l, sound 0xAD */
    push_long(m, r, 0x01F4CEu);                                        /* 0x01F4CA jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01F4D2u);                                        /* 0x01F4CE jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x56) goto L_01F4E2;             /* 0x01F4D2..0x01F4D6 cmpi.w #$56, d0 ; ble.b $1f4e2 */
    wr16(m, a2 + 0x5Au, 0x0021u);                                      /* 0x01F4D8..0x01F4DE move.w #$21, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_01F4E2:
    wr16(m, a2 + 0x5Au, 0x0017u);                                      /* 0x01F4E2..0x01F4E8 move.w #$17, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_01F4EC:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x01F748u; return 0; }   /* 0x01F4EC..0x01F4F2 btst.b #$7, $0(a2) ; bne.w $1f748 */
    if ((int8_t)rd8(m, rd32(m, a2 + 0x2Cu) + 0x01u) >= 0) { r->pc = 0x02009Cu; return 0; } /* 0x01F4F6..0x01F4FE tst.b ([$2c, a2], $1) ; bpl.w $2009c */
    push_long(m, r, 0x01F506u);                                        /* 0x01F502 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01F518;             /* 0x01F506..0x01F50C btst.b #$5, $1(a2) ; beq.b $1f518 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01F50E..0x01F514 bclr.b #$5, $1(a2) ; bra.w $1f228 */
    r->pc = 0x01F228u; return 0;
L_01F518:
    if (play_sound(m, r, 0xAEu, 0x01F526u) < 0) return -1;             /* 0x01F518..0x01F526 jsr $7c16.l, sound 0xAE */
    push_long(m, r, 0x01F52Eu);                                        /* 0x01F52A jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01F532u);                                        /* 0x01F52E jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x56) goto L_01F542;             /* 0x01F532..0x01F536 cmpi.w #$56, d0 ; ble.b $1f542 */
    wr16(m, a2 + 0x5Au, 0x0022u);                                      /* 0x01F538..0x01F53E move.w #$22, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_01F542:
    wr16(m, a2 + 0x5Au, 0x0018u);                                      /* 0x01F542..0x01F548 move.w #$18, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_01F54C:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x01F77Au; return 0; }   /* 0x01F54C..0x01F552 btst.b #$7, $0(a2) ; bne.w $1f77a */
    if ((int8_t)rd8(m, rd32(m, a2 + 0x2Cu) + 0x01u) >= 0) { r->pc = 0x02017Cu; return 0; } /* 0x01F556..0x01F55E tst.b ([$2c, a2], $1) ; bpl.w $2017c */
    push_long(m, r, 0x01F566u);                                        /* 0x01F562 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01F578;             /* 0x01F566..0x01F56C btst.b #$5, $1(a2) ; beq.b $1f578 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01F56E..0x01F574 bclr.b #$5, $1(a2) ; bra.w $1f228 */
    r->pc = 0x01F228u; return 0;
L_01F578:
    if (play_sound(m, r, 0xAEu, 0x01F586u) < 0) return -1;             /* 0x01F578..0x01F586 jsr $7c16.l, sound 0xAE */
    push_long(m, r, 0x01F58Eu);                                        /* 0x01F58A jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01F592u);                                        /* 0x01F58E jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x56) goto L_01F5A2;             /* 0x01F592..0x01F596 cmpi.w #$56, d0 ; ble.b $1f5a2 */
    wr16(m, a2 + 0x5Au, 0x0023u);                                      /* 0x01F598..0x01F59E move.w #$23, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
L_01F5A2:
    wr16(m, a2 + 0x5Au, 0x0019u);                                      /* 0x01F5A2..0x01F5A8 move.w #$19, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
L_01F5AC:
    push_long(m, r, 0x01F5B0u);                                        /* 0x01F5AC jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01F5C2;             /* 0x01F5B0..0x01F5B6 btst.b #$5, $1(a2) ; beq.b $1f5c2 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01F5B8..0x01F5BE bclr.b #$5, $1(a2) ; bra.w $1f228 */
    r->pc = 0x01F228u; return 0;
L_01F5C2:
    if (play_sound(m, r, 0xABu, 0x01F5D0u) < 0) return -1;             /* 0x01F5C2..0x01F5D0 jsr $7c16.l, sound 0xAB */
    wr16(m, a2 + 0x5Au, 0x0029u);                                      /* 0x01F5D4..0x01F5DA move.w #$29, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_01F5DE:
    push_long(m, r, 0x01F5E2u);                                        /* 0x01F5DE jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01F5F4;             /* 0x01F5E2..0x01F5E8 btst.b #$5, $1(a2) ; beq.b $1f5f4 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01F5EA..0x01F5F0 bclr.b #$5, $1(a2) ; bra.w $1f228 */
    r->pc = 0x01F228u; return 0;
L_01F5F4:
    if (play_sound(m, r, 0xACu, 0x01F602u) < 0) return -1;             /* 0x01F5F4..0x01F602 jsr $7c16.l, sound 0xAC */
    wr16(m, a2 + 0x5Au, 0x002Au);                                      /* 0x01F606..0x01F60C move.w #$2a, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_01F610:
    push_long(m, r, 0x01F614u);                                        /* 0x01F610 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01F626;             /* 0x01F614..0x01F61A btst.b #$5, $1(a2) ; beq.b $1f626 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01F61C..0x01F622 bclr.b #$5, $1(a2) ; bra.w $1f228 */
    r->pc = 0x01F228u; return 0;
L_01F626:
    if (play_sound(m, r, 0xADu, 0x01F634u) < 0) return -1;             /* 0x01F626..0x01F634 jsr $7c16.l, sound 0xAD */
    wr16(m, a2 + 0x5Au, 0x002Bu);                                      /* 0x01F638..0x01F63E move.w #$2b, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_01F642:
    push_long(m, r, 0x01F646u);                                        /* 0x01F642 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01F658;             /* 0x01F646..0x01F64C btst.b #$5, $1(a2) ; beq.b $1f658 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01F64E..0x01F654 bclr.b #$5, $1(a2) ; bra.w $1f228 */
    r->pc = 0x01F228u; return 0;
L_01F658:
    if (play_sound(m, r, 0xAEu, 0x01F666u) < 0) return -1;             /* 0x01F658..0x01F666 jsr $7c16.l, sound 0xAE */
    wr16(m, a2 + 0x5Au, 0x002Cu);                                      /* 0x01F66A..0x01F670 move.w #$2c, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_01F674:
    push_long(m, r, 0x01F678u);                                        /* 0x01F674 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01F68A;             /* 0x01F678..0x01F67E btst.b #$5, $1(a2) ; beq.b $1f68a */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01F680..0x01F686 bclr.b #$5, $1(a2) ; bra.w $1f228 */
    r->pc = 0x01F228u; return 0;
L_01F68A:
    if (play_sound(m, r, 0xAEu, 0x01F698u) < 0) return -1;             /* 0x01F68A..0x01F698 jsr $7c16.l, sound 0xAE */
    wr16(m, a2 + 0x5Au, 0x002Du);                                      /* 0x01F69C..0x01F6A2 move.w #$2d, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
}
