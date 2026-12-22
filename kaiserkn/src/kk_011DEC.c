/* ROM 0x011DEC: fighter move code reached through the jump table at 0x0103E2: one entry per handler: 0x011DEC
 * (animation 0x62, sound 0x39/0xB2/0x34/0x93), 0x01203E. */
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

/* ROM 0x01203E */
static int sKk_01203E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x01203E movea.l $aa(a2), a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x000Au;                    /* 0x012042 adda.w #$a, a0 */
    if ((r->d[6] & 0x01u) != 0u) goto L_012078;                        /* 0x012046..0x01204A btst.b #$0, d6 ; bne.b $12078 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x02u));             /* 0x01204C move.w $2(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x012050 add.w $16(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x012054 move.w d0, (a0)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0xC4u));                  /* 0x012056 move.w $c4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x04u))); /* 0x01205A sub.w $4(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x01205E move.w d0, (a0)+ */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);                    /* 0x012060 move.w d5, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x08u))); /* 0x012062 sub.w $8(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x012066 move.w d0, (a0)+ */
    wr16(m, r->a[0], 0x0009u); r->a[0] += 2u;                          /* 0x012068 move.w #$9, (a0)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x12u));                  /* 0x01206C move.w $12(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, a2 + 0x0Cu))); /* 0x012070 or.w $c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x012074 move.w d0, (a0)+ */
    r->pc = rd32(m, r->a[7]);                                          /* 0x012076 rts */
    r->a[7] += 4u;
    return 0;
