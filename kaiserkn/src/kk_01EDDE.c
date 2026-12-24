/* ROM 0x01EDDE: initialize fighter/special anim 0x4E (d7=2), loop Kk_0066DE until A4+6 != 0, play SFX 0xAD/0x68, set velocities from table 0x01EDBE[d7], loop Kk_0066DE until A2+8 <= 0, and exit via 0x005A74. */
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

int Kk_01EDDE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x005B10u: goto L_005B10;
    case 0x01EE1Eu: goto L_01EE1E;
    case 0x01EE7Cu: goto L_01EE7C;
    case 0x01EDE6u: goto L_01EDE6;   /* the other variants branch in here */
    default: goto L_01EDDE;
    }
L_005A74:
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x005A74 moveq #$ff, d7 */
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
L_01EDDE:
    wr16(m, a2 + 0x5Au, 0x004Eu);                                      /* 0x01EDDE move.w #$4e, $5a(a2) */
    r->d[7] = 0x2u;                                                    /* 0x01EDE4 moveq #$2, d7 */
L_01EDE6:
    push_long(m, r, 0x01EDEAu);                                        /* 0x01EDE6 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01EDEA clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01EDEE clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01EDF2 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01EDF6 clr.l $40(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01EDFA clr.w $54(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x01EDFE clr.w $9a(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01EE02 clr.w $62(a2) */
    wr16(m, a2 + 0x5Cu, 0x0007u);                                      /* 0x01EE06 move.w #$7, $5c(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01EE0C move.w #$b, $10(a2) */
    push_long(m, r, 0x01EE16u);                                        /* 0x01EE12 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_01EE16:
    if (rd8(m, r->a[4] + 0x06u) != 0u) goto L_01EE20;                  /* 0x01EE16..0x01EE1A tst.b $6(a4) ; bne.b $1ee20 */
    push_long(m, r, 0x01EE1Eu);                                        /* 0x01EE1C bsr.b $1ee7e ; 0x01EE7E jmp $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01EE1E:
    goto L_01EE16;                                                     /* 0x01EE1E bra.b $1ee16 */
L_01EE20:
    if (play_sound(m, r, 0xADu, 0x01EE2Eu) < 0) return -1;             /* 0x01EE20..0x01EE2E jsr $7c16.l, sound 0xAD */
    if (play_sound(m, r, 0x68u, 0x01EE40u) < 0) return -1;             /* 0x01EE32..0x01EE40 jsr $7c16.l, sound 0x68 */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x01EE44 bclr.b #$2, $3(a2) */
    wr16(m, a2 + 0x08u, 0x0001u);                                      /* 0x01EE4A move.w #$1, $8(a2) */
    r->d[0] = rd32(m, 0x01EDBEu + (uint32_t)((int32_t)(int16_t)r->d[7] * 4)); /* 0x01EE50 move.l $ff6c(a16, d7.w * 4), d0 */
    wr32(m, a2 + 0x3Cu, 0x120000u);                                    /* 0x01EE56 move.l #$120000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFEC000u);                                  /* 0x01EE5E move.l #$fffec000, $40(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01EE70;             /* 0x01EE66..0x01EE6C btst.b #$0, $c(a2) ; bne.b $1ee70 */
    r->d[0] = 0u - r->d[0];                                            /* 0x01EE6E neg.l d0 */
L_01EE70:
    wr32(m, a2 + 0x34u, r->d[0]);                                      /* 0x01EE70 move.l d0, $34(a2) */
L_01EE74:
    if ((int32_t)rd32(m, a2 + 0x08u) <= 0) goto L_01EE82;              /* 0x01EE74..0x01EE78 tst.l $8(a2) ; ble.b $1ee82 */
    push_long(m, r, 0x01EE7Cu);                                        /* 0x01EE7A bsr.b $1ee7e ; 0x01EE7E jmp $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01EE7C:
    goto L_01EE74;                                                     /* 0x01EE7C bra.b $1ee74 */
L_01EE82:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01EE82..0x01EE86 clr.w $5c(a2) ; jmp $5a74.w */
    goto L_005A74;
}
