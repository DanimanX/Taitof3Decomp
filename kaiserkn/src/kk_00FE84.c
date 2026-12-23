/* ROM 0x00FE84, 0x0100E4: move of the character with the table at 0x00EE64: throw 0x58 with a jump and the slam (sound 0xB3) that takes the energy, and
 * grab attempt 0x56 that goes on as throw 0x5B and ends as the jump 0x5C. */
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

/* 0x007C68: add D0.w to the opponent's damage counter at A3+0xEA */
static int add_damage(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[3] + 0xEAu;

    wr16(m, addr, (uint16_t)(rd16(m, addr) + (uint16_t)r->d[0]));      /* 0x007C68 add.w d0, $ea(a3) */
    r->a[7] += 4u;                                                     /* 0x007C6C rts */
    return 0;
}

/* 0x000C34: replace a task: remove those with the ID at 4(SP), then start it again (falls into 0x000C3E) */
static int restart_task(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, rd16(m, r->a[7] + 4u));                            /* 0x000C34 move.w $4(a7), -(a7) */
    push_long(m, r, 0x000C3Cu);                                        /* 0x000C38 jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x000C3C addq.l #$2, a7 */
    return Kk_000C3E(m, r);
}

/* 0x04D7D6: spark effect of kind D0 at x = D1: sound 0x1ED (0x096D0A plays it only when 0x1398 or
 * 0x3156 of A5 allow it), then falls into 0x04D7E2 */
static int spark(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x01EDu);                                          /* 0x04D7D6 move.w #$1ed, -(a7) */
    push_long(m, r, 0x04D7E0u);                                        /* 0x04D7DA jsr $96d0a.l */
    if ((rd8(m, r->a[5] + 0x1398u) & 0x80u) != 0u || (rd8(m, r->a[5] + 0x3156u) & 0x40u) != 0u) {
        if (Kk_096D1A(m, r) < 0) return -1;
    } else {
        r->a[7] += 4u;                                                 /* 0x096D18 rts (not run in this copy, not counted here: validated in another file) */
    }
    r->a[7] += 2u;                                                     /* 0x04D7E0 addq.l #$2, a7 */
    return Kk_04D7E2(m, r);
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

/* ROM 0x007B64 */
static int sKk_007B64(const f3mem_t *m, f3regs_t *r)
{

    wr16(m, r->a[3] + 0x12u, 0x0010u);                                 /* 0x007B64 move.w #$10, $12(a3) */
    if (rd16(m, r->a[3] + 0x14u) == 0x0006u) goto L_007B76;            /* 0x007B6A..0x007B70 cmpi.w #$6, $14(a3) ; beq.b $7b76 */
    wr16(m, r->a[3] + 0x12u, (uint16_t)(rd16(m, r->a[3] + 0x12u) + 0x0002u)); /* 0x007B72 addq.w #$2, $12(a3) */
L_007B76:
    r->a[1] = 0x08B250u;                                               /* 0x007B76 lea.l $8b250.l, a1 */
    r->a[1] = rd32(m, r->a[1] + (uint32_t)((int32_t)(int16_t)r->d[0] * 4)); /* 0x007B7C movea.l (a1, d0.w * 4), a1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x56u));             /* 0x007B80 move.w $56(a3), d0 */
    r->a[1] = rd32(m, r->a[1] + (uint32_t)((int32_t)(int16_t)r->d[0] * 4)); /* 0x007B84 movea.l (a1, d0.w * 4), a1 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x007B88 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_00FE84(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x0100E4u: goto L_0100E4;
    case 0x00FF22u: goto L_00FF22;
    case 0x0100C6u: goto L_0100C6;
    case 0x01016Eu: goto L_01016E;
    default: goto L_00FE84;
    }
L_00FE84:
    push_long(m, r, r->d[0]);                                          /* 0x00FE84 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));             /* 0x00FE88 move.w $14(a3), d0 */
    push_long(m, r, 0x00FE92u);                                        /* 0x00FE8C jsr $7c2e.l */
    if (Kk_007C2E(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x00FE92 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    wr16(m, a2 + 0x5Au, 0x0058u);                                      /* 0x00FE96 move.w #$58, $5a(a2) */
    push_long(m, r, 0x00FEA0u);                                        /* 0x00FE9C jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    r->d[0] = 0x3u;                                                    /* 0x00FEA0 moveq #$3, d0 */
    push_long(m, r, 0x00FEA6u);                                        /* 0x00FEA2 jsr $7b64.w */
    if (sKk_007B64(m, r) < 0) return -1;
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x04u));               /* 0x00FEA6 bset.b #$2, $0(a3) */
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x01u));               /* 0x00FEAC bset.b #$0, $0(a3) */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) | 0x04u));         /* 0x00FEB2 bset.b #$2, $2(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x08u));         /* 0x00FEB8 bset.b #$3, $3(a2) */
    wr8(m, r->a[3] + 0x01u, (uint8_t)(rd8(m, r->a[3] + 0x01u) & 0xFCu)); /* 0x00FEBE andi.b #$fc, $1(a3) */
    wr32(m, r->a[3] + 0x04u, rd32(m, a2 + 0x04u));                     /* 0x00FEC4 move.l $4(a2), $4(a3) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x00FECA clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x00FECE clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x00FED2 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x00FED6 clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x00FEDA clr.w $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x00FEDE clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x00FEE2 move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Au);                                 /* 0x00FEE8 move.w #$a, $10(a3) */
    wr16(m, r->a[3] + 0x84u, rd16(m, a2 + 0x0Cu));                     /* 0x00FEEE move.w $c(a2), $84(a3) */
    wr16(m, a2 + 0x1Eu, 0u);                                           /* 0x00FEF4 clr.w $1e(a2) */