L_012078:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x02u));             /* 0x012078 move.w $2(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x01207C add.w $16(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x012080 move.w d0, (a0)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0xC6u));                  /* 0x012082 move.w $c6(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x04u))); /* 0x012086 sub.w $4(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x01208A move.w d0, (a0)+ */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);                    /* 0x01208C move.w d5, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x08u))); /* 0x01208E sub.w $8(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x012092 move.w d0, (a0)+ */
    wr16(m, r->a[0], 0x0009u); r->a[0] += 2u;                          /* 0x012094 move.w #$9, (a0)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x12u));                  /* 0x012098 move.w $12(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, a2 + 0x0Cu))); /* 0x01209C or.w $c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x0120A0 move.w d0, (a0) */
    r->pc = rd32(m, r->a[7]);                                          /* 0x0120A2 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_011DEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01203Eu: goto L_01203E;
    case 0x011F48u: goto L_011F48;
    case 0x01200Cu: goto L_01200C;
    default: goto L_011DEC;
    }
L_011DEC:
    push_long(m, r, 0x011DF0u);                                        /* 0x011DEC jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x54) { r->pc = 0x01068Au; return 0; } /* 0x011DF0..0x011DF4 cmpi.w #$54, d0 ; bgt.w $1068a */
    r->d[0] = 0x1Cu;                                                   /* 0x011DF8 moveq #$1c, d0 */
    r->d[1] = 0x3u;                                                    /* 0x011DFA moveq #$3, d1 */
    push_long(m, r, 0x011E00u);                                        /* 0x011DFC jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] < 0) { r->pc = 0x01068Au; return 0; } /* 0x011E00..0x011E02 tst.w d0 ; bmi.w $1068a */
    wr16(m, a2 + 0x5Au, 0x0062u);                                      /* 0x011E06 move.w #$62, $5a(a2) */
    push_long(m, r, 0x011E10u);                                        /* 0x011E0C jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, r->d[0]);                                          /* 0x011E10 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));             /* 0x011E14 move.w $14(a3), d0 */
    push_long(m, r, 0x011E1Eu);                                        /* 0x011E18 jsr $7c2e.l */
    if (Kk_007C2E(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x011E1E movem.l (a7)+, d0 */
    r->a[7] += 4u;
    if (play_sound(m, r, 0x39u, 0x011E30u) < 0) return -1;             /* 0x011E22..0x011E30 jsr $7c16.l, sound 0x39 */
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x04u));               /* 0x011E34 bset.b #$2, $0(a3) */
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x01u));               /* 0x011E3A bset.b #$0, $0(a3) */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) | 0x04u));         /* 0x011E40 bset.b #$2, $2(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x011E46 bclr.b #$2, $3(a2) */
    wr32(m, r->a[3] + 0x04u, rd32(m, a2 + 0x04u));                     /* 0x011E4C move.l $4(a2), $4(a3) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x011E52 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x011E56 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x011E5A clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x011E5E clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x011E62 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x011E66 move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Au);                                 /* 0x011E6C move.w #$a, $10(a3) */
    wr16(m, r->a[3] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x011E72 move.w $c(a2), $c(a3) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x011E78 clr.w $54(a2) */
    wr16(m, a2 + 0x1Eu, 0u);                                           /* 0x011E7C clr.w $1e(a2) */
    wr16(m, r->a[3] + 0x1Au, 0x002Au);                                 /* 0x011E80 move.w #$2a, $1a(a3) */
    r->d[7] = 0x0u;                                                    /* 0x011E86 moveq #$0, d7 */
L_011E88:
    if (rd8(m, r->a[4] + 0x06u) == 0x02u) goto L_011F62;               /* 0x011E88..0x011E8E cmpi.b #$2, $6(a4) ; beq.w $11f62 */
    if ((uint16_t)r->d[7] != 0u) goto L_011F26;                        /* 0x011E92..0x011E94 tst.w d7 ; bne.w $11f26 */
    if (rd8(m, r->a[4] + 0x06u) != 0x01u) goto L_011F0A;               /* 0x011E98..0x011E9E cmpi.b #$1, $6(a4) ; bne.b $11f0a */
    r->a[0] = r->a[4];                                                 /* 0x011EA0 movea.l a4, a0 */
    push_long(m, r, r->a[1]);                                          /* 0x011EA2 movem.l a1, -(a7) */
    r->a[1] = rd32(m, a2 + 0x6Cu);                                     /* 0x011EA6 movea.l $6c(a2), a1 */
    push_long(m, r, 0x011EB0u);                                        /* 0x011EAA jsr $3cf3e.l */
    if (Kk_03CF3E(m, r) < 0) return -1;
    a2 = r->a[2]; /* the callee leaves A2 = +0x6C of the victim (normally this fighter) */
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x011EB0 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x04u));             /* 0x011EB4 move.w $4(a1), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_011EC2;             /* 0x011EB8..0x011EBE btst.b #$0, $c(a2) ; bne.b $11ec2 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x011EC0 neg.w d0 */
L_011EC2:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x04u))); /* 0x011EC2 add.w $4(a2), d0 */
    wr16(m, r->a[3] + 0x04u, (uint16_t)r->d[0]);                       /* 0x011EC6 move.w d0, $4(a3) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x08u));                  /* 0x011ECA move.w $8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[1] + 0x06u))); /* 0x011ECE add.w $6(a1), d0 */
    wr16(m, r->a[3] + 0x08u, (uint16_t)r->d[0]);                       /* 0x011ED2 move.w d0, $8(a3) */
    wr16(m, r->a[3] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x011ED6 move.w $c(a2), $c(a3) */
    wr16(m, r->a[3] + 0x0Cu, (uint16_t)(rd16(m, r->a[3] + 0x0Cu) ^ 0x0100u)); /* 0x011EDC eori.w #$100, $c(a3) */
    r->d[0] = set_word(r->d[0], 0x0032u);                              /* 0x011EE2 move.w #$32, d0 */
    push_long(m, r, 0x011EEAu);                                        /* 0x011EE6 jsr $7c68.w */
    if (add_damage(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x003Cu);                              /* 0x011EEA move.w #$3c, d0 */
    push_long(m, r, 0x011EF2u);                                        /* 0x011EEE jsr $7c6e.w */
    if (Kk_007C6E(m, r) < 0) return -1;
    push_long(m, r, r->a[3]);                                          /* 0x011EF2 move.l a3, -(a7) */
    push_word(m, r, rd16(m, r->a[3] + 0x14u));                         /* 0x011EF4 move.w $14(a3), -(a7) */
    push_long(m, r, 0x011EFCu);                                        /* 0x011EF8 jsr $c34.w */
    if (restart_task(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x011EFC addq.l #$6, a7 */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x011EFE move.w $20(a2), $1e(a2) */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x011F04 moveq #$ff, d7 */
    wr8(m, r->a[5] + 0x3C25u, 0xFFu);                                  /* 0x011F06 st.b $3c25(a5) */
L_011F0A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x011F0A move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_011F18;       /* 0x011F0E..0x011F12 cmp.w $62(a2), d0 ; bne.b $11f18 */
    r->a[1] += 0x0Cu;                                                  /* 0x011F14 lea.l $c(a1), a1 */
L_011F18:
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x08u));                     /* 0x011F18 move.w $8(a1), $1c(a2) */
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x011F1E movea.l $aa(a2), a0 */
    push_long(m, r, 0x011F26u);                                        /* 0x011F22 jsr $75f8.w */
    if (Kk_0075F8(m, r) < 0) return -1;
L_011F26:
    if (rd16(m, a2 + 0x62u) != 0x000Bu) goto L_011F40;                 /* 0x011F26..0x011F2C cmpi.w #$b, $62(a2) ; bne.b $11f40 */
    if (play_sound(m, r, 0xB2u, 0x011F3Cu) < 0) return -1;             /* 0x011F2E..0x011F3C jsr $7c16.l, sound 0xB2 */
L_011F40:
    push_long(m, r, r->a[3]);                                          /* 0x011F40 movem.l d6/a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x011F48u);                                        /* 0x011F44 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_011F48:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x011F48 movem.l (a7)+, d6/a1/a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    if ((int16_t)(uint16_t)r->d[7] >= 0) goto L_011E88;                /* 0x011F4C..0x011F4E tst.w d7 ; bpl.w $11e88 */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) & 0xFBu));         /* 0x011F52 bclr.b #$2, $2(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x011F58..0x011F5E move.w $bc(a2), $1c(a2) ; bra.w $11e88 */
    goto L_011E88;
