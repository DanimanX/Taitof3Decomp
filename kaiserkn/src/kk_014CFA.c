/* ROM 0x014CFA: initialize the advancing attack, then switch to its recovery animation. */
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

int Kk_014CFA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x014E7Au: goto L_014E7A;
    case 0x014E54u: goto L_014E54;
    case 0x014D00u: goto L_014D00;
    case 0x014E34u: goto L_014E34;
    case 0x014EDEu: goto L_014EDE;
    default: goto L_014CFA;
    }
L_014CFA:
    wr16(m, a2 + 0x5Au, 0x005Au);                                      /* 0x014CFA move.w #$5a, $5a(a2) */
L_014D00:
    push_long(m, r, 0x014D04u);                                        /* 0x014D00 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x1Du, 0x014D12u) < 0) return -1;             /* 0x014D04..0x014D12 jsr $7c16.l, sound 0x1D */
    if (play_sound(m, r, 0x88u, 0x014D24u) < 0) return -1;             /* 0x014D16..0x014D24 jsr $7c16.l, sound 0x88 */
    wr32(m, a2 + 0x34u, 0x50000u);                                     /* 0x014D28 move.l #$50000, $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x014D30 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x014D34 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x014D38 clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0004u);                                      /* 0x014D3C move.w #$4, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x014D42 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x014D46 clr.w $9a(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x014D4A clr.w $54(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x014D4E move.w #$b, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                          /* 0x014D54 move.w $22(a2), $1e(a2) */
    push_long(m, r, 0x014D5Eu);                                        /* 0x014D5A jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    wr16(m, a2 + 0x6Au, 0x00C4u);                                      /* 0x014D5E move.w #$c4, $6a(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_014D70;             /* 0x014D64..0x014D6A btst.b #$0, $c(a2) ; beq.b $14d70 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x014D6C neg.l $34(a2) */
L_014D70:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_014E54;                      /* 0x014D70..0x014D74 tst.w $5e(a2) ; bne.w $14e54 */
    if (rd16(m, a2 + 0x54u) != 0u) goto L_014E3C;                      /* 0x014D78..0x014D7C tst.w $54(a2) ; bne.w $14e3c */
    if (rd8(m, r->a[5] + 0x6175u) != 0u) goto L_014E54;                /* 0x014D80..0x014D84 tst.b $6175(a5) ; bne.w $14e54 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x0Cu);            /* 0x014D88 move.b $c(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x01u); /* 0x014D8C andi.b #$1, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0];              /* 0x014D90 move.b d0, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] << 1); /* 0x014D92 lsl.b #$1, d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] | (uint8_t)r->d[1]); /* 0x014D94 or.b d1, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a2 + 0x01u);            /* 0x014D96 move.b $1(a2), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & 0x03u); /* 0x014D9A andi.b #$3, d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] ^ (uint8_t)r->d[1]); /* 0x014D9E eor.b d1, d0 */
    if ((uint8_t)r->d[0] == 0x02u) goto L_014E54;                      /* 0x014DA0..0x014DA4 cmpi.b #$2, d0 ; beq.w $14e54 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x014DA8 move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0007u)); /* 0x014DAC andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_014DC2;                        /* 0x014DB0 bne.b $14dc2 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x014DB2 move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                          /* 0x014DB6 move.l d0, -(a7) */
    push_word(m, r, 0x0026u);                                          /* 0x014DB8 move.w #$26, -(a7) */
    push_long(m, r, 0x014DC0u);                                        /* 0x014DBC jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x014DC0 addq.l #$6, a7 */