L_00FEF8:
    if (rd8(m, r->a[4] + 0x06u) != 0u) goto L_00FF28;                  /* 0x00FEF8..0x00FEFC tst.b $6(a4) ; bne.b $ff28 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x00FEFE move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_00FF0C;       /* 0x00FF02..0x00FF06 cmp.w $62(a2), d0 ; bne.b $ff0c */
    r->a[1] += 0x0Cu;                                                  /* 0x00FF08 lea.l $c(a1), a1 */
L_00FF0C:
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x08u));                     /* 0x00FF0C move.w $8(a1), $1c(a2) */
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x00FF12 movea.l $aa(a2), a0 */
    push_long(m, r, 0x00FF1Au);                                        /* 0x00FF16 jsr $75f8.w */
    if (Kk_0075F8(m, r) < 0) return -1;
    push_long(m, r, r->a[3]);                                          /* 0x00FF1A movem.l d6/a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x00FF22u);                                        /* 0x00FF1E jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_00FF22:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x00FF22 movem.l (a7)+, d6/a1/a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    goto L_00FEF8;                                                     /* 0x00FF26 bra.b $fef8 */
L_00FF28:
    if (play_sound(m, r, 0x80u, 0x00FF36u) < 0) return -1;             /* 0x00FF28..0x00FF36 jsr $7c16.l, sound 0x80 */
    wr32(m, a2 + 0x08u, 0x10000u);                                     /* 0x00FF3A move.l #$10000, $8(a2) */
    wr32(m, a2 + 0x3Cu, 0x70000u);                                     /* 0x00FF42 move.l #$70000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                  /* 0x00FF4A move.l #$ffffc000, $40(a2) */
    r->d[7] = 0x0u;                                                    /* 0x00FF52 moveq #$0, d7 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_00FF66;             /* 0x00FF54..0x00FF5A btst.b #$0, $c(a2) ; beq.b $ff66 */
    wr32(m, a2 + 0x34u, 0x8000u);                                      /* 0x00FF5C..0x00FF64 move.l #$8000, $34(a2) ; bra.b $ff6e */
    goto L_00FF6E;
L_00FF66:
    wr32(m, a2 + 0x34u, 0xFFFF8000u);                                  /* 0x00FF66 move.l #$ffff8000, $34(a2) */
L_00FF6E:
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_00FF8E;                      /* 0x00FF6E..0x00FF72 tst.w $5e(a2) ; beq.b $ff8e */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFEu));         /* 0x00FF74 bclr.b #$0, $3(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x00FF7A clr.w $5e(a2) */
    wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u));    /* 0x00FF7E eori.w #$100, $c(a2) */
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x00FF84 movea.l $aa(a2), a0 */
    wr16(m, r->a[0], 0u);                                              /* 0x00FF88..0x00FF8A clr.w (a0) ; jmp $5d4a.w */
    r->pc = 0x005D4Au; return 0;