L_011F62:
    if (play_sound(m, r, 0x34u, 0x011F70u) < 0) return -1;             /* 0x011F62..0x011F70 jsr $7c16.l, sound 0x34 */
    if (play_sound(m, r, 0x93u, 0x011F82u) < 0) return -1;             /* 0x011F74..0x011F82 jsr $7c16.l, sound 0x93 */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x011F86 clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x011F8A move.w #$a, $10(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x011F90 move.w $4(a2), d0 */
    wr16(m, a2 + 0xC4u, (uint16_t)r->d[0]);                            /* 0x011F94 move.w d0, $c4(a2) */
    wr16(m, a2 + 0xC6u, (uint16_t)r->d[0]);                            /* 0x011F98 move.w d0, $c6(a2) */
    r->d[5] = 0x0u;                                                    /* 0x011F9C moveq #$0, d5 */
    r->d[6] = 0x0u;                                                    /* 0x011F9E moveq #$0, d6 */
    r->d[7] = 0x0u;                                                    /* 0x011FA0 moveq #$0, d7 */
L_011FA2:
    if (rd8(m, r->a[4] + 0x06u) == 0x03u) goto L_011FC4;               /* 0x011FA2..0x011FA8 cmpi.b #$3, $6(a4) ; beq.w $11fc4 */
    if ((uint16_t)r->d[7] != 0u) goto L_012000;                        /* 0x011FAC..0x011FAE tst.w d7 ; bne.b $12000 */
    if (rd8(m, r->a[4] + 0x06u) != 0x01u) goto L_012004;               /* 0x011FB0..0x011FB6 cmpi.b #$1, $6(a4) ; bne.w $12004 */
    wr16(m, a2 + 0x08u, 0x00E0u);                                      /* 0x011FBA move.w #$e0, $8(a2) */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x011FC0..0x011FC2 moveq #$ff, d7 ; bra.b $12000 */
    goto L_012000;
L_011FC4:
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) >= 0) goto L_011FD4;         /* 0x011FC4..0x011FC8 tst.l $3c(a3) ; bpl.b $11fd4 */
    if ((int16_t)rd16(m, r->a[3] + 0x08u) <= 0xB0) { r->pc = 0x0120B4u; return 0; } /* 0x011FCA..0x011FD0 cmpi.w #$b0, $8(a3) ; ble.w $120b4 */
L_011FD4:
    if ((int16_t)(uint16_t)r->d[7] <= -0x2) goto L_012000;             /* 0x011FD4..0x011FD8 cmpi.w #$fffe, d7 ; ble.b $12000 */
    r->d[5] = set_word(r->d[5], 0x0050u);                              /* 0x011FDA move.w #$50, d5 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0xC4u));                  /* 0x011FDE move.w $c4(a2), d0 */
    wr16(m, a2 + 0xC4u, rd16(m, a2 + 0xC6u));                          /* 0x011FE2 move.w $c6(a2), $c4(a2) */
    wr16(m, a2 + 0xC6u, (uint16_t)r->d[0]);                            /* 0x011FE8 move.w d0, $c6(a2) */
    r->d[7] = 0xFFFFFFFEu;                                             /* 0x011FEC moveq #$fe, d7 */
    if (play_sound(m, r, 0x93u, 0x011FFCu) < 0) return -1;             /* 0x011FEE..0x011FFC jsr $7c16.l, sound 0x93 */
