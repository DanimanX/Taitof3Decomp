/* ROM 0x017868: initialize attack anim 0x48 on fighter A2, play SFX 0x5E, clear velocity, step forward using offset table at 0x0178E8 until A4+6 != 0, then charge at X-vel +/-0xA0000 until wall/floor contact (exiting via 0x000A86 inside Kk_0066DE). */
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

/* 0x096D0A: sound with the number at 4(SP); 0x096D1A does the work */
static int sound_arg(const f3mem_t *m, f3regs_t *r)
{
    if ((rd8(m, r->a[5] + 0x1398u) & 0x80u) == 0u && (rd8(m, r->a[5] + 0x3156u) & 0x40u) == 0u) {
        r->a[7] += 4u;                                                 /* 0x096D18 rts (not run in this copy, not counted here: validated in another file) */
        return 0;
    }
    return Kk_096D1A(m, r);
}

/* ROM 0x005B2A */
static int sKk_005B2A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    r->a[0] = 0x005B52u;                                               /* 0x005B2A lea.l $5b52(pc), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x56u));                  /* 0x005B2E move.w $56(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x005B32 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)((int32_t)(int16_t)r->d[0]))); /* 0x005B34 move.w (a0, d0.w), d0 */
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_005B50;                 /* 0x005B38 bmi.b $5b50 */
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 0x14u));                  /* 0x005B3A move.w $14(a2), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0006u)); /* 0x005B3E subq.w #$6, d1 */
    if ((uint16_t)r->d[1] == 0u) goto L_005B46;                        /* 0x005B40 beq.b $5b46 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00F0u)); /* 0x005B42 addi.w #$f0, d0 */
L_005B46:
    push_word(m, r, (uint16_t)r->d[0]);                                /* 0x005B46 move.w d0, -(a7) */
    push_long(m, r, 0x005B4Eu);                                        /* 0x005B48 jsr $96d0a.l */
    if (sound_arg(m, r) < 0) return -1;
    r->a[7] += 0x2u;                                                   /* 0x005B4E addq.l #$2, a7 */
L_005B50:
    r->pc = rd32(m, r->a[7]);                                          /* 0x005B50 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_017868(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x005B10u: goto L_005B10;
    case 0x0178E2u: goto L_0178E2;
    case 0x01792Cu: goto L_01792C;
    case 0x0179A2u: goto L_0179A2;
    default: goto L_017868;
    }
L_005A70:
    r->d[7] = 0x0u;                                                    /* 0x005A70..0x005A72 moveq #$0, d7 ; bra.b $5a76 */
    goto L_005A76;
L_005A76:
    wr16(m, a2 + 0x5Au, 0x0008u);                                      /* 0x005A76 move.w #$8, $5a(a2) */
    push_long(m, r, 0x005A80u);                                        /* 0x005A7C jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, 0x005A84u);                                        /* 0x005A80 jsr $5b2a(pc) */
    if (sKk_005B2A(m, r) < 0) return -1;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFDu));         /* 0x005A84 bclr.b #$1, $3(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x005A8A bclr.b #$2, $3(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0x7Fu));         /* 0x005A90 bclr.b #$7, $3(a2) */
    wr32(m, a2 + 0x08u, 0u);                                           /* 0x005A96 clr.l $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x005A9A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x005A9E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x005AA2 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x005AA6 clr.l $40(a2) */
    wr16(m, a2 + 0x96u, 0u);                                           /* 0x005AAA clr.w $96(a2) */
    wr16(m, a2 + 0x98u, 0u);                                           /* 0x005AAE clr.w $98(a2) */
    wr16(m, a2 + 0x9Cu, 0u);                                           /* 0x005AB2 clr.w $9c(a2) */
    wr16(m, a2 + 0xA0u, 0u);                                           /* 0x005AB6 clr.w $a0(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                           /* 0x005ABA clr.w $a2(a2) */
    wr16(m, a2 + 0xA4u, 0u);                                           /* 0x005ABE clr.w $a4(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x005AC2 clr.w $62(a2) */
    wr16(m, a2 + 0x58u, 0u);                                           /* 0x005AC6 clr.w $58(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x005ACA clr.w $5c(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x005ACE move.w $bc(a2), $1c(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x005AD4 move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0u);                                           /* 0x005ADA clr.w $a8(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x005ADE move.w #$a, $10(a2) */
L_005AE4:
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_005B06;                      /* 0x005AE4..0x005AE8 tst.w $5e(a2) ; beq.b $5b06 */
L_005AEA:
    if ((int16_t)rd16(m, a2 + 0x58u) <= 0x3) goto L_005AF6;            /* 0x005AEA..0x005AF0 cmpi.w #$3, $58(a2) ; ble.b $5af6 */
    push_long(m, r, 0x005AF6u);                                        /* 0x005AF2 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_005AF6:
    wr8(m, a2, (uint8_t)(rd8(m, a2) & 0x7Fu));                         /* 0x005AF6 bclr.b #$7, $0(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x005AFC clr.w $5e(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                     /* 0x005B00 movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                   /* 0x005B04 jmp (a0) */
    return 0;
L_005B06:
    wr8(m, a2 + 0x67u, (uint8_t)(rd8(m, a2 + 0x67u) | 0x0Fu));         /* 0x005B06 ori.b #$f, $67(a2) */
    push_long(m, r, 0x005B10u);                                        /* 0x005B0C jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_005B10:
    if ((int16_t)(uint16_t)r->d[7] < 0) goto L_005AE4;                 /* 0x005B10..0x005B12 tst.w d7 ; bmi.b $5ae4 */
    push_long(m, r, 0x005B18u);                                        /* 0x005B14 jsr $765c(pc) */
    if (Kk_00765C(m, r) < 0) return -1;
    if ((rd8(m, a2) & 0x08u) != 0u) goto L_005AEA;                     /* 0x005B18..0x005B1E btst.b #$3, $0(a2) ; bne.b $5aea */
    if ((rd8(m, a2 + 0x67u) & 0x02u) == 0u) goto L_005AEA;             /* 0x005B20..0x005B26 btst.b #$1, $67(a2) ; beq.b $5aea */
    goto L_005AE4;                                                     /* 0x005B28 bra.b $5ae4 */
