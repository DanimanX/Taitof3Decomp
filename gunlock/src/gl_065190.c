/* ROM 0x065190: arms the spinning "wheel" enemy and runs it: 0x03A8EA picks
 * the nearest player box into $64(A4), 0x00A6C2 turns the $68/$6a aim, then
 * the $6526e / $6536a / $6539e / $65450 states steer $18/$1c into $8/$c and
 * 0x02DA84 draws it; the 0x655FE death path leaves for 0x03AFBA. */
#include "gl_auto.h"

#pragma GCC diagnostic ignored "-Wunused-label"

/* ROM 0x009E4E: D0 = (int16)0x9EF6[D0.b], A0 = 0x9EF6 (rts pops). */
static void w19_ang4e(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009EF6u;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu));
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(uint16_t)r->d[0] * 2u));
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];
    r->a[7] += 4u;
}

/* ROM 0x009E5E: D0 = (int16)0x9F76[D0.b], A0 = 0x9F76 (rts pops). */
static void w19_ang5e(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009F76u;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu));
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(uint16_t)r->d[0] * 2u));
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];
    r->a[7] += 4u;
}

/* ROM 0x03A8EA: A1 = the box (A5-0x34ec / A5-0x33ec) of the nearest of the
 * two players to (D0,D1) when both are active, else A1 = A5-0x34ec. */
static void w19_3a8ea(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d4;
    uint16_t best = 0xFFFFu;
    uint32_t d0, d1;

    d0 = rd32(m, r->a[4] + 0x08u);                           /* 0x03A8EA movem.l $8(a4), d0-d1 */
    d1 = rd32(m, r->a[4] + 0x0Cu);
    r->d[0] = d0;
    r->d[1] = d1;
    d4 = rd8(m, a5 - 0x34EEu);                               /* 0x03A8F0 move.b -$34ee(a5), d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4;
    if (d4 == 0u || (d4 & 2u) == 0u) {                       /* 0x03A8F4 beq / 0x03A8FA beq */
        r->a[1] = a5 - 0x34ECu;                              /* 0x03A92A lea.l -$34ec(a5), a1 */
        r->a[7] += 4u;                                       /* 0x03A92E rts */
        return;
    }
    if ((d4 & 1u) == 0u) {                                   /* 0x03A8FC btst.b #0,d4 ; 0x03A900 beq */
        r->a[1] = a5 - 0x33ECu;                              /* 0x03A930 lea.l -$33ec(a5), a1 */
        r->a[7] += 4u;                                       /* 0x03A934 rts */
        return;
    }
    push_long(m, r, d0);                                     /* 0x03A902 movem.l d0-d1, -(a7) */
    push_long(m, r, d1);
    r->d[2] = rd32(m, a5 - 0x34E4u);                         /* 0x03A906 movem.l -$34e4(a5), d2-d3 */
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0003A912u);                            /* 0x03A90C jsr $b7b6.l */
    if (Gl_00B7B6(m, r) < 0) {
        r->a[7] -= 8u;
        return;
    }
    best = (uint16_t)r->d[1];                                /* 0x03A912 move.w d1, d4 */
    r->d[4] = set_word(r->d[4], best);
    d1 = rd32(m, r->a[7]);                                   /* 0x03A914 movem.l (a7)+, d0-d1 */
    d0 = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = rd32(m, a5 - 0x33E4u);                         /* 0x03A918 movem.l -$33e4(a5), d2-d3 */
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0003A924u);                            /* 0x03A91E jsr $b7b6.l */
    if (Gl_00B7B6(m, r) < 0) return;
    if ((uint16_t)r->d[1] <= (uint16_t)r->d[4]) {             /* 0x03A924 cmp.w d4,d1 ; 0x03A926 bls */
        r->a[1] = a5 - 0x33ECu;                              /* 0x03A930 */
    } else {
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);      /* 0x03A928 move.w d4, d1 */
        r->a[1] = a5 - 0x34ECu;                              /* 0x03A92A */
    }
    r->a[7] += 4u;                                           /* 0x03A92E / 0x03A934 rts */
}