L_012000:
    push_long(m, r, 0x012004u);                                        /* 0x012000 jsr $1203e(pc) */
    if (sKk_01203E(m, r) < 0) return -1;
L_012004:
    push_long(m, r, r->a[3]);                                          /* 0x012004 movem.l d5-d6/a3, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x01200Cu);                                        /* 0x012008 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01200C:
    r->d[5] = rd32(m, r->a[7]);                                        /* 0x01200C movem.l (a7)+, d5-d6/a3 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    if ((uint16_t)r->d[7] == 0u) goto L_011FA2;                        /* 0x012010..0x012012 tst.w d7 ; beq.b $11fa2 */
    if ((uint16_t)r->d[7] == 0xFFFDu) goto L_011FA2;                   /* 0x012014..0x012018 cmpi.w #$fffd, d7 ; beq.b $11fa2 */
    if ((int16_t)(uint16_t)r->d[7] > -0x2) goto L_012030;              /* 0x01201A..0x01201E cmpi.w #$fffe, d7 ; bgt.b $12030 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0xC4u));                  /* 0x012020 move.w $c4(a2), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x04u)) goto L_012030;       /* 0x012024..0x012028 cmp.w $4(a2), d0 ; bne.b $12030 */
    r->d[7] = 0xFFFFFFFDu;                                             /* 0x01202A..0x01202C moveq #$fd, d7 ; bra.w $11fa2 */
    goto L_011FA2;
L_012030:
    wr16(m, a2 + 0xC4u, (uint16_t)(rd16(m, a2 + 0xC4u) + 0x0004u));    /* 0x012030 addq.w #$4, $c4(a2) */
    wr16(m, a2 + 0xC6u, (uint16_t)(rd16(m, a2 + 0xC6u) - 0x0004u));    /* 0x012034 subq.w #$4, $c6(a2) */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x012038..0x01203A addq.w #$1, d6 ; bra.w $11fa2 */
    goto L_011FA2;
L_01203E:
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x01203E movea.l $aa(a2), a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x000Au;                    /* 0x012042 adda.w #$a, a0 */
    if ((r->d[6] & 0x01u) != 0u) goto L_012078;                        /* 0x012046..0x01204A btst.b #$0, d6 ; bne.b $12078 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x02u));             /* 0x01204C move.w $2(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x012050 add.w $16(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x012054 move.w d0, (a0)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0xC4u));                  /* 0x012056 move.w $c4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x04u))); /* 0x01205A sub.w $4(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x01205E move.w d0, (a0)+ */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);                    /* 0x012060 move.w d5, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x08u))); /* 0x012062 sub.w $8(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x012066 move.w d0, (a0)+ */
    wr16(m, r->a[0], 0x0009u); r->a[0] += 2u;                          /* 0x012068 move.w #$9, (a0)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x12u));                  /* 0x01206C move.w $12(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, a2 + 0x0Cu))); /* 0x012070 or.w $c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x012074 move.w d0, (a0)+ */
    r->pc = rd32(m, r->a[7]);                                          /* 0x012076 rts */
    r->a[7] += 4u;
    return 0;
L_012078:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x02u));             /* 0x012078 move.w $2(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x01207C add.w $16(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x012080 move.w d0, (a0)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0xC6u));                  /* 0x012082 move.w $c6(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x04u))); /* 0x012086 sub.w $4(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x01208A move.w d0, (a0)+ */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);                    /* 0x01208C move.w d5, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x08u))); /* 0x01208E sub.w $8(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x012092 move.w d0, (a0)+ */
    wr16(m, r->a[0], 0x0009u); r->a[0] += 2u;                          /* 0x012094 move.w #$9, (a0)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x12u));                  /* 0x012098 move.w $12(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, a2 + 0x0Cu))); /* 0x01209C or.w $c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x0120A0 move.w d0, (a0) */
    r->pc = rd32(m, r->a[7]);                                          /* 0x0120A2 rts */
    r->a[7] += 4u;
    return 0;
}