L_014DC2:
    if ((int16_t)rd16(m, a2 + 0x62u) < 0x6) goto L_014E2C;             /* 0x014DC2..0x014DC8 cmpi.w #$6, $62(a2) ; blt.b $14e2c */
    r->d[0] = 0x0u;                                                    /* 0x014DCA moveq #$0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x014DCC move.w $62(a2), d0 */
    if ((r->d[0] & 0x01u) != 0u) goto L_014E2C;                        /* 0x014DD0..0x014DD4 btst.b #$0, d0 ; bne.b $14e2c */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)(uint16_t)r->d[0] >> 1)); /* 0x014DD6 asr.w #$1, d0 */
    { int32_t n = (int32_t)r->d[0], q = n / (int16_t)0x0003u;          /* 0x014DD8 divs.w #$3, d0 */
      if (q == (int16_t)q) r->d[0] = ((uint32_t)(n % (int16_t)0x0003u) << 16) | (uint16_t)q; }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x014DDC swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x12CAu)); /* 0x014DDE addi.w #$12ca, d0 */
    r->a[3] = rd32(m, a2 + 0xAAu);                                     /* 0x014DE2 movea.l $aa(a2), a3 */
    r->a[3] += (uint32_t)(int32_t)(int16_t)0x000Au;                    /* 0x014DE6 adda.w #$a, a3 */
    wr16(m, r->a[3], (uint16_t)r->d[0]); r->a[3] += 2u;                /* 0x014DEA move.w d0, (a3)+ */
    wr16(m, r->a[3], 0x0000u); r->a[3] += 2u;                          /* 0x014DEC move.w #$0, (a3)+ */
    wr16(m, r->a[3], 0x0000u); r->a[3] += 2u;                          /* 0x014DF0 move.w #$0, (a3)+ */
    wr16(m, r->a[3], rd16(m, a2 + 0x10u)); r->a[3] += 2u;              /* 0x014DF4 move.w $10(a2), (a3)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x12u));                  /* 0x014DF8 move.w $12(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0004u)); /* 0x014DFC addq.w #$4, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, a2 + 0x0Cu))); /* 0x014DFE or.w $c(a2), d0 */
    wr16(m, r->a[3], (uint16_t)r->d[0]); r->a[3] += 2u;                /* 0x014E02 move.w d0, (a3)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x014E04 move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)(uint16_t)r->d[0] >> 1)); /* 0x014E08 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x014E0A andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x12CDu)); /* 0x014E0E addi.w #$12cd, d0 */
    wr16(m, r->a[3], (uint16_t)r->d[0]); r->a[3] += 2u;                /* 0x014E12 move.w d0, (a3)+ */
    wr16(m, r->a[3], 0x0000u); r->a[3] += 2u;                          /* 0x014E14 move.w #$0, (a3)+ */
    wr16(m, r->a[3], 0x0000u); r->a[3] += 2u;                          /* 0x014E18 move.w #$0, (a3)+ */
    wr16(m, r->a[3], rd16(m, a2 + 0x10u)); r->a[3] += 2u;              /* 0x014E1C move.w $10(a2), (a3)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x12u));                  /* 0x014E20 move.w $12(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0004u)); /* 0x014E24 addq.w #$4, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, a2 + 0x0Cu))); /* 0x014E26 or.w $c(a2), d0 */
    wr16(m, r->a[3], (uint16_t)r->d[0]); r->a[3] += 2u;                /* 0x014E2A move.w d0, (a3)+ */
L_014E2C:
    push_long(m, r, r->d[6]);                                          /* 0x014E2C movem.l d5-d6, -(a7) */
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x014E34u);                                        /* 0x014E30 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_014E34:
    r->d[5] = rd32(m, r->a[7]);                                        /* 0x014E34 movem.l (a7)+, d5-d6 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    goto L_014D70;                                                     /* 0x014E38 bra.w $14d70 */
L_014E3C:
    r->d[0] = 0x0u;                                                    /* 0x014E3C moveq #$0, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 0x04u));                  /* 0x014E3E move.w $4(a2), d1 */
    push_long(m, r, 0x014E48u);                                        /* 0x014E42 jsr $4d7d6.l */
    if (spark(m, r) < 0) return -1;
    push_long(m, r, a2);                                               /* 0x014E48 move.l a2, -(a7) */
    push_word(m, r, 0x0023u);                                          /* 0x014E4A move.w #$23, -(a7) */
    push_long(m, r, 0x014E52u);                                        /* 0x014E4E jsr $c3e.w */
    if (Kk_000C3E(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x014E52 addq.l #$6, a7 */
L_014E54:
    if (play_sound(m, r, 0x16u, 0x014E62u) < 0) return -1;             /* 0x014E54..0x014E62 jsr $7c16.l, sound 0x16 */
    goto L_014E7A;                                                     /* 0x014E66 bra.b $14e7a */
L_014E7A:
    if (play_sound(m, r, 0x89u, 0x014E88u) < 0) return -1;             /* 0x014E7A..0x014E88 jsr $7c16.l, sound 0x89 */
    wr16(m, a2 + 0x5Au, 0x005Bu);                                      /* 0x014E8C move.w #$5b, $5a(a2) */
    push_long(m, r, 0x014E96u);                                        /* 0x014E92 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x014E96 clr.w $5e(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x014E9A clr.w $54(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x014E9E clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x014EA2 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0x60000u);                                     /* 0x014EA6 move.l #$60000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFB000u);                                  /* 0x014EAE move.l #$ffffb000, $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0002u);                                      /* 0x014EB6 move.w #$2, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x014EBC clr.w $62(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x014EC0 move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x014EC6 move.w #$30, $a8(a2) */
    wr16(m, a2 + 0x6Au, 0x00C4u);                                      /* 0x014ECC..0x014ED2 move.w #$c4, $6a(a2) ; bra.b $14eda */
    goto L_014EDA;
L_014ED4:
    if ((int32_t)rd32(m, a2 + 0x08u) <= 0) goto L_014EE0;              /* 0x014ED4..0x014ED8 tst.l $8(a2) ; ble.b $14ee0 */
L_014EDA:
    push_long(m, r, 0x014EDEu);                                        /* 0x014EDA jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_014EDE:
    goto L_014ED4;                                                     /* 0x014EDE bra.b $14ed4 */
L_014EE0:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x014EE0 clr.w $5c(a2) */
    wr16(m, a2 + 0xA8u, 0u);                                           /* 0x014EE4..0x014EE8 clr.w $a8(a2) ; jmp $5a74.w */
    r->pc = 0x005A74u; return 0;
}