int Gl_065190(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;

    wr16(m, a4 + 0x46u, 0x001Au);                                    /* 0x065190 move.w #$1a, $46(a4) */
    if (rd8(m, a4 + 0x40u) != 0u) {                                  /* 0x065196 tst.b $40(a4) ; 0x06519A beq */
        wr16(m, a4 + 0x46u, 0x0038u);                                /* 0x06519C move.w #$38, $46(a4) */
    }
    wr32(m, a4 + 0x28u, 0x00000E00u);                                /* 0x0651A2 move.l #$e00, $28(a4) */
    wr32(m, a4 + 0x2Cu, 0x00000E00u);                                /* 0x0651AA move.l #$e00, $2c(a4) */
    wr16(m, a4 + 0x36u, 0x0008u);                                    /* 0x0651B2 move.w #$8, $36(a4) */
    wr32(m, a4 + 0x10u, 0u);                                         /* 0x0651B8 clr.l $10(a4) */
    push_long(m, r, 0x000651C2u);                                    /* 0x0651BC jsr $3a8ea.l */
    w19_3a8ea(m, r);
    wr32(m, a4 + 0x64u, r->a[1]);                                    /* 0x0651C2 move.l a1, $64(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                                   /* 0x0651C6 movem.l $8(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    {                                                                /* 0x0651CC movem.l ([$64,a4],$8), d2-d3 */
        uint32_t p = rd32(m, a4 + 0x64u) + 8u;
        r->d[2] = rd32(m, p);
        r->d[3] = rd32(m, p + 4u);
    }
    push_long(m, r, 0x000651DCu);                                    /* 0x0651D6 jsr $a6c2.l */
    if (Gl_00A6C2(m, r) < 0) return -1;
    wr8(m, a4 + 0x68u, (uint8_t)r->d[0]);                            /* 0x0651DC move.b d0, $68(a4) */
    wr16(m, a4 + 0x6Au, (uint16_t)r->d[1]);                          /* 0x0651E0 move.w d1, $6a(a4) */
    wr16(m, a4 + 0x3Au, 0xFFFFu);                                    /* 0x0651E4 move.w #$ffff, $3a(a4) */
    wr16(m, a4 + 0x60u, rd16(m, a4 + 0x02u));                        /* 0x0651EA move.w $2(a4), $60(a4) */
    wr8(m, a4 + 0x38u, rd8(m, a4 + 0x68u));                          /* 0x0651F0 move.b $68(a4), $38(a4) */
    wr8(m, a4 + 0x39u, 0x80u);                                       /* 0x0651F6 move.b #$80, $39(a4) */
    if (rd16(m, a5 - 0x5CEEu) == 7u) {                               /* 0x0651FC cmpi.w #$7 ; 0x065202 beq.w */
        goto L653CE;
    }
    r->d[0] = rd32(m, a5 - 0x7F0Au);                                 /* 0x065206 move.l -$7f0a(a5), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x02u));                /* 0x06520A move.w $2(a4), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x1Fu)); /* 0x06520E andi.w #$1f, d1 */
    {   /* 0x065212 rol.l d1, d0 */
        unsigned n = (unsigned)((uint16_t)r->d[1] & 63u);
        r->d[0] = n ? ((r->d[0] << n) | (r->d[0] >> (32u - n))) : r->d[0];
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint16_t)r->d[0] & 0x001Fu); /* 0x065214 andi.b #$1f */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              (uint8_t)(((uint16_t)r->d[0] & 0x00FFu) - 0x0Fu);      /* 0x065218 subi.b #$f, d0 */
    wr8(m, a4 + 0x38u, (uint8_t)(rd8(m, a4 + 0x38u) + (uint8_t)r->d[0])); /* 0x06521C add.b d0, $38(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x38u);  /* 0x065220 move.b $38(a4), d0 */
    push_long(m, r, 0x0006522Au);                                    /* 0x065224 jsr $9e5e.l */
    w19_ang5e(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                     /* 0x06522A asr.l #$4, d0 */
    wr32(m, a4 + 0x18u, r->d[0]);                                    /* 0x06522C move.l d0, $18(a4) */
    wr32(m, a4 + 0xB0u, r->d[0]);                                    /* 0x065230 move.l d0, $b0(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x38u);  /* 0x065234 move.b $38(a4), d0 */
    push_long(m, r, 0x0006523Eu);                                    /* 0x065238 jsr $9e4e.l */
    w19_ang4e(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                     /* 0x06523E asr.l #$4, d0 */
    wr32(m, a4 + 0x1Cu, r->d[0]);                                    /* 0x065240 move.l d0, $1c(a4) */
    wr32(m, a4 + 0xB4u, r->d[0]);                                    /* 0x065244 move.l d0, $b4(a4) */
    wr16(m, a4 + 0xB8u, 0x0400u);                                    /* 0x065248 move.w #$400, $b8(a4) */
    wr8(m, a4 + 0xA8u, 0x00u);                                       /* 0x06524E sf.b $a8(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x7F08u));              /* 0x065252 move.w -$7f08(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 3u)); /* 0x065256 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 2u));  /* 0x06525A addq.w #$2, d0 */
    wr16(m, a4 + 0xAAu, (uint16_t)r->d[0]);                          /* 0x06525C move.w d0, $aa(a4) */
    wr16(m, a4 + 0xA0u, 0x005Au);                                    /* 0x065260 move.w #$5a, $a0(a4) */
    wr32(m, a4 + 0x04u, 0x0006526Eu);                                /* 0x065266 move.l #$6526e, $4(a4) */

L6526E:
    w = (uint16_t)(rd16(m, a4 + 0xA0u) - 1u);                        /* 0x06526E subq.w #$1, $a0(a4) */
    wr16(m, a4 + 0xA0u, w);
    if ((w & 0x8000u) != 0u) {                                       /* 0x065272 bmi.w */
        goto L6536A;
    }
    r->d[7] = set_word(r->d[7], rd16(m, a4 + 0x6Au));                /* 0x065276 move.w $6a(a4), d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] << 2)); /* 0x06527A lsl.w #$2, d7 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                  /* 0x06527C move.w d7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 1)); /* 0x06527E lsr.w #$1, d0 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + (uint16_t)r->d[0])); /* 0x065280 add.w d0, d7 */
    if ((int16_t)(uint16_t)r->d[7] > 0x0400) {                       /* 0x065282 cmpi.w #$400 ; 0x065286 ble */
        r->d[7] = set_word(r->d[7], 0x0400u);                        /* 0x065288 move.w #$400, d7 */
    }
    if ((int16_t)(uint16_t)r->d[7] < 0x0200) {                       /* 0x06528C cmpi.w #$200 ; 0x065290 bge */
        r->d[7] = set_word(r->d[7], 0x0200u);                        /* 0x065292 move.w #$200, d7 */
    }
    wr16(m, a4 + 0xB8u, (uint16_t)r->d[7]);                          /* 0x065296 move.w d7, $b8(a4) */
    if ((rd8(m, a4 + 0xA8u) & 0x80u) != 0u) {                        /* 0x06529A tst.b $a8(a4) ; 0x06529E bmi */
        goto L652F2;
    }
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x26u));                /* 0x0652A0 move.w $26(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00A0u)); /* 0x0652A4 addi.w #$a0 */
    if ((uint16_t)r->d[0] > 0x0140u) {                               /* 0x0652A8 cmpi.w #$140 ; 0x0652AC bhi */
        goto L652F2;
    }
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x24u));                /* 0x0652AE move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0070u)); /* 0x0652B2 addi.w #$70 */
    if ((uint16_t)r->d[0] > 0x00E0u) {                               /* 0x0652B6 cmpi.w #$e0 ; 0x0652BA bhi */
        goto L652F2;
    }
    w = (uint16_t)(rd16(m, a4 + 0xAAu) - 1u);                        /* 0x0652BC subq.w #$1, $aa(a4) */
    wr16(m, a4 + 0xAAu, w);
    if ((w & 0x8000u) == 0u) {                                       /* 0x0652C0 bpl.b */
        goto L652F2;
    }
    wr8(m, a4 + 0xA8u, 0xFFu);                                       /* 0x0652C2 st.b $a8(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x02u));                /* 0x0652C6 move.w $2(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 7u)); /* 0x0652CA andi.w #$7, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x5CF0u));              /* 0x0652CE move.w -$5cf0(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 1)); /* 0x0652D2 lsr.w #$1, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 2u));  /* 0x0652D4 addq.w #$2, d1 */
    if ((uint16_t)r->d[0] >= (uint16_t)r->d[1]) {                    /* 0x0652D6 cmp.w d1,d0 ; 0x0652D8 bcc */
        goto L652F2;
    }
    r->d[0] = rd32(m, a4 + 0x08u);                                   /* 0x0652DA move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                   /* 0x0652DE move.l $c(a4), d1 */
    r->d[4] = 0x00010000u;                                           /* 0x0652E2 move.l #$10000, d4 */
    r->a[0] = a4 + 0x08u;                                            /* 0x0652E8 lea.l $8(a4), a0 */
    push_long(m, r, 0x000652F2u);                                    /* 0x0652EC jsr $3c6b8.l */
    if (Gl_03C6B8(m, r) < 0) return -1;

