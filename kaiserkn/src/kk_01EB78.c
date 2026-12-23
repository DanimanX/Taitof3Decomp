/* ROM 0x01EB6A: also translated in this file (lines with its addresses) */
/* ROM 0x01EB78: run the fighter's throw, reposition the defender, and reset the attacker on landing. */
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

int Kk_01EB78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01EC14u: goto L_01EC14;
    case 0x01EC48u: goto L_01EC48;
    case 0x01EC7Cu: goto L_01EC7C;
    case 0x01ECB6u: goto L_01ECB6;
    case 0x01ECC8u: goto L_01ECC8;
    case 0x005B10u: goto L_005B10;
    case 0x01EB72u: goto L_01EB72;
    default: goto L_01EB78;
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
L_01EB46:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x01EB46 move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_01EB54;       /* 0x01EB4A..0x01EB4E cmp.w $62(a2), d0 ; bne.b $1eb54 */
    r->a[1] += 0x0Cu;                                                  /* 0x01EB50 lea.l $c(a1), a1 */
L_01EB54:
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x01EB54 movea.l $aa(a2), a0 */
L_01EB58:
    if (rd16(m, r->a[0]) == 0u) goto L_01EB62;                         /* 0x01EB58..0x01EB5A tst.w (a0) ; beq.b $1eb62 */
    r->a[0] += 0x0Au;                                                  /* 0x01EB5C..0x01EB60 lea.l $a(a0), a0 ; bra.b $1eb58 */
    goto L_01EB58;
L_01EB62:
    push_long(m, r, 0x01EB66u);                                        /* 0x01EB62 jsr $1e952(pc) */
    if (Kk_01E952(m, r) < 0) return -1;
    push_long(m, r, 0x01EB6Au);                                        /* 0x01EB66 jsr $75f8.w */
    if (Kk_0075F8(m, r) < 0) return -1;
L_01EB6A:
    push_long(m, r, r->a[3]);                                          /* 0x01EB6A movem.l d6/a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x01EB72u);                                        /* 0x01EB6E jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01EB72:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x01EB72 movem.l (a7)+, d6/a1/a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->pc = rd32(m, r->a[7]);                                          /* 0x01EB76 rts */
    r->a[7] += 4u;
    if (r->pc == 0x01EC14u) goto L_01EC14;
    if (r->pc == 0x01EC48u) goto L_01EC48;
    if (r->pc == 0x01EC7Cu) goto L_01EC7C;
    if (r->pc == 0x01ECB6u) goto L_01ECB6;
    if (r->pc == 0x01ECC8u) goto L_01ECC8;
    return 0;
