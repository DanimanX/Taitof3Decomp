/* ROM 0x01F6B2, 0x01F6E4, 0x01F716, 0x01F748, 0x01F77A, 0x01F7AC, 0x01F7DE, 0x01F840, 0x01F8A2, 0x01F8EC: moves 17, 18, 19, 20,
 * 21, 22, 23, 24, 25, 26 of the fighter move table 0x01F236. */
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

int Kk_01F6B2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01F6E4u: goto L_01F6E4;
    case 0x01F716u: goto L_01F716;
    case 0x01F748u: goto L_01F748;
    case 0x01F77Au: goto L_01F77A;
    case 0x01F7ACu: goto L_01F7AC;
    case 0x01F7DEu: goto L_01F7DE;
    case 0x01F840u: goto L_01F840;
    case 0x01F8A2u: goto L_01F8A2;
    case 0x01F8ECu: goto L_01F8EC;
    default: goto L_01F6B2;
    }
L_01F6B2:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01F3C0u; return 0; }      /* 0x01F6B2..0x01F6B4 tst.b (a2) ; bpl.w $1f3c0 */
    if (play_sound(m, r, 0xABu, 0x01F6C6u) < 0) return -1;             /* 0x01F6B8..0x01F6C6 jsr $7c16.l, sound 0xAB */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01F6DA;                      /* 0x01F6CA..0x01F6CE tst.l $34(a2) ; bne.b $1f6da */
    wr16(m, a2 + 0x5Au, 0x0033u);                                      /* 0x01F6D0..0x01F6D6 move.w #$33, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_01F6DA:
    wr16(m, a2 + 0x5Au, 0x003Du);                                      /* 0x01F6DA..0x01F6E0 move.w #$3d, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_01F6E4:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01F414u; return 0; }      /* 0x01F6E4..0x01F6E6 tst.b (a2) ; bpl.w $1f414 */
    if (play_sound(m, r, 0xACu, 0x01F6F8u) < 0) return -1;             /* 0x01F6EA..0x01F6F8 jsr $7c16.l, sound 0xAC */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01F70C;                      /* 0x01F6FC..0x01F700 tst.l $34(a2) ; bne.b $1f70c */
    wr16(m, a2 + 0x5Au, 0x0034u);                                      /* 0x01F702..0x01F708 move.w #$34, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
L_01F70C:
    wr16(m, a2 + 0x5Au, 0x003Eu);                                      /* 0x01F70C..0x01F712 move.w #$3e, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
L_01F716:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01F480u; return 0; }      /* 0x01F716..0x01F718 tst.b (a2) ; bpl.w $1f480 */
    if (play_sound(m, r, 0xADu, 0x01F72Au) < 0) return -1;             /* 0x01F71C..0x01F72A jsr $7c16.l, sound 0xAD */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01F73E;                      /* 0x01F72E..0x01F732 tst.l $34(a2) ; bne.b $1f73e */
    wr16(m, a2 + 0x5Au, 0x0035u);                                      /* 0x01F734..0x01F73A move.w #$35, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_01F73E:
    wr16(m, a2 + 0x5Au, 0x003Fu);                                      /* 0x01F73E..0x01F744 move.w #$3f, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_01F748:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01F4ECu; return 0; }      /* 0x01F748..0x01F74A tst.b (a2) ; bpl.w $1f4ec */
    if (play_sound(m, r, 0xAEu, 0x01F75Cu) < 0) return -1;             /* 0x01F74E..0x01F75C jsr $7c16.l, sound 0xAE */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01F770;                      /* 0x01F760..0x01F764 tst.l $34(a2) ; bne.b $1f770 */
    wr16(m, a2 + 0x5Au, 0x0036u);                                      /* 0x01F766..0x01F76C move.w #$36, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
L_01F770:
    wr16(m, a2 + 0x5Au, 0x0040u);                                      /* 0x01F770..0x01F776 move.w #$40, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
L_01F77A:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01F54Cu; return 0; }      /* 0x01F77A..0x01F77C tst.b (a2) ; bpl.w $1f54c */
    if (play_sound(m, r, 0xAEu, 0x01F78Eu) < 0) return -1;             /* 0x01F780..0x01F78E jsr $7c16.l, sound 0xAE */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01F7A2;                      /* 0x01F792..0x01F796 tst.l $34(a2) ; bne.b $1f7a2 */
    wr16(m, a2 + 0x5Au, 0x0037u);                                      /* 0x01F798..0x01F79E move.w #$37, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_01F7A2:
    wr16(m, a2 + 0x5Au, 0x0041u);                                      /* 0x01F7A2..0x01F7A8 move.w #$41, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_01F7AC:
    push_long(m, r, 0x01F7B0u);                                        /* 0x01F7AC jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01F7C2;             /* 0x01F7B0..0x01F7B6 btst.b #$5, $1(a2) ; beq.b $1f7c2 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01F7B8..0x01F7BE bclr.b #$5, $1(a2) ; bra.w $1f228 */
    r->pc = 0x01F228u; return 0;