L652F2:
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x68u);  /* 0x0652F2 move.b $68(a4), d2 */
    r->d[1] = set_word(r->d[1], 0x0100u);                            /* 0x0652F6 move.w #$100, d1 */
    push_long(m, r, 0x00065300u);                                    /* 0x0652FA jsr $3a9ae.l */
    if (Gl_03A9AE(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x60u));                /* 0x065300 move.w $60(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 3u));  /* 0x065304 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) {                                   /* 0x065308 bne.b */
        goto L6533A;
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x38u);  /* 0x06530A move.b $38(a4), d0 */
    push_long(m, r, 0x00065314u);                                    /* 0x06530E jsr $9e5e.l */
    w19_ang5e(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] *
                         (int32_t)(int16_t)rd16(m, a4 + 0xB8u));       /* 0x065314 muls.w $b8(a4), d0 */
    r->d[0] = r->d[0] << 2;                                          /* 0x065318 asl.l #$2, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x06531A swap */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];          /* 0x06531C ext.l d0 */
    wr32(m, a4 + 0xB0u, r->d[0]);                                    /* 0x06531E move.l d0, $b0(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x38u);  /* 0x065322 move.b $38(a4), d0 */
    push_long(m, r, 0x0006532Cu);                                    /* 0x065326 jsr $9e4e.l */
    w19_ang4e(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] *
                         (int32_t)(int16_t)rd16(m, a4 + 0xB8u));       /* 0x06532C muls.w $b8(a4), d0 */
    r->d[0] = r->d[0] << 2;                                          /* 0x065330 asl.l #$2, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x065332 swap */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];          /* 0x065334 ext.l d0 */
    wr32(m, a4 + 0xB4u, r->d[0]);                                    /* 0x065336 move.l d0, $b4(a4) */

