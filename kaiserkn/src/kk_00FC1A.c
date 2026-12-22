/* ROM 0x00FC1A, 0x00FC22: move of the character with the table at 0x00EE64: grab attempts 0x55 and 0x56 at a distance of 0xA0 to 0xD4 (0x00FE84 is the second throw). */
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

int Kk_00FC1A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x00FC22u: goto L_00FC22;
    case 0x00FCD2u: goto L_00FCD2;
    default: goto L_00FC1A;
    }
L_00FC1A:
    wr16(m, a2 + 0x5Au, 0x0055u);                                      /* 0x00FC1A..0x00FC20 move.w #$55, $5a(a2) ; bra.b $fc28 */
    goto L_00FC28;
L_00FC22:
    wr16(m, a2 + 0x5Au, 0x0056u);                                      /* 0x00FC22 move.w #$56, $5a(a2) */
L_00FC28:
    push_long(m, r, 0x00FC2Cu);                                        /* 0x00FC28 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x00FC2C clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x00FC30 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x00FC34 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x00FC38 clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x000Cu);                                      /* 0x00FC3C move.w #$c, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x00FC42 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x00FC46 clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x00FC4A move.w #$b, $10(a2) */
    push_long(m, r, 0x00FC54u);                                        /* 0x00FC50 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    if (play_sound(m, r, 0xAEu, 0x00FC62u) < 0) return -1;             /* 0x00FC54..0x00FC62 jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0xA5u, 0x00FC74u) < 0) return -1;             /* 0x00FC66..0x00FC74 jsr $7c16.l, sound 0xA5 */
L_00FC78:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_00FCD4;                      /* 0x00FC78..0x00FC7C tst.w $5e(a2) ; bne.b $fcd4 */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_00FCC8;                  /* 0x00FC7E..0x00FC82 tst.b $6(a4) ; beq.b $fcc8 */
    if (rd16(m, a2 + 0x5Au) == 0x0056u) goto L_00FCAA;                 /* 0x00FC84..0x00FC8A cmpi.w #$56, $5a(a2) ; beq.b $fcaa */
    push_long(m, r, 0x00FC90u);                                        /* 0x00FC8C jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0xD4) goto L_00FCC8;              /* 0x00FC90..0x00FC94 cmpi.w #$d4, d0 ; bgt.b $fcc8 */
    if ((int16_t)(uint16_t)r->d[0] < 0xA0) goto L_00FCC8;              /* 0x00FC96..0x00FC9A cmpi.w #$a0, d0 ; blt.b $fcc8 */
    r->d[0] = 0x2u;                                                    /* 0x00FC9C moveq #$2, d0 */
    r->d[1] = 0x2u;                                                    /* 0x00FC9E moveq #$2, d1 */
    push_long(m, r, 0x00FCA4u);                                        /* 0x00FCA0 jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) goto L_00FCE0;                /* 0x00FCA4..0x00FCA6 tst.w d0 ; bpl.b $fce0 */
    goto L_00FCC8;                                                     /* 0x00FCA8 bra.b $fcc8 */
L_00FCAA:
    push_long(m, r, 0x00FCAEu);                                        /* 0x00FCAA jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0xD0) goto L_00FCC8;              /* 0x00FCAE..0x00FCB2 cmpi.w #$d0, d0 ; bgt.b $fcc8 */
    if ((int16_t)(uint16_t)r->d[0] < 0xAA) goto L_00FCC8;              /* 0x00FCB4..0x00FCB8 cmpi.w #$aa, d0 ; blt.b $fcc8 */
    r->d[0] = 0x3u;                                                    /* 0x00FCBA moveq #$3, d0 */
    r->d[1] = 0x2u;                                                    /* 0x00FCBC moveq #$2, d1 */
    push_long(m, r, 0x00FCC2u);                                        /* 0x00FCBE jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x00FE84u; return 0; } /* 0x00FCC2..0x00FCC4 tst.w d0 ; bpl.w $fe84 */
L_00FCC8:
    wr16(m, a2 + 0x66u, 0xFFFFu);                                      /* 0x00FCC8 move.w #$ffff, $66(a2) */
    push_long(m, r, 0x00FCD2u);                                        /* 0x00FCCE jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_00FCD2:
    goto L_00FC78;                                                     /* 0x00FCD2 bra.b $fc78 */
L_00FCD4:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x00FCD4 clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x00FCD8..0x00FCDC clr.w $5e(a2) ; bra.w $ee56 */
    r->pc = 0x00EE56u; return 0;
L_00FCE0:
    push_long(m, r, r->d[0]);                                          /* 0x00FCE0 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));             /* 0x00FCE4 move.w $14(a3), d0 */
    push_long(m, r, 0x00FCEEu);                                        /* 0x00FCE8 jsr $7c2e.l */
    if (Kk_007C2E(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x00FCEE movem.l (a7)+, d0 */
    r->a[7] += 4u;
    if (rd16(m, a2 + 0x5Au) != 0x0055u) { r->pc = 0x00FE84u; return 0; } /* 0x00FCF2..0x00FCF8 cmpi.w #$55, $5a(a2) ; bne.w $fe84 */
    wr16(m, a2 + 0x5Au, 0x0057u);                                      /* 0x00FCFC move.w #$57, $5a(a2) */
    push_long(m, r, 0x00FD06u);                                        /* 0x00FD02 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x04u));               /* 0x00FD06 bset.b #$2, $0(a3) */
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x01u));               /* 0x00FD0C bset.b #$0, $0(a3) */
    wr8(m, r->a[3] + 0x01u, (uint8_t)(rd8(m, r->a[3] + 0x01u) & 0xEFu)); /* 0x00FD12 bclr.b #$4, $1(a3) */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) | 0x04u));         /* 0x00FD18 bset.b #$2, $2(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x08u));         /* 0x00FD1E bset.b #$3, $3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x00FD24 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x00FD28 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x00FD2C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x00FD30 clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x00FD34 clr.w $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x00FD38 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x00FD3C move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Au);                                 /* 0x00FD42 move.w #$a, $10(a3) */
    wr16(m, a2 + 0x1Eu, 0u);                                           /* 0x00FD48 clr.w $1e(a2) */
    r->d[7] = 0x0u;                                                    /* 0x00FD4C moveq #$0, d7 */
    r->pc = 0x00FD4Eu; return 0;
}