L_00FF8E:
    if (rd32(m, a2 + 0x40u) == 0u) goto L_00FFC6;                      /* 0x00FF8E..0x00FF92 tst.l $40(a2) ; beq.b $ffc6 */
    if ((int32_t)rd32(m, a2 + 0x08u) > 0) goto L_01002A;               /* 0x00FF94..0x00FF98 tst.l $8(a2) ; bgt.w $1002a */
    if (play_sound(m, r, 0xB3u, 0x00FFAAu) < 0) return -1;             /* 0x00FF9C..0x00FFAA jsr $7c16.l, sound 0xB3 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x00FFAE clr.l $34(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x00FFB2 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x00FFB6 clr.l $40(a2) */
    r->a[4] += 0x10u;                                                  /* 0x00FFBA lea.l $10(a4), a4 */
    r->a[1] += 0x0Cu;                                                  /* 0x00FFBE lea.l $c(a1), a1 */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x00FFC2 clr.w $62(a2) */
L_00FFC6:
    if ((uint16_t)r->d[7] != 0u) goto L_0100BE;                        /* 0x00FFC6..0x00FFC8 tst.w d7 ; bne.w $100be */
    if (rd8(m, r->a[4] + 0x06u) != 0x01u) goto L_01002A;               /* 0x00FFCC..0x00FFD2 cmpi.b #$1, $6(a4) ; bne.b $1002a */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x04u));             /* 0x00FFD4 move.w $4(a1), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_00FFE2;             /* 0x00FFD8..0x00FFDE btst.b #$0, $c(a2) ; bne.b $ffe2 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x00FFE0 neg.w d0 */