L6533A:
    r->d[0] = rd32(m, a4 + 0xB0u);                                   /* 0x06533A move.l $b0(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x18u);                                   /* 0x06533E move.l $18(a4), d1 */
    r->d[0] -= r->d[1];                                              /* 0x065342 sub.l d1, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                     /* 0x065344 asr.l #$4, d0 */
    r->d[1] += r->d[0];                                              /* 0x065346 add.l d0, d1 */
    wr32(m, a4 + 0x18u, r->d[1]);                                    /* 0x065348 move.l d1, $18(a4) */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[1]);              /* 0x06534C add.l d1, $8(a4) */
    r->d[0] = rd32(m, a4 + 0xB4u);                                   /* 0x065350 move.l $b4(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x1Cu);                                   /* 0x065354 move.l $1c(a4), d1 */
    r->d[0] -= r->d[1];                                              /* 0x065358 sub.l d1, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                     /* 0x06535A asr.l #$4, d0 */
    r->d[1] += r->d[0];                                              /* 0x06535C add.l d0, d1 */
    wr32(m, a4 + 0x1Cu, r->d[1]);                                    /* 0x06535E move.l d1, $1c(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);              /* 0x065362 add.l d1, $c(a4) */
    goto L6554C;                                                     /* 0x065366 bra.w */