L_01EB78:
    push_long(m, r, r->d[0]);                                          /* 0x01EB78 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));             /* 0x01EB7C move.w $14(a3), d0 */
    push_long(m, r, 0x01EB86u);                                        /* 0x01EB80 jsr $7c2e.l */
    if (Kk_007C2E(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x01EB86 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    if (play_sound(m, r, 0xACu, 0x01EB98u) < 0) return -1;             /* 0x01EB8A..0x01EB98 jsr $7c16.l, sound 0xAC */
    wr16(m, r->a[3] + 0x1Au, 0x0029u);                                 /* 0x01EB9C move.w #$29, $1a(a3) */
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x04u));               /* 0x01EBA2 bset.b #$2, $0(a3) */
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x01u));               /* 0x01EBA8 bset.b #$0, $0(a3) */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) | 0x04u));         /* 0x01EBAE bset.b #$2, $2(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xF7u));         /* 0x01EBB4 bclr.b #$3, $3(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x01EBBA bclr.b #$2, $3(a2) */
    wr16(m, a2 + 0x5Au, 0x0051u);                                      /* 0x01EBC0 move.w #$51, $5a(a2) */
    wr16(m, r->a[3] + 0x5Au, 0u);                                      /* 0x01EBC6 clr.w $5a(a3) */
    wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u));    /* 0x01EBCA eori.w #$100, $c(a2) */
    wr16(m, r->a[3] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x01EBD0 move.w $c(a2), $c(a3) */
    wr32(m, r->a[3] + 0x04u, rd32(m, a2 + 0x04u));                     /* 0x01EBD6 move.l $4(a2), $4(a3) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01EBDC clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01EBE0 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01EBE4 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01EBE8 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01EBEC clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01EBF0 move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Au);                                 /* 0x01EBF6 move.w #$a, $10(a3) */
    r->d[6] = set_word(r->d[6], rd16(m, a2 + 0x1Cu));                  /* 0x01EBFC move.w $1c(a2), d6 */
    wr16(m, a2 + 0x1Eu, 0u);                                           /* 0x01EC00 clr.w $1e(a2) */
    push_long(m, r, 0x01EC08u);                                        /* 0x01EC04 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
L_01EC08:
    if (rd8(m, r->a[4] + 0x06u) == 0x01u) goto L_01EC16;               /* 0x01EC08..0x01EC0E cmpi.b #$1, $6(a4) ; beq.b $1ec16 */
    push_long(m, r, 0x01EC14u);                                        /* 0x01EC10 jsr $1eb46(pc) */
    goto L_01EB46;
L_01EC14:
    goto L_01EC08;                                                     /* 0x01EC14 bra.b $1ec08 */
L_01EC16:
    push_long(m, r, r->a[1]);                                          /* 0x01EC16 move.l a1, -(a7) */
    wr16(m, r->a[3] + 0x1Au, 0x0029u);                                 /* 0x01EC18 move.w #$29, $1a(a3) */
    r->a[0] = r->a[4];                                                 /* 0x01EC1E movea.l a4, a0 */
    r->a[1] = r->a[3];                                                 /* 0x01EC20 movea.l a3, a1 */
    push_long(m, r, 0x01EC28u);                                        /* 0x01EC22 jsr $3cf3e.l */
    if (Kk_03CF3E(m, r) < 0) return -1;
    a2 = r->a[2]; /* the callee leaves A2 = +0x6C of the victim (normally this fighter) */
    r->d[0] = set_word(r->d[0], 0x0032u);                              /* 0x01EC28 move.w #$32, d0 */
    push_long(m, r, 0x01EC32u);                                        /* 0x01EC2C jsr $7c68.l */
    if (add_damage(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x003Cu);                              /* 0x01EC32 move.w #$3c, d0 */
    push_long(m, r, 0x01EC3Cu);                                        /* 0x01EC36 jsr $7c6e.l */
    if (Kk_007C6E(m, r) < 0) return -1;
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x01EC3C movea.l (a7)+, a1 */
    push_long(m, r, 0x01EC44u);                                        /* 0x01EC3E jsr $1e9b0.l */
    if (Kk_01E9B0(m, r) < 0) return -1;
    push_long(m, r, 0x01EC48u);                                        /* 0x01EC44 jsr $1eb46(pc) */
    goto L_01EB46;
L_01EC48:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x0Cu));             /* 0x01EC48 move.w $c(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] ^ 0x0100u)); /* 0x01EC4C eori.w #$100, d0 */
    wr16(m, r->a[3] + 0x0Cu, (uint16_t)r->d[0]);                       /* 0x01EC50 move.w d0, $c(a3) */
    wr16(m, r->a[3] + 0x84u, (uint16_t)r->d[0]);                       /* 0x01EC54 move.w d0, $84(a3) */
    wr16(m, r->a[3] + 0x1Au, 0x0029u);                                 /* 0x01EC58 move.w #$29, $1a(a3) */
    push_long(m, r, 0x01EC62u);                                        /* 0x01EC5E jsr $1e98c(pc) */
    if (Kk_01E98C(m, r) < 0) return -1;
    push_long(m, r, r->a[3]);                                          /* 0x01EC62 move.l a3, -(a7) */
    push_word(m, r, rd16(m, r->a[3] + 0x14u));                         /* 0x01EC64 move.w $14(a3), -(a7) */
    push_long(m, r, 0x01EC6Cu);                                        /* 0x01EC68 jsr $c34.w */
    if (restart_task(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01EC6C addq.l #$6, a7 */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x01EC6E move.w $20(a2), $1e(a2) */
    wr8(m, r->a[5] + 0x3C25u, 0xFFu);                                  /* 0x01EC74 st.b $3c25(a5) */
    push_long(m, r, 0x01EC7Cu);                                        /* 0x01EC78 jsr $1eb46(pc) */
    goto L_01EB46;
L_01EC7C:
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) & 0xFBu));         /* 0x01EC7C bclr.b #$2, $2(a2) */
    wr16(m, a2 + 0x1Cu, (uint16_t)r->d[6]);                            /* 0x01EC82 move.w d6, $1c(a2) */
    if (play_sound(m, r, 0xAEu, 0x01EC94u) < 0) return -1;             /* 0x01EC86..0x01EC94 jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x63u, 0x01ECA6u) < 0) return -1;             /* 0x01EC98..0x01ECA6 jsr $7c16.l, sound 0x63 */
L_01ECAA:
    if (rd8(m, r->a[4] + 0x06u) == 0x03u) goto L_01ECB8;               /* 0x01ECAA..0x01ECB0 cmpi.b #$3, $6(a4) ; beq.b $1ecb8 */
    push_long(m, r, 0x01ECB6u);                                        /* 0x01ECB2 jsr $1eb6a(pc) */
    goto L_01EB6A;
L_01ECB6:
    goto L_01ECAA;                                                     /* 0x01ECB6 bra.b $1ecaa */
L_01ECB8:
    wr32(m, a2 + 0x40u, rd32(m, a2 + 0x50u));                          /* 0x01ECB8 move.l $50(a2), $40(a2) */
L_01ECBE:
    if ((int32_t)rd32(m, a2 + 0x08u) <= 0) goto L_01ECCA;              /* 0x01ECBE..0x01ECC2 tst.l $8(a2) ; ble.b $1ecca */
    push_long(m, r, 0x01ECC8u);                                        /* 0x01ECC4 jsr $1eb6a(pc) */
    goto L_01EB6A;
L_01ECC8:
    goto L_01ECBE;                                                     /* 0x01ECC8 bra.b $1ecbe */
L_01ECCA:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFEu));         /* 0x01ECCA..0x01ECD0 bclr.b #$0, $3(a2) ; jmp $5a70.w */
    goto L_005A70;
}