L_00FFE2:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x04u))); /* 0x00FFE2 add.w $4(a2), d0 */
    wr16(m, r->a[3] + 0x04u, (uint16_t)r->d[0]);                       /* 0x00FFE6 move.w d0, $4(a3) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x08u));                  /* 0x00FFEA move.w $8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[1] + 0x06u))); /* 0x00FFEE add.w $6(a1), d0 */
    wr16(m, r->a[3] + 0x08u, (uint16_t)r->d[0]);                       /* 0x00FFF2 move.w d0, $8(a3) */
    wr16(m, r->a[3] + 0x0Cu, (uint16_t)(rd16(m, r->a[3] + 0x0Cu) ^ 0x0100u)); /* 0x00FFF6 eori.w #$100, $c(a3) */
    wr16(m, r->a[3] + 0x1Au, 0x0023u);                                 /* 0x00FFFC move.w #$23, $1a(a3) */
    r->d[0] = set_word(r->d[0], 0x0032u);                              /* 0x010002 move.w #$32, d0 */
    push_long(m, r, 0x01000Au);                                        /* 0x010006 jsr $7c68.w */
    if (add_damage(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x003Cu);                              /* 0x01000A move.w #$3c, d0 */
    push_long(m, r, 0x010012u);                                        /* 0x01000E jsr $7c6e.w */
    if (Kk_007C6E(m, r) < 0) return -1;
    push_long(m, r, r->a[3]);                                          /* 0x010012 move.l a3, -(a7) */
    push_word(m, r, rd16(m, r->a[3] + 0x14u));                         /* 0x010014 move.w $14(a3), -(a7) */
    push_long(m, r, 0x01001Cu);                                        /* 0x010018 jsr $c34.w */
    if (restart_task(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01001C addq.l #$6, a7 */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x01001E move.w $20(a2), $1e(a2) */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x010024 moveq #$ff, d7 */
    wr8(m, r->a[5] + 0x3C25u, 0xFFu);                                  /* 0x010026 st.b $3c25(a5) */
L_01002A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x01002A move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_010038;       /* 0x01002E..0x010032 cmp.w $62(a2), d0 ; bne.b $10038 */
    r->a[1] += 0x0Cu;                                                  /* 0x010034 lea.l $c(a1), a1 */
L_010038:
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x08u));                     /* 0x010038 move.w $8(a1), $1c(a2) */
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x01003E movea.l $aa(a2), a0 */
    push_long(m, r, 0x010046u);                                        /* 0x010042 jsr $75f8.w */
    if (Kk_0075F8(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x03u) & 0x01u) != 0u) goto L_0100BE;             /* 0x010046..0x01004C btst.b #$0, $3(a2) ; bne.b $100be */
    if (rd8(m, r->a[4] + 0x06u) != 0x02u) goto L_0100BE;               /* 0x01004E..0x010054 cmpi.b #$2, $6(a4) ; bne.b $100be */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x0Cu);            /* 0x010056 move.b $c(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0001u)); /* 0x01005A andi.w #$1, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x01005E swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));             /* 0x010060 move.w $14(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0006u)); /* 0x010064 subq.w #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x000Eu)); /* 0x010066 addi.w #$e, d0 */
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 0xAEu));                  /* 0x01006A move.w $ae(a2), d2 */
    r->d[3] = 0x0u;                                                    /* 0x01006E moveq #$0, d3 */
    push_long(m, r, r->a[1]);                                          /* 0x010070 movem.l a1, -(a7) */
    push_long(m, r, 0x01007Au);                                        /* 0x010074 jsr $3d3ee.l */
    if (Kk_03D3EE(m, r) < 0) return -1;
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x01007A movem.l (a7)+, a1 */
    r->a[7] += 4u;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x01u));         /* 0x01007E bset.b #$0, $3(a2) */
    wr16(m, r->a[5] + 0x6166u, 0x0020u);                               /* 0x010084 move.w #$20, $6166(a5) */
    r->d[0] = 0x0u;                                                    /* 0x01008A moveq #$0, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 0xAEu));                  /* 0x01008C move.w $ae(a2), d1 */
    push_long(m, r, r->a[1]);                                          /* 0x010090 movem.l a1, -(a7) */
    push_long(m, r, 0x01009Au);                                        /* 0x010094 jsr $4d7d6.l */
    if (spark(m, r) < 0) return -1;
    push_long(m, r, 0x01009Eu);                                        /* 0x01009A jsr $7bc2.w */
    if (Kk_007BC2(m, r) < 0) return -1;
    r->a[0] = r->a[4];                                                 /* 0x01009E movea.l a4, a0 */
    r->a[1] = rd32(m, a2 + 0x6Cu);                                     /* 0x0100A0 movea.l $6c(a2), a1 */
    push_long(m, r, 0x0100AAu);                                        /* 0x0100A4 jsr $3cf3e.l */
    if (Kk_03CF3E(m, r) < 0) return -1;
    a2 = r->a[2]; /* the callee leaves A2 = +0x6C of the victim (normally this fighter) */
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x0100AA movem.l (a7)+, a1 */
    r->a[7] += 4u;
    if ((int16_t)rd16(m, r->a[3] + 0x60u) >= 0) goto L_0100BE;         /* 0x0100AE..0x0100B2 tst.w $60(a3) ; bpl.b $100be */
    wr16(m, a2 + 0x64u, 0x001Eu);                                      /* 0x0100B4 move.w #$1e, $64(a2) */
    wr8(m, r->a[5] + 0x139Au, 0xFFu);                                  /* 0x0100BA st.b $139a(a5) */
L_0100BE:
    push_long(m, r, r->a[3]);                                          /* 0x0100BE movem.l d6/a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x0100C6u);                                        /* 0x0100C2 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0100C6:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x0100C6 movem.l (a7)+, d6/a1/a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_00FF6E;                   /* 0x0100CA..0x0100CE cmpi.w #$ffff, d7 ; bne.w $ff6e */
    r->d[7] = 0xFFFFFFFEu;                                             /* 0x0100D2 moveq #$fe, d7 */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) & 0xFBu));         /* 0x0100D4 bclr.b #$2, $2(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x0100DA..0x0100E0 move.w $bc(a2), $1c(a2) ; bra.w $ff6e */
    goto L_00FF6E;