L6536A:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x38u);  /* 0x06536A move.b $38(a4), d0 */
    push_long(m, r, 0x00065374u);                                    /* 0x06536E jsr $9e5e.l */
    w19_ang5e(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                     /* 0x065374 asr.l #$4, d0 */
    r->d[1] = r->d[0];                                               /* 0x065376 move.l d0, d1 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 1);                     /* 0x065378 asr.l #$1, d1 */
    r->d[0] += r->d[1];                                              /* 0x06537A add.l d1, d0 */
    wr32(m, a4 + 0xA8u, r->d[0]);                                    /* 0x06537C move.l d0, $a8(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x38u);  /* 0x065380 move.b $38(a4), d0 */
    push_long(m, r, 0x0006538Au);                                    /* 0x065384 jsr $9e4e.l */
    w19_ang4e(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                     /* 0x06538A asr.l #$4, d0 */
    r->d[1] = r->d[0];                                               /* 0x06538C move.l d0, d1 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 1);                     /* 0x06538E asr.l #$1, d1 */
    r->d[0] += r->d[1];                                              /* 0x065390 add.l d1, d0 */
    wr32(m, a4 + 0xACu, r->d[0]);                                    /* 0x065392 move.l d0, $ac(a4) */
    wr32(m, a4 + 0x04u, 0x0006539Eu);                                /* 0x065396 move.l #$6539e, $4(a4) */

L6539E:
    r->d[0] = rd32(m, a4 + 0xA8u);                                   /* 0x06539E move.l $a8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x18u);                                   /* 0x0653A2 move.l $18(a4), d1 */
    r->d[0] -= r->d[1];                                              /* 0x0653A6 sub.l d1, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                     /* 0x0653A8 asr.l #$6, d0 */
    r->d[1] += r->d[0];                                              /* 0x0653AA add.l d0, d1 */
    wr32(m, a4 + 0x18u, r->d[1]);                                    /* 0x0653AC move.l d1, $18(a4) */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[1]);              /* 0x0653B0 add.l d1, $8(a4) */
    r->d[0] = rd32(m, a4 + 0xACu);                                   /* 0x0653B4 move.l $ac(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x1Cu);                                   /* 0x0653B8 move.l $1c(a4), d1 */
    r->d[0] -= r->d[1];                                              /* 0x0653BC sub.l d1, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                     /* 0x0653BE asr.l #$6, d0 */
    r->d[1] += r->d[0];                                              /* 0x0653C0 add.l d0, d1 */
    wr32(m, a4 + 0x1Cu, r->d[1]);                                    /* 0x0653C2 move.l d1, $1c(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);              /* 0x0653C6 add.l d1, $c(a4) */
    goto L6554C;                                                     /* 0x0653CA bra.w */

L653CE:
    if (rd16(m, a4 + 0x46u) == 0x001Au) {                            /* 0x0653CE cmpi.w #$1a,$46(a4) ; 0x0653D4 bne */
        wr16(m, a4 + 0x46u, 0x00DAu);                                /* 0x0653D6 move.w #$da, $46(a4) */
    }
    r->d[0] = rd32(m, a5 - 0x7F0Au);                                 /* 0x0653DC move.l -$7f0a(a5), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x02u));                /* 0x0653E0 move.w $2(a4), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x1Fu)); /* 0x0653E4 andi.w #$1f */
    {   /* 0x0653E8 rol.l d1, d0 */
        unsigned n = (unsigned)((uint16_t)r->d[1] & 63u);
        r->d[0] = n ? ((r->d[0] << n) | (r->d[0] >> (32u - n))) : r->d[0];
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint16_t)r->d[0] & 0x003Fu); /* 0x0653EA andi.b #$3f */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              (uint8_t)(((uint16_t)r->d[0] & 0x00FFu) - 0x1Fu);      /* 0x0653EE subi.b #$1f */
    wr8(m, a4 + 0x38u, (uint8_t)(rd8(m, a4 + 0x38u) + (uint8_t)r->d[0])); /* 0x0653F2 add.b d0, $38(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x38u);  /* 0x0653F6 move.b $38(a4), d0 */
    push_long(m, r, 0x00065400u);                                    /* 0x0653FA jsr $9e5e.l */
    w19_ang5e(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                     /* 0x065400 asr.l #$4, d0 */
    r->d[1] = r->d[0];                                               /* 0x065402 move.l d0, d1 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 1);                     /* 0x065404 asr.l #$1, d1 */
    r->d[0] += r->d[1];                                              /* 0x065406 add.l d1, d0 */
    wr32(m, a4 + 0x18u, r->d[0]);                                    /* 0x065408 move.l d0, $18(a4) */
    wr32(m, a4 + 0xB0u, r->d[0]);                                    /* 0x06540C move.l d0, $b0(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x38u);  /* 0x065410 move.b $38(a4), d0 */
    push_long(m, r, 0x0006541Au);                                    /* 0x065414 jsr $9e4e.l */
    w19_ang4e(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                     /* 0x06541A asr.l #$4, d0 */
    r->d[1] = r->d[0];                                               /* 0x06541C move.l d0, d1 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 1);                     /* 0x06541E asr.l #$1, d1 */
    r->d[0] += r->d[1];                                              /* 0x065420 add.l d1, d0 */
    wr32(m, a4 + 0x1Cu, r->d[0]);                                    /* 0x065422 move.l d0, $1c(a4) */
    wr32(m, a4 + 0xB4u, r->d[0]);                                    /* 0x065426 move.l d0, $b4(a4) */
    wr16(m, a4 + 0xB8u, 0x0400u);                                    /* 0x06542A move.w #$400, $b8(a4) */
    wr8(m, a4 + 0xA8u, 0x00u);                                       /* 0x065430 sf.b $a8(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x7F08u));              /* 0x065434 move.w -$7f08(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 3u)); /* 0x065438 andi.w #$3 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 2u));  /* 0x06543C addq.w #$2 */
    wr16(m, a4 + 0xAAu, (uint16_t)r->d[0]);                          /* 0x06543E move.w d0, $aa(a4) */
    wr16(m, a4 + 0xA0u, 0x005Au);                                    /* 0x065442 move.w #$5a, $a0(a4) */
    wr32(m, a4 + 0x04u, 0x00065450u);                                /* 0x065448 move.l #$65450, $4(a4) */

L65450:
    w = (uint16_t)(rd16(m, a4 + 0xA0u) - 1u);                        /* 0x065450 subq.w #$1, $a0(a4) */
    wr16(m, a4 + 0xA0u, w);
    if ((w & 0x8000u) != 0u) {                                       /* 0x065454 bmi.w */
        goto L6536A;
    }
    r->d[7] = set_word(r->d[7], rd16(m, a4 + 0x6Au));                /* 0x065458 move.w $6a(a4), d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] << 2)); /* 0x06545C lsl.w #$2, d7 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                  /* 0x06545E move.w d7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 1)); /* 0x065460 lsr.w #$1, d0 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + (uint16_t)r->d[0])); /* 0x065462 add.w d0, d7 */
    if ((int16_t)(uint16_t)r->d[7] > 0x0480) {                       /* 0x065464 cmpi.w #$480 ; ble */
        r->d[7] = set_word(r->d[7], 0x0480u);                        /* 0x06546A move.w #$480, d7 */
    }
    if ((int16_t)(uint16_t)r->d[7] < 0x0300) {                       /* 0x06546E cmpi.w #$300 ; bge */
        r->d[7] = set_word(r->d[7], 0x0300u);                        /* 0x065474 move.w #$300, d7 */
    }
    wr16(m, a4 + 0xB8u, (uint16_t)r->d[7]);                          /* 0x065478 move.w d7, $b8(a4) */
    if ((rd8(m, a4 + 0xA8u) & 0x80u) != 0u) {                        /* 0x06547C tst.b $a8(a4) ; bmi */
        goto L654D4;
    }
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x26u));                /* 0x065482 move.w $26(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00A0u)); /* 0x065486 addi.w #$a0 */
    if ((uint16_t)r->d[0] > 0x0140u) {                               /* 0x06548A cmpi.w #$140 ; bhi */
        goto L654D4;
    }
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x24u));                /* 0x065490 move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0070u)); /* 0x065494 addi.w #$70 */
    if ((uint16_t)r->d[0] > 0x00E0u) {                               /* 0x065498 cmpi.w #$e0 ; bhi */
        goto L654D4;
    }
    w = (uint16_t)(rd16(m, a4 + 0xAAu) - 1u);                        /* 0x06549E subq.w #$1, $aa(a4) */
    wr16(m, a4 + 0xAAu, w);
    if ((w & 0x8000u) == 0u) {                                       /* 0x0654A2 bpl */
        goto L654D4;
    }
    wr8(m, a4 + 0xA8u, 0xFFu);                                       /* 0x0654A4 st.b $a8(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x02u));                /* 0x0654A8 move.w $2(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 7u)); /* 0x0654AC andi.w #$7 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x5CF0u));              /* 0x0654B0 move.w -$5cf0(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 1)); /* 0x0654B4 lsr.w #$1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 2u));  /* 0x0654B6 addq.w #$2 */
    if ((uint16_t)r->d[0] >= (uint16_t)r->d[1]) {                    /* 0x0654B8 cmp.w d1,d0 ; bcc */
        goto L654D4;
    }
    r->d[0] = rd32(m, a4 + 0x08u);                                   /* 0x0654BC move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                   /* 0x0654C0 move.l $c(a4), d1 */
    r->d[4] = 0x00010000u;                                           /* 0x0654C4 move.l #$10000, d4 */
    r->a[0] = a4 + 0x08u;                                            /* 0x0654CA lea.l $8(a4), a0 */
    push_long(m, r, 0x000654D4u);                                    /* 0x0654CE jsr $3c6b8.l */
    if (Gl_03C6B8(m, r) < 0) return -1;