L_01F7C2:
    if (play_sound(m, r, 0xABu, 0x01F7D0u) < 0) return -1;             /* 0x01F7C2..0x01F7D0 jsr $7c16.l, sound 0xAB */
    wr16(m, a2 + 0x5Au, 0x001Au);                                      /* 0x01F7D4..0x01F7DA move.w #$1a, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_01F7DE:
    push_long(m, r, 0x01F7E2u);                                        /* 0x01F7DE jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01F7F4;             /* 0x01F7E2..0x01F7E8 btst.b #$5, $1(a2) ; beq.b $1f7f4 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01F7EA..0x01F7F0 bclr.b #$5, $1(a2) ; bra.w $1f228 */
    r->pc = 0x01F228u; return 0;
L_01F7F4:
    push_long(m, r, 0x01F7F8u);                                        /* 0x01F7F4 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x48) goto L_01F80C;              /* 0x01F7F8..0x01F7FC cmpi.w #$48, d0 ; bgt.b $1f80c */
    r->d[0] = 0x2Au;                                                   /* 0x01F7FE moveq #$2a, d0 */
    r->d[1] = 0x1u;                                                    /* 0x01F800 moveq #$1, d1 */
    push_long(m, r, 0x01F806u);                                        /* 0x01F802 jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x01FD9Cu; return 0; } /* 0x01F806..0x01F808 tst.w d0 ; bpl.w $1fd9c */
L_01F80C:
    if (play_sound(m, r, 0xACu, 0x01F81Au) < 0) return -1;             /* 0x01F80C..0x01F81A jsr $7c16.l, sound 0xAC */
    push_long(m, r, 0x01F822u);                                        /* 0x01F81E jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01F826u);                                        /* 0x01F822 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x4B) goto L_01F836;             /* 0x01F826..0x01F82A cmpi.w #$4b, d0 ; ble.b $1f836 */
    wr16(m, a2 + 0x5Au, 0x0025u);                                      /* 0x01F82C..0x01F832 move.w #$25, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_01F836:
    wr16(m, a2 + 0x5Au, 0x001Bu);                                      /* 0x01F836..0x01F83C move.w #$1b, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_01F840:
    push_long(m, r, 0x01F844u);                                        /* 0x01F840 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01F856;             /* 0x01F844..0x01F84A btst.b #$5, $1(a2) ; beq.b $1f856 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01F84C..0x01F852 bclr.b #$5, $1(a2) ; bra.w $1f228 */
    r->pc = 0x01F228u; return 0;
L_01F856:
    push_long(m, r, 0x01F85Au);                                        /* 0x01F856 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x48) goto L_01F86E;              /* 0x01F85A..0x01F85E cmpi.w #$48, d0 ; bgt.b $1f86e */
    r->d[0] = 0x2Au;                                                   /* 0x01F860 moveq #$2a, d0 */
    r->d[1] = 0x1u;                                                    /* 0x01F862 moveq #$1, d1 */
    push_long(m, r, 0x01F868u);                                        /* 0x01F864 jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x01FD9Cu; return 0; } /* 0x01F868..0x01F86A tst.w d0 ; bpl.w $1fd9c */
L_01F86E:
    if (play_sound(m, r, 0xADu, 0x01F87Cu) < 0) return -1;             /* 0x01F86E..0x01F87C jsr $7c16.l, sound 0xAD */
    push_long(m, r, 0x01F884u);                                        /* 0x01F880 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01F888u);                                        /* 0x01F884 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x4B) goto L_01F898;             /* 0x01F888..0x01F88C cmpi.w #$4b, d0 ; ble.b $1f898 */
    wr16(m, a2 + 0x5Au, 0x0026u);                                      /* 0x01F88E..0x01F894 move.w #$26, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_01F898:
    wr16(m, a2 + 0x5Au, 0x001Cu);                                      /* 0x01F898..0x01F89E move.w #$1c, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_01F8A2:
    push_long(m, r, 0x01F8A6u);                                        /* 0x01F8A2 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01F8B8;             /* 0x01F8A6..0x01F8AC btst.b #$5, $1(a2) ; beq.b $1f8b8 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01F8AE..0x01F8B4 bclr.b #$5, $1(a2) ; bra.w $1f228 */
    r->pc = 0x01F228u; return 0;
L_01F8B8:
    if (play_sound(m, r, 0xAEu, 0x01F8C6u) < 0) return -1;             /* 0x01F8B8..0x01F8C6 jsr $7c16.l, sound 0xAE */
    push_long(m, r, 0x01F8CEu);                                        /* 0x01F8CA jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01F8D2u);                                        /* 0x01F8CE jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x4B) goto L_01F8E2;             /* 0x01F8D2..0x01F8D6 cmpi.w #$4b, d0 ; ble.b $1f8e2 */
    wr16(m, a2 + 0x5Au, 0x0027u);                                      /* 0x01F8D8..0x01F8DE move.w #$27, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_01F8E2:
    wr16(m, a2 + 0x5Au, 0x001Du);                                      /* 0x01F8E2..0x01F8E8 move.w #$1d, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_01F8EC:
    r->pc = 0x01FFF8u; return 0;                                       /* 0x01F8EC bra.w $1fff8 */
}
