/* ROM 0x017256: fighter move start: throw check, then turn to the opponent and run the move loop. */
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

/* jump into another routine, whose rts goes back to our caller (older C does not set r->pc there) */
static int tail(const f3mem_t *m, f3regs_t *r, int (*fn)(const f3mem_t *, f3regs_t *), uint32_t target)
{
    uint32_t sp = r->a[7], ret = rd32(m, sp);

    r->pc = target;
    if (fn(m, r) < 0) return -1;
    if (r->pc != 0x000A86u && r->a[7] == sp + 4u) r->pc = ret;
    return 0;
}

int Kk_017256(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x017A00u: goto L_017A00;
    case 0x005BEEu: goto L_005BEE;
    default: goto L_017256;
    }
L_005B72:
    r->d[7] = 0x4u;                                                    /* 0x005B72..0x005B74 moveq #$4, d7 ; bra.b $5b7c */
    goto L_005B7C;
L_005B7C:
    push_long(m, r, 0x005B80u);                                        /* 0x005B7C jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, 0x005B84u);                                        /* 0x005B80 jsr $76f0(pc) */
    if (Kk_0076F0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x005B84 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x005B88 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x005B8C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x005B90 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x005B94 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x005B98 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x005B9E clr.w $54(a2) */
L_005BA2:
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x005BA2 move.w $62(a2), d0 */
    if ((int16_t)(uint16_t)r->d[0] >= (int16_t)(uint16_t)r->d[7]) goto L_005BB6; /* 0x005BA6..0x005BA8 cmp.w d7, d0 ; bge.b $5bb6 */
    push_long(m, r, r->d[7]);                                          /* 0x005BAA movem.l d7, -(a7) */
    push_long(m, r, 0x005BB2u);                                        /* 0x005BAE jsr $6a32(pc) */
    if (Kk_006A32(m, r) < 0) return -1;
    r->d[7] = rd32(m, r->a[7]);                                        /* 0x005BB2 movem.l (a7)+, d7 */
    r->a[7] += 4u;
L_005BB6:
    if ((rd8(m, a2 + 0x01u) & 0x20u) != 0u) goto L_005BC4;             /* 0x005BB6..0x005BBC btst.b #$5, $1(a2) ; bne.b $5bc4 */
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_005BEA;                      /* 0x005BBE..0x005BC2 tst.w $5e(a2) ; beq.b $5bea */
L_005BC4:
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x005BC4 bclr.b #$5, $1(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x005BCA clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x005BCE clr.w $5e(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x005BD2 clr.w $9a(a2) */
    if ((rd8(m, a2) & 0x40u) == 0u) goto L_005BE4;                     /* 0x005BD6..0x005BDC btst.b #$6, $0(a2) ; beq.b $5be4 */
    wr16(m, a2 + 0x9Au, 0x0032u);                                      /* 0x005BDE move.w #$32, $9a(a2) */
L_005BE4:
    r->a[0] = rd32(m, a2 + 0x78u);                                     /* 0x005BE4 movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                   /* 0x005BE8 jmp (a0) */
    return 0;
L_005BEA:
    push_long(m, r, 0x005BEEu);                                        /* 0x005BEA jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_005BEE:
    goto L_005BA2;                                                     /* 0x005BEE bra.b $5ba2 */
L_017256:
    push_long(m, r, 0x01725Au);                                        /* 0x017256 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01726C;             /* 0x01725A..0x017260 btst.b #$5, $1(a2) ; beq.b $1726c */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x017262..0x017268 bclr.b #$5, $1(a2) ; bra.w $16b3e */
    r->pc = 0x016B3Eu; return 0;
L_01726C:
    push_long(m, r, 0x017270u);                                        /* 0x01726C jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x3E) goto L_017284;              /* 0x017270..0x017274 cmpi.w #$3e, d0 ; bgt.b $17284 */
    r->d[0] = 0x13u;                                                   /* 0x017276 moveq #$13, d0 */
    r->d[1] = 0x1u;                                                    /* 0x017278 moveq #$1, d1 */
    push_long(m, r, 0x01727Eu);                                        /* 0x01727A jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) goto L_017A00;                /* 0x01727E..0x017280 tst.w d0 ; bpl.w $17a00 */
L_017284:
    if (play_sound(m, r, 0xADu, 0x017292u) < 0) return -1;             /* 0x017284..0x017292 jsr $7c16.l, sound 0xAD */
    push_long(m, r, 0x01729Au);                                        /* 0x017296 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01729Eu);                                        /* 0x01729A jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x2D) goto L_0172AE;             /* 0x01729E..0x0172A2 cmpi.w #$2d, d0 ; ble.b $172ae */
    wr16(m, a2 + 0x5Au, 0x0026u);                                      /* 0x0172A4..0x0172AA move.w #$26, $5a(a2) ; jmp $5b72.w */
    goto L_005B72;
L_0172AE:
    wr16(m, a2 + 0x5Au, 0x001Cu);                                      /* 0x0172AE..0x0172B4 move.w #$1c, $5a(a2) ; jmp $5b72.w */
    goto L_005B72;
L_017A00:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xF7u));         /* 0x017A00 bclr.b #$3, $3(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x0Cu));                  /* 0x017A06 move.w $c(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] ^ 0x0100u)); /* 0x017A0A eori.w #$100, d0 */
    wr16(m, r->a[3] + 0x0Cu, (uint16_t)r->d[0]);                       /* 0x017A0E move.w d0, $c(a3) */
    wr16(m, r->a[3] + 0x1Au, 0x0010u);                                 /* 0x017A12 move.w #$10, $1a(a3) */
    wr16(m, a2 + 0x5Au, 0x004Au);                                      /* 0x017A18 move.w #$4a, $5a(a2) */
    wr16(m, r->a[3] + 0x5Au, 0u);                                      /* 0x017A1E clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x017A22 move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Au);                                 /* 0x017A28 move.w #$a, $10(a3) */
    wr16(m, a2 + 0xB0u, 0xFFC8u);                                      /* 0x017A2E move.w #$ffc8, $b0(a2) */
    wr16(m, a2 + 0xB2u, 0x0030u);                                      /* 0x017A34 move.w #$30, $b2(a2) */
    wr16(m, a2 + 0xB4u, 0x000Eu);                                      /* 0x017A3A move.w #$e, $b4(a2) */
    wr32(m, a2 + 0xB8u, 0x17A52u);                                     /* 0x017A40 move.l #$17a52, $b8(a2) */
    wr16(m, a2 + 0xBEu, 0x00DFu);                                      /* 0x017A48..0x017A4E move.w #$df, $be(a2) ; jmp $6360.w */
    if (r->pc == 0x017A00u) { r->pc = 0x006360u; return 0; }
    return tail(m, r, Kk_006360, 0x006360u);
}