L654D4:
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x68u);  /* 0x0654D4 move.b $68(a4), d2 */
    r->d[1] = set_word(r->d[1], 0x0180u);                            /* 0x0654D8 move.w #$180, d1 */
    push_long(m, r, 0x000654E2u);                                    /* 0x0654DC jsr $3a9ae.l */
    if (Gl_03A9AE(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x60u));                /* 0x0654E2 move.w $60(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 3u));  /* 0x0654E6 andi.w #$3 */
    if ((uint16_t)r->d[0] != 0u) {                                   /* 0x0654EA bne.b */
        goto L6551C;
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x38u);  /* 0x0654EC move.b $38(a4), d0 */
    push_long(m, r, 0x000654F6u);                                    /* 0x0654F0 jsr $9e5e.l */
    w19_ang5e(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] *
                         (int32_t)(int16_t)rd16(m, a4 + 0xB8u));       /* 0x0654F6 muls.w $b8(a4) */
    r->d[0] = r->d[0] << 2;                                          /* 0x0654FA asl.l #$2 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x0654FC swap */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];          /* 0x0654FE ext.l */
    wr32(m, a4 + 0xB0u, r->d[0]);                                    /* 0x065500 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x38u);  /* 0x065504 move.b $38(a4), d0 */
    push_long(m, r, 0x0006550Eu);                                    /* 0x065508 jsr $9e4e.l */
    w19_ang4e(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] *
                         (int32_t)(int16_t)rd16(m, a4 + 0xB8u));       /* 0x06550E muls.w $b8(a4) */
    r->d[0] = r->d[0] << 2;                                          /* 0x065512 asl.l #$2 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x065514 swap */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];          /* 0x065516 ext.l */
    wr32(m, a4 + 0xB4u, r->d[0]);                                    /* 0x065518 */

