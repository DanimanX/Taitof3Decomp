/* ROM 0x0125F0: fighter move code reached through the jump table at 0x012392: one entry per handler: 0x0125F0
 * (animation 0x1F/0x15, sound 0xAF), 0x012644 (animation 0x20/0x16, sound 0xB0), 0x0126B0 (animation 0x21, sound
 * 0xB1). */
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

int Kk_0125F0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x012644u: goto L_012644;
    case 0x0126B0u: goto L_0126B0;
    default: goto L_0125F0;
    }
L_0125F0:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x012906u; return 0; }   /* 0x0125F0..0x0125F6 btst.b #$7, $0(a2) ; bne.w $12906 */
    push_long(m, r, 0x0125FEu);                                        /* 0x0125FA jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_012610;             /* 0x0125FE..0x012604 btst.b #$5, $1(a2) ; beq.b $12610 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x012606..0x01260C bclr.b #$5, $1(a2) ; bra.w $12384 */
    r->pc = 0x012384u; return 0;
L_012610:
    if (play_sound(m, r, 0xAFu, 0x01261Eu) < 0) return -1;             /* 0x012610..0x01261E jsr $7c16.l, sound 0xAF */
    push_long(m, r, 0x012626u);                                        /* 0x012622 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01262Au);                                        /* 0x012626 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x45) goto L_01263A;             /* 0x01262A..0x01262E cmpi.w #$45, d0 ; ble.b $1263a */
    wr16(m, a2 + 0x5Au, 0x001Fu);                                      /* 0x012630..0x012636 move.w #$1f, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_01263A:
    wr16(m, a2 + 0x5Au, 0x0015u);                                      /* 0x01263A..0x012640 move.w #$15, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_012644:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x012938u; return 0; }   /* 0x012644..0x01264A btst.b #$7, $0(a2) ; bne.w $12938 */
    push_long(m, r, 0x012652u);                                        /* 0x01264E jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_012664;             /* 0x012652..0x012658 btst.b #$5, $1(a2) ; beq.b $12664 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01265A..0x012660 bclr.b #$5, $1(a2) ; bra.w $12384 */
    r->pc = 0x012384u; return 0;
L_012664:
    push_long(m, r, 0x012668u);                                        /* 0x012664 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x40) goto L_01267C;              /* 0x012668..0x01266C cmpi.w #$40, d0 ; bgt.b $1267c */
    r->d[0] = 0xAu;                                                    /* 0x01266E moveq #$a, d0 */
    r->d[1] = 0x1u;                                                    /* 0x012670 moveq #$1, d1 */
    push_long(m, r, 0x012676u);                                        /* 0x012672 jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x013242u; return 0; } /* 0x012676..0x012678 tst.w d0 ; bpl.w $13242 */
L_01267C:
    if (play_sound(m, r, 0xB0u, 0x01268Au) < 0) return -1;             /* 0x01267C..0x01268A jsr $7c16.l, sound 0xB0 */
    push_long(m, r, 0x012692u);                                        /* 0x01268E jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x012696u);                                        /* 0x012692 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x4A) goto L_0126A6;             /* 0x012696..0x01269A cmpi.w #$4a, d0 ; ble.b $126a6 */
    wr16(m, a2 + 0x5Au, 0x0020u);                                      /* 0x01269C..0x0126A2 move.w #$20, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_0126A6:
    wr16(m, a2 + 0x5Au, 0x0016u);                                      /* 0x0126A6..0x0126AC move.w #$16, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_0126B0:
    if ((rd8(m, a2) & 0x80u) != 0u) { r->pc = 0x01296Au; return 0; }   /* 0x0126B0..0x0126B6 btst.b #$7, $0(a2) ; bne.w $1296a */
    push_long(m, r, 0x0126BEu);                                        /* 0x0126BA jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_0126D0;             /* 0x0126BE..0x0126C4 btst.b #$5, $1(a2) ; beq.b $126d0 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x0126C6..0x0126CC bclr.b #$5, $1(a2) ; bra.w $12384 */
    r->pc = 0x012384u; return 0;
L_0126D0:
    push_long(m, r, 0x0126D4u);                                        /* 0x0126D0 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x40) goto L_0126E8;              /* 0x0126D4..0x0126D8 cmpi.w #$40, d0 ; bgt.b $126e8 */
    r->d[0] = 0xAu;                                                    /* 0x0126DA moveq #$a, d0 */
    r->d[1] = 0x1u;                                                    /* 0x0126DC moveq #$1, d1 */
    push_long(m, r, 0x0126E2u);                                        /* 0x0126DE jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x013242u; return 0; } /* 0x0126E2..0x0126E4 tst.w d0 ; bpl.w $13242 */
L_0126E8:
    if (play_sound(m, r, 0xB1u, 0x0126F6u) < 0) return -1;             /* 0x0126E8..0x0126F6 jsr $7c16.l, sound 0xB1 */
    push_long(m, r, 0x0126FEu);                                        /* 0x0126FA jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x012702u);                                        /* 0x0126FE jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x50) { r->pc = 0x012712u; return 0; } /* 0x012702..0x012706 cmpi.w #$50, d0 ; ble.b $12712 */
    wr16(m, a2 + 0x5Au, 0x0021u);                                      /* 0x012708..0x01270E move.w #$21, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
}
