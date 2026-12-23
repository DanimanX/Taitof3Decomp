/* ROM 0x016CE0: flip fighter facing flag (A2+0x0C bit 8), optionally initialize mid-air jump-turn state (anim 0x62, velocity +/-A2+0x48), and tail-jump to 0x005960. */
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

int Kk_016CE0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x005A02u: goto L_005A02;
    case 0x005B10u: goto L_005B10;
    case 0x016CE6u: goto L_016CE6;                                     /* state 0x42 of the table 0x016B4C */
    case 0x016D1Cu: goto L_016D1C;
    default: goto L_016CE0;
    }
L_005960:
    if ((rd8(m, a2 + 0x03u) & 0x02u) != 0u) goto L_0059E4;             /* 0x005960..0x005966 btst.b #$1, $3(a2) ; bne.w $59e4 */
    wr16(m, a2 + 0x5Au, 0x0006u);                                      /* 0x00596A move.w #$6, $5a(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                           /* 0x005970 clr.w $a2(a2) */
    r->d[0] = rd32(m, a2 + 0x48u);                                     /* 0x005974..0x005978 move.l $48(a2), d0 ; bra.b $5992 */
    goto L_005992;
L_005992:
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_00599C;             /* 0x005992..0x005998 btst.b #$0, $c(a2) ; beq.b $599c */
    r->d[0] = 0u - r->d[0];                                            /* 0x00599A neg.l d0 */
L_00599C:
    wr32(m, a2 + 0x34u, r->d[0]);                                      /* 0x00599C move.l d0, $34(a2) */
    push_long(m, r, 0x0059A4u);                                        /* 0x0059A0 jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x02u));         /* 0x0059A4 bset.b #$1, $3(a2) */
    if (play_sound(m, r, 0x91u, 0x0059B8u) < 0) return -1;             /* 0x0059AA..0x0059B8 jsr $7c16.l, sound 0x91 */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0059BC clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x4Cu));                          /* 0x0059C0 move.l $4c(a2), $3c(a2) */
    wr16(m, a2 + 0x3Cu, (uint16_t)(rd16(m, a2 + 0x3Cu) - 0x0001u));    /* 0x0059C6 subq.w #$1, $3c(a2) */
    wr32(m, a2 + 0x40u, rd32(m, a2 + 0x50u));                          /* 0x0059CA move.l $50(a2), $40(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x0059D0 move.w #$a, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x0059D6 move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x0059DC..0x0059E2 move.w #$30, $a8(a2) ; bra.b $59f8 */
    goto L_0059F8;
L_0059E4:
    if ((int32_t)rd32(m, a2 + 0x08u) > 0) goto L_0059F8;               /* 0x0059E4..0x0059E8 tst.l $8(a2) ; bgt.b $59f8 */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFDu));         /* 0x0059EA bclr.b #$1, $3(a2) */
    wr32(m, a2 + 0x08u, 0u);                                           /* 0x0059F0..0x0059F4 clr.l $8(a2) ; bra.w $5a70 */
    goto L_005A70;
L_0059F8:
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0xA2u));                          /* 0x0059F8 move.w $a2(a2), $62(a2) */
    push_long(m, r, 0x005A02u);                                        /* 0x0059FE jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_005A02:
    wr16(m, a2 + 0xA2u, rd16(m, a2 + 0x62u));                          /* 0x005A02 move.w $62(a2), $a2(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                     /* 0x005A08 movea.l $78(a2), a0 */
    r->pc = r->a[0]; return 0;                                         /* 0x005A0C jmp (a0) */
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
L_016CE0:
    wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u));    /* 0x016CE0 eori.w #$100, $c(a2) */
L_016CE6:
    if ((rd8(m, a2 + 0x03u) & 0x02u) != 0u) goto L_016D60;             /* 0x016CE6..0x016CEC btst.b #$1, $3(a2) ; bne.b $16d60 */
    wr16(m, a2 + 0x58u, 0x0042u);                                      /* 0x016CEE move.w #$42, $58(a2) */
    wr16(m, a2 + 0x5Au, 0x0062u);                                      /* 0x016CF4 move.w #$62, $5a(a2) */
    push_long(m, r, 0x016CFEu);                                        /* 0x016CFA jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x016CFE clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x016D02 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x016D06 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x016D0A clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x016D0E clr.w $62(a2) */
L_016D12:
    if (rd8(m, r->a[4] + 0x06u) != 0u) goto L_016D1E;                  /* 0x016D12..0x016D16 tst.b $6(a4) ; bne.b $16d1e */
    push_long(m, r, 0x016D1Cu);                                        /* 0x016D18 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_016D1C:
    goto L_016D12;                                                     /* 0x016D1C bra.b $16d12 */
L_016D1E:
    wr16(m, a2 + 0xA2u, 0u);                                           /* 0x016D1E clr.w $a2(a2) */
    r->d[0] = rd32(m, a2 + 0x48u);                                     /* 0x016D22 move.l $48(a2), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_016D30;             /* 0x016D26..0x016D2C btst.b #$0, $c(a2) ; beq.b $16d30 */
    r->d[0] = 0u - r->d[0];                                            /* 0x016D2E neg.l d0 */
L_016D30:
    wr32(m, a2 + 0x34u, r->d[0]);                                      /* 0x016D30 move.l d0, $34(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x02u));         /* 0x016D34 bset.b #$1, $3(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x016D3A clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x4Cu));                          /* 0x016D3E move.l $4c(a2), $3c(a2) */
    wr16(m, a2 + 0x3Cu, (uint16_t)(rd16(m, a2 + 0x3Cu) - 0x0001u));    /* 0x016D44 subq.w #$1, $3c(a2) */
    wr32(m, a2 + 0x40u, rd32(m, a2 + 0x50u));                          /* 0x016D48 move.l $50(a2), $40(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x016D4E move.w #$a, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x016D54 move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x016D5A move.w #$30, $a8(a2) */
L_016D60:
    goto L_005960;                                                     /* 0x016D60 jmp $5960.w */
}
