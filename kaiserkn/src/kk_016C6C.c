/* ROM 0x016C6C: run fighter state 5 (forward jump) with mid-air direction flip to 0x005960 or straight jump/landing via 0x0058B8. */
#include "kk_auto.h"

/* 0x096D0A: sound with the number at 4(SP); 0x096D1A does the work */
static int sound_arg(const f3mem_t *m, f3regs_t *r)
{
    if ((rd8(m, r->a[5] + 0x1398u) & 0x80u) == 0u && (rd8(m, r->a[5] + 0x3156u) & 0x40u) == 0u) {
        r->a[7] += 4u;                                                 /* 0x096D18 rts (not run in this copy, not counted here: validated in another file) */
        return 0;
    }
    return Kk_096D1A(m, r);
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

int Kk_016C6C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x016C78u: goto L_016C78;
    case 0x00593Au: goto L_00593A;
    case 0x005B10u: goto L_005B10;
    default: goto L_016C6C;
    }
L_0058B8:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_005922;                     /* 0x0058B8..0x0058BE btst.b #$7, $0(a2) ; bne.b $5922 */
    wr16(m, a2 + 0x5Au, 0x0006u);                                      /* 0x0058C0 move.w #$6, $5a(a2) */
    r->d[0] = rd32(m, a2 + 0x48u);                                     /* 0x0058C6..0x0058CA move.l $48(a2), d0 ; bra.b $58e0 */
    goto L_0058E0;
L_0058E0:
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_0058EA;             /* 0x0058E0..0x0058E6 btst.b #$0, $c(a2) ; beq.b $58ea */
    r->d[0] = 0u - r->d[0];                                            /* 0x0058E8 neg.l d0 */
L_0058EA:
    wr32(m, a2 + 0x34u, r->d[0]);                                      /* 0x0058EA move.l d0, $34(a2) */
    push_long(m, r, 0x0058F2u);                                        /* 0x0058EE jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFDu));         /* 0x0058F2 bclr.b #$1, $3(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x04u));         /* 0x0058F8 bset.b #$2, $3(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0058FE clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x4Cu));                          /* 0x005902 move.l $4c(a2), $3c(a2) */
    wr32(m, a2 + 0x40u, rd32(m, a2 + 0x50u));                          /* 0x005908 move.l $50(a2), $40(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x00590E move.w #$a, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x005914 move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x00591A..0x005920 move.w #$30, $a8(a2) ; bra.b $5930 */
    goto L_005930;
L_005922:
    if ((int32_t)rd32(m, a2 + 0x08u) > 0) goto L_005930;               /* 0x005922..0x005926 tst.l $8(a2) ; bgt.b $5930 */
    wr32(m, a2 + 0x08u, 0u);                                           /* 0x005928..0x00592C clr.l $8(a2) ; bra.w $5a70 */
    goto L_005A70;
L_005930:
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0xA2u));                          /* 0x005930 move.w $a2(a2), $62(a2) */
    push_long(m, r, 0x00593Au);                                        /* 0x005936 jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_00593A:
    wr16(m, a2 + 0xA2u, rd16(m, a2 + 0x62u));                          /* 0x00593A move.w $62(a2), $a2(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                     /* 0x005940 movea.l $78(a2), a0 */
    r->pc = r->a[0]; return 0;                                         /* 0x005944 jmp (a0) */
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
    r->pc = r->a[0]; return 0;                                         /* 0x005B04 jmp (a0) */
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
L_016C6C:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_016C7E;                     /* 0x016C6C..0x016C72 btst.b #$7, $0(a2) ; bne.b $16c7e */
    push_long(m, r, 0x016C78u);                                        /* 0x016C74 jsr $16bea(pc) */
    if (Kk_016BEA(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* yielded inside the callee */
L_016C78:
    wr16(m, a2 + 0x58u, 0x0005u);                                      /* 0x016C78 move.w #$5, $58(a2) */
L_016C7E:
    if ((int16_t)rd16(m, a2 + 0x08u) <= 0x48) goto L_016CA2;           /* 0x016C7E..0x016C84 cmpi.w #$48, $8(a2) ; ble.b $16ca2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x01u);            /* 0x016C86 move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x03u); /* 0x016C8A andi.b #$3, d0 */
    if ((uint8_t)r->d[0] == 0u) goto L_016CA2;                         /* 0x016C8E beq.b $16ca2 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a2 + 0x67u);            /* 0x016C90 move.b $67(a2), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[1];    /* 0x016C94 not.b d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((int8_t)(uint8_t)r->d[1] >> 2); /* 0x016C96 asr.b #$2, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & 0x03u); /* 0x016C98 andi.b #$3, d1 */
    if ((uint8_t)r->d[1] == 0u) goto L_016CA2;                         /* 0x016C9C beq.b $16ca2 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & (uint8_t)r->d[0]); /* 0x016C9E and.b d0, d1 */
    if ((uint8_t)r->d[1] != 0u) { return tail(m, r, Kk_016CE0, 0x016CE0u); } /* 0x016CA0 bne.b $16ce0 */
L_016CA2:
    goto L_0058B8;                                                     /* 0x016CA2 jmp $58b8.w */
}