L6551C:
    r->d[0] = rd32(m, a4 + 0xB0u);                                   /* 0x06551C move.l $b0(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x18u);                                   /* 0x065520 move.l $18(a4), d1 */
    r->d[0] -= r->d[1];                                              /* 0x065524 sub.l d1, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                     /* 0x065526 asr.l #$4 */
    r->d[1] += r->d[0];                                              /* 0x065528 add.l d0, d1 */
    wr32(m, a4 + 0x18u, r->d[1]);                                    /* 0x06552A */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[1]);              /* 0x06552E */
    r->d[0] = rd32(m, a4 + 0xB4u);                                   /* 0x065532 */
    r->d[1] = rd32(m, a4 + 0x1Cu);                                   /* 0x065536 */
    r->d[0] -= r->d[1];                                              /* 0x06553A sub.l d1, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                     /* 0x06553C asr.l #$4 */
    r->d[1] += r->d[0];                                              /* 0x06553E add.l d0, d1 */
    wr32(m, a4 + 0x1Cu, r->d[1]);                                    /* 0x065540 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);              /* 0x065544 */
    /* 0x065548 bra.w $6554c */

L6554C:
    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u));       /* 0x06554C addq.w #$1, $60(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x60u));                /* 0x065550 move.w $60(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 3u));  /* 0x065554 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) {                                   /* 0x065558 bne.b */
        goto L6558C;
    }
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x60u));                /* 0x06555A move.w $60(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x1Fu)); /* 0x06555E andi.w #$1f */
    if ((uint16_t)r->d[0] != 0u) {                                   /* 0x065562 bne.b */
        goto L6556E;
    }
    push_long(m, r, 0x0006556Au);                                    /* 0x065564 jsr $3a8ea.l */
    w19_3a8ea(m, r);
    wr32(m, a4 + 0x64u, r->a[1]);                                    /* 0x06556A move.l a1, $64(a4) */

L6556E:
    r->d[0] = rd32(m, a4 + 0x08u);                                   /* 0x06556E movem.l $8(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    {                                                                /* 0x065574 movem.l ([$64,a4],$8), d2-d3 */
        uint32_t p = rd32(m, a4 + 0x64u) + 8u;
        r->d[2] = rd32(m, p);
        r->d[3] = rd32(m, p + 4u);
    }
    push_long(m, r, 0x00065584u);                                    /* 0x06557E jsr $a6c2.l */
    if (Gl_00A6C2(m, r) < 0) return -1;
    wr8(m, a4 + 0x68u, (uint8_t)r->d[0]);                            /* 0x065584 move.b d0, $68(a4) */
    wr16(m, a4 + 0x6Au, (uint16_t)r->d[1]);                          /* 0x065588 move.w d1, $6a(a4) */