L_0100E4:
    wr16(m, a2 + 0x5Au, 0x0056u);                                      /* 0x0100E4 move.w #$56, $5a(a2) */
    push_long(m, r, 0x0100EEu);                                        /* 0x0100EA jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x0100EE clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0100F2 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x0100F6 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x0100FA clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x000Cu);                                      /* 0x0100FE move.w #$c, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x010104 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x010108 clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01010C move.w #$b, $10(a2) */
    push_long(m, r, 0x010116u);                                        /* 0x010112 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    if (play_sound(m, r, 0xAEu, 0x010124u) < 0) return -1;             /* 0x010116..0x010124 jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0xA5u, 0x010136u) < 0) return -1;             /* 0x010128..0x010136 jsr $7c16.l, sound 0xA5 */
L_01013A:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_010170;                      /* 0x01013A..0x01013E tst.w $5e(a2) ; bne.b $10170 */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_010164;                  /* 0x010140..0x010144 tst.b $6(a4) ; beq.b $10164 */
    push_long(m, r, 0x01014Au);                                        /* 0x010146 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0xD0) goto L_010164;              /* 0x01014A..0x01014E cmpi.w #$d0, d0 ; bgt.b $10164 */
    if ((int16_t)(uint16_t)r->d[0] < 0xA0) goto L_010164;              /* 0x010150..0x010154 cmpi.w #$a0, d0 ; blt.b $10164 */
    r->d[0] = 0x1Fu;                                                   /* 0x010156 moveq #$1f, d0 */
    r->d[1] = 0x2u;                                                    /* 0x010158 moveq #$2, d1 */
    push_long(m, r, 0x01015Eu);                                        /* 0x01015A jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) goto L_01017C;                /* 0x01015E..0x010160 tst.w d0 ; bpl.w $1017c */
L_010164:
    wr16(m, a2 + 0x66u, 0xFFFFu);                                      /* 0x010164 move.w #$ffff, $66(a2) */
    push_long(m, r, 0x01016Eu);                                        /* 0x01016A jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01016E:
    goto L_01013A;                                                     /* 0x01016E bra.b $1013a */
L_010170:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x010170 clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x010174..0x010178 clr.w $5e(a2) ; bra.w $ee56 */
    r->pc = 0x00EE56u; return 0;
L_01017C:
    push_long(m, r, r->d[0]);                                          /* 0x01017C movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));             /* 0x010180 move.w $14(a3), d0 */
    push_long(m, r, 0x01018Au);                                        /* 0x010184 jsr $7c2e.l */
    if (Kk_007C2E(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x01018A movem.l (a7)+, d0 */
    r->a[7] += 4u;
    wr16(m, a2 + 0x5Au, 0x005Bu);                                      /* 0x01018E move.w #$5b, $5a(a2) */
    push_long(m, r, 0x010198u);                                        /* 0x010194 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x04u));               /* 0x010198 bset.b #$2, $0(a3) */
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x01u));               /* 0x01019E bset.b #$0, $0(a3) */
    wr8(m, r->a[3] + 0x01u, (uint8_t)(rd8(m, r->a[3] + 0x01u) & 0xEFu)); /* 0x0101A4 bclr.b #$4, $1(a3) */
    wr8(m, r->a[3] + 0x01u, (uint8_t)(rd8(m, r->a[3] + 0x01u) & 0xFCu)); /* 0x0101AA andi.b #$fc, $1(a3) */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) | 0x04u));         /* 0x0101B0 bset.b #$2, $2(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x08u));         /* 0x0101B6 bset.b #$3, $3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x0101BC clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0101C0 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x0101C4 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x0101C8 clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x0101CC clr.w $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0101D0 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x0101D4 move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Au);                                 /* 0x0101DA move.w #$a, $10(a3) */
    wr16(m, a2 + 0x1Eu, 0u);                                           /* 0x0101E0 clr.w $1e(a2) */
    wr16(m, r->a[3] + 0x1Au, 0x002Cu);                                 /* 0x0101E4 move.w #$2c, $1a(a3) */
    r->d[6] = 0x0u;                                                    /* 0x0101EA moveq #$0, d6 */
    r->d[7] = 0x0u;                                                    /* 0x0101EC moveq #$0, d7 */
    r->pc = 0x0101EEu; return 0;
}