L_017868:
    wr16(m, a2 + 0x5Au, 0x0048u);                                      /* 0x017868 move.w #$48, $5a(a2) */
    push_long(m, r, 0x017872u);                                        /* 0x01786E jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x5Eu, 0x017880u) < 0) return -1;             /* 0x017872..0x017880 jsr $7c16.l, sound 0x5E */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x017884 bclr.b #$2, $3(a2) */
    wr16(m, a2 + 0x08u, 0x0058u);                                      /* 0x01788A move.w #$58, $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x017890 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x017894 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x017898 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01789C clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0006u);                                      /* 0x0178A0 move.w #$6, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0178A6 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x0178AA move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x0178B0 clr.w $54(a2) */
    r->a[1] = 0x0178E8u;                                               /* 0x0178B4 lea.l $178e8(pc), a1 ; DATA 0x0178E8-0x0178EF: table of horizontal steps, read through A1 */
L_0178B8:
    if (rd8(m, r->a[4] + 0x06u) != 0u) goto L_0178F0;                  /* 0x0178B8..0x0178BC tst.b $6(a4) ; bne.b $178f0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x0178BE move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_0178DA;       /* 0x0178C2..0x0178C6 cmp.w $62(a2), d0 ; bne.b $178da */
    r->a[1] += 0x0002u;                                                /* 0x0178C8 addq.w #$2, a1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1]));                     /* 0x0178CA move.w (a1), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_0178D6;             /* 0x0178CC..0x0178D2 btst.b #$0, $c(a2) ; bne.b $178d6 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x0178D4 neg.w d0 */
L_0178D6:
    wr16(m, a2 + 0x04u, (uint16_t)(rd16(m, a2 + 0x04u) + (uint16_t)r->d[0])); /* 0x0178D6 add.w d0, $4(a2) */
L_0178DA:
    push_long(m, r, r->a[1]);                                          /* 0x0178DA movem.l a1, -(a7) */
    push_long(m, r, 0x0178E2u);                                        /* 0x0178DE jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0178E2:
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x0178E2 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    goto L_0178B8;                                                     /* 0x0178E6 bra.b $178b8 */
L_0178F0:
    if (play_sound(m, r, 0xB2u, 0x0178FEu) < 0) return -1;             /* 0x0178F0..0x0178FE jsr $7c16.l, sound 0xB2 */
    wr32(m, a2 + 0x34u, 0xA0000u);                                     /* 0x017902 move.l #$a0000, $34(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_017916;             /* 0x01790A..0x017910 btst.b #$0, $c(a2) ; beq.b $17916 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x017912 neg.l $34(a2) */
L_017916:
    if (rd16(m, a2 + 0x54u) != 0u) goto L_0179AC;                      /* 0x017916..0x01791A tst.w $54(a2) ; bne.w $179ac */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x01u);            /* 0x01791E move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x03u); /* 0x017922 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) goto L_01792E;                         /* 0x017926 bne.b $1792e */
    push_long(m, r, 0x01792Cu);                                        /* 0x017928 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01792C:
    goto L_017916;                                                     /* 0x01792C bra.b $17916 */
L_01792E:
    if (play_sound(m, r, 0xB2u, 0x01793Cu) < 0) return -1;             /* 0x01792E..0x01793C jsr $7c16.l, sound 0xB2 */
    r->a[4] += 0x1Au;                                                  /* 0x017940 lea.l $1a(a4), a4 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x017944 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x017948 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01794C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x017950 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x017954 clr.w $62(a2) */
    wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u));    /* 0x017958 eori.w #$100, $c(a2) */
L_01795E:
    if (rd16(m, a2 + 0x54u) != 0u) goto L_0179AC;                      /* 0x01795E..0x017962 tst.w $54(a2) ; bne.b $179ac */
    if (rd32(m, a2 + 0x08u) == 0u) goto L_0179A4;                      /* 0x017964..0x017968 tst.l $8(a2) ; beq.b $179a4 */
    if (rd16(m, a2 + 0x3Cu) != 0u) goto L_01799E;                      /* 0x01796A..0x01796E tst.w $3c(a2) ; bne.b $1799e */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_01799E;                  /* 0x017970..0x017974 tst.b $6(a4) ; beq.b $1799e */
    wr32(m, a2 + 0x3Cu, 0xFFFB0000u);                                  /* 0x017976 move.l #$fffb0000, $3c(a2) */
    wr32(m, a2 + 0x34u, 0xFFF80000u);                                  /* 0x01797E move.l #$fff80000, $34(a2) */
    wr32(m, a2 + 0x38u, 0x2000u);                                      /* 0x017986 move.l #$2000, $38(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01799E;             /* 0x01798E..0x017994 btst.b #$0, $c(a2) ; bne.b $1799e */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x017996 neg.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x01799A neg.l $38(a2) */
L_01799E:
    push_long(m, r, 0x0179A2u);                                        /* 0x01799E jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0179A2:
    goto L_01795E;                                                     /* 0x0179A2 bra.b $1795e */
L_0179A4:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x0179A4..0x0179A8 clr.w $5c(a2) ; jmp $5a70.w */
    goto L_005A70;
L_0179AC:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x0179AC..0x0179B0 clr.w $5c(a2) ; jmp $5d4a.w */
    r->pc = 0x005D4Au; return 0;
}