L6558C:
    push_long(m, r, 0x00065592u);                                    /* 0x06558C jsr $25632.l */
    if (Gl_025632(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                  /* 0x065592 move.w d1, d0 */
    if ((uint16_t)r->d[1] != 0u) {                                   /* 0x065594 beq.b */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x3FFFu)); /* 0x065596 andi.w #$3fff */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]);     /* 0x06559A sub.w d0, $36(a4) */
        wr16(m, a4 + 0x36u, w);
        if ((w & 0x8000u) != 0u) {                                   /* 0x06559E bmi.w */
            goto L655FE;
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {                     /* 0x0655A2 tst.w $3a(a4) ; 0x0655A6 bpl */
            goto L655AE;
        }
        wr16(m, a4 + 0x3Au, 0x0001u);                                /* 0x0655A8 move.w #$1, $3a(a4) */
    }

L655AE:
    r->d[5] = 0x00000000u;                                           /* 0x0655AE moveq #$0, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x38u);  /* 0x0655B0 move.b $38(a4), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((((uint16_t)r->d[5]) + 8u) & 0x00FFu)); /* 0x0655B4 addq.b #8 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |
              (uint8_t)(((uint16_t)r->d[5] & 0x00FFu) >> 4);          /* 0x0655B6 lsr.b #$4 */
    r->a[0] = 0x000C3ECEu;                                           /* 0x0655B8 lea.l $c3ece.l, a0 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));                /* 0x0655BE move.w $46(a4), d3 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x3Au));                /* 0x0655C2 move.w $3a(a4), d0 */
    if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {                          /* 0x0655C6 bmi.b */
        goto L655D2;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u)); /* 0x0655C8 subq.w #$1, d0 */
    wr16(m, a4 + 0x3Au, (uint16_t)r->d[0]);                          /* 0x0655CA move.w d0, $3a(a4) */
    if ((uint16_t)r->d[0] == 0xFFFFu) {                              /* 0x0655CE bmi.b */
        goto L655D2;
    }
    r->d[3] = 0x00000002u;                                           /* 0x0655D0 moveq #$2, d3 */

L655D2:
    r->d[0] = rd32(m, a4 + 0x08u);                                   /* 0x0655D2 movem.l $8(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    push_long(m, r, 0x000655DEu);                                    /* 0x0655D8 jsr $2da84.l */
    if (Gl_02DA84(m, r) < 0) return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                          /* 0x0655DE movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0080u)); /* 0x0655E4 addi.w #$80, d0 */
    if ((uint16_t)r->d[0] > 0x0100u) {                               /* 0x0655E8 cmpi.w #$100 ; 0x0655EC bhi.w */
        goto L6561C;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x00B0u)); /* 0x0655F0 addi.w #$b0, d1 */
    if ((uint16_t)r->d[1] > 0x0160u) {                               /* 0x0655F4 cmpi.w #$160 ; 0x0655F8 bhi.w */
        goto L6561C;
    }
    r->a[7] += 4u;                                                   /* 0x0655FC rts */
    return 0;

L655FE:
    r->d[0] = 0x00000300u;                                           /* 0x0655FE move.l #$300, d0 */
    push_long(m, r, 0x0006560Au);                                    /* 0x065604 jsr $1f24.l */
    if (Gl_001F24(m, r) < 0) return -1;
    push_long(m, r, 0x00065610u);                                    /* 0x06560A jsr $27cae.l */
    if (Gl_027CAE(m, r) < 0) return -1;
    wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 1u));   /* 0x065610 addq.w #$1, -$4732(a5) */
    r->d[4] = 0x00000000u;                                           /* 0x065614 moveq #$0, d4 */
    push_long(m, r, 0x0006561Cu);                                    /* 0x065616 jmp $3afba.l */
    return -1;                                                       /* 0x03AFBA not translated */

L6561C:
    wr16(m, a4, 0u);                                                 /* 0x06561C clr.w (a4) */
    r->a[7] += 4u;                                                   /* 0x06561E rts */
    return 0;
}
