/* ROM 0x054D40: initialize and tick hovering articulated enemy/turret with trailing head at A4+0x84 */
#include "gl_auto.h"

int Gl_054D40(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t b;
    int32_t z;

    wr32(m, a4 + 0x04u, 0x00054D6Eu);              /* 0x054D40 move.l #$54d6e,$4(a4) */
    b = (uint8_t)((int8_t)rd8(m, a5 - 0x7F0Au) >> 3); /* 0x054D48..0x054D4C asr.b #$3,d0 */
    b = (uint8_t)(b + 0xC0u);                      /* 0x054D4E addi.b #$c0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    wr8(m, a4 + 0x62u, b);                         /* 0x054D52 move.b d0,$62(a4) */

    wr16(m, a4 + 0x68u, 0u);                       /* 0x054D56 clr.w $68(a4) */
    b = (uint8_t)((int8_t)rd8(m, a5 - 0x7F09u) >> 4); /* 0x054D5A..0x054D5E asr.b #$4,d0 */
    b = (uint8_t)(b + 0xC0u);                      /* 0x054D60 addi.b #$c0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    wr8(m, a4 + 0x68u, b);                         /* 0x054D64 move.b d0,$68(a4) */
    wr16(m, a4 + 0x60u, 0x000Eu);                  /* 0x054D68 move.w #$e,$60(a4) */

    /* 0x054D6E: $60(a4) was just set to 0xE, so subq.w #1 leaves 0xD >= 0 */
    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) - 1u)); /* 0x054D6E subq.w #$1,$60(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x68u); /* 0x054D74 move.b $68(a4),d0 */
    r->d[1] = set_word(r->d[1], 0x0100u);          /* 0x054D78 move.w #$100,d1 */
    push_long(m, r, 0x00054D82u);                  /* 0x054D7C jsr $4b638.l */
    Gl_04B638(m, r);
    wr32(m, a4 + 0x74u, r->d[0]);                  /* 0x054D82 movem.l d0-d1,$74(a4) */
    wr32(m, a4 + 0x78u, r->d[1]);

    /* 0x054DA6 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x68u)); /* 0x054DA6 move.w $68(a4),d0 */
    r->d[1] = set_word(r->d[1], 0x0030u);          /* 0x054DAA move.w #$30,d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x62u); /* 0x054DAE move.b $62(a4),d2 */
    push_long(m, r, 0x00054DB8u);                  /* 0x054DB2 jsr $3a982.l */
    Gl_03A982(m, r);
    wr16(m, a4 + 0x68u, (uint16_t)r->d[0]);        /* 0x054DB8 move.w d0,$68(a4) */

    r->d[0] = rd32(m, a4 + 0x74u);                 /* 0x054DBC movem.l $74(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x78u);
    r->d[0] -= rd32(m, a4 + 0x18u);                /* 0x054DC2 sub.l $18(a4),d0 */
    r->d[1] -= rd32(m, a4 + 0x1Cu);                /* 0x054DC6 sub.l $1c(a4),d1 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);   /* 0x054DCA asr.l #$6,d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 6);   /* 0x054DCC asr.l #$6,d1 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]); /* 0x054DCE add.l d0,$18(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[1]); /* 0x054DD2 add.l d1,$1c(a4) */

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x38u)); /* 0x054DD6 move.w $38(a4),d0 */
    r->d[1] = set_word(r->d[1], 0x01C0u);          /* 0x054DDA move.w #$1c0,d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | 0xC0u;     /* 0x054DDE move.b #$c0,d2 */
    push_long(m, r, 0x00054DE8u);                  /* 0x054DE2 jsr $3a982.l */
    Gl_03A982(m, r);
    wr16(m, a4 + 0x38u, (uint16_t)r->d[0]);        /* 0x054DE8 move.w d0,$38(a4) */

    r->d[0] = rd32(m, a4 + 0x18u);                 /* 0x054DEC movem.l $18(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    r->d[2] = rd32(m, a4 + 0x20u);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]); /* 0x054DF2 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]); /* 0x054DF6 */
    z = (int32_t)(rd32(m, a4 + 0x10u) + r->d[2]);  /* 0x054DFA add.l d2,$10(a4) */
    wr32(m, a4 + 0x10u, (uint32_t)z);
    if (z < 0) {                                   /* 0x054DFE bpl $54e08 */
        wr32(m, a4 + 0x10u, 0u);                   /* 0x054E00 clr.l $10(a4) */
        wr32(m, a4 + 0x20u, 0u);                   /* 0x054E04 clr.l $20(a4) */
    }

    wr32(m, a4 + 0x8Cu, rd32(m, a4 + 0x10u));      /* 0x054E08 move.l $10(a4),$8c(a4) */
    r->d[0] = 0u;                                  /* 0x054E0E moveq #$0,d0 */
    r->d[1] = 0u;                                  /* 0x054E10 moveq #$0,d1 */
    r->d[2] = rd32(m, a4 + 0x84u) - rd32(m, a4 + 0x08u); /* 0x054E12..0x054E16 */
    r->d[3] = rd32(m, a4 + 0x88u) - rd32(m, a4 + 0x0Cu); /* 0x054E1A..0x054E1E */
    push_long(m, r, 0x00054E28u);                  /* 0x054E22 jsr $a6ea.l */
    Gl_00A6EA(m, r);

    if ((uint16_t)r->d[1] <= 0x0100u) {            /* 0x054E28 cmpi.w #$100,d1 ; bls $54e6a */
        wr32(m, a4 + 0x84u, rd32(m, a4 + 0x08u));  /* 0x054E6A */
        wr32(m, a4 + 0x88u, rd32(m, a4 + 0x0Cu));  /* 0x054E70 */
    } else if ((uint16_t)r->d[1] >= 0x0500u) {     /* 0x054E2E cmpi.w #$500,d1 ; bcc $54e50 */
        r->d[1] = set_word(r->d[1], 0x0400u);      /* 0x054E50 move.w #$400,d1 */
        push_long(m, r, 0x00054E5Au);              /* 0x054E54 jsr $4b638.l */
        Gl_04B638(m, r);
        r->d[0] += rd32(m, a4 + 0x08u);            /* 0x054E5A add.l $8(a4),d0 */
        r->d[1] += rd32(m, a4 + 0x0Cu);            /* 0x054E5E add.l $c(a4),d1 */
        wr32(m, a4 + 0x84u, r->d[0]);              /* 0x054E62 movem.l d0-d1,$84(a4) */
        wr32(m, a4 + 0x88u, r->d[1]);
    } else {
        uint16_t w1 = (uint16_t)((uint16_t)r->d[1] >> 2); /* 0x054E34 lsr.w #$2,d1 */
        if (w1 < 0x0080u) {                        /* 0x054E36 cmpi.w #$80,d1 ; bcc $54e40 */
            w1 = 0x0080u;                          /* 0x054E3C move.w #$80,d1 */
        }
        r->d[1] = set_word(r->d[1], w1);
        push_long(m, r, 0x00054E46u);              /* 0x054E40 jsr $4b638.l */
        Gl_04B638(m, r);
        wr32(m, a4 + 0x84u, rd32(m, a4 + 0x84u) - r->d[0]); /* 0x054E46 */
        wr32(m, a4 + 0x88u, rd32(m, a4 + 0x88u) - r->d[1]); /* 0x054E4A */
    }

    if (rd32(m, a4 + 0x10u) == 0u) {               /* 0x054E76 tst.l $10(a4) ; bne $54ea4 */
        push_long(m, r, 0x00054E82u);              /* 0x054E7C jsr $25632.l */
        Gl_025632(m, r);
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x054E82 move.w d1,d0 */
        if ((uint16_t)r->d[0] != 0u) {             /* 0x054E84 beq $54ea4 */
            uint16_t dmg = (uint16_t)(r->d[0] & 0x3FFFu); /* 0x054E86 andi.w #$3fff,d0 */
            uint16_t d2w = dmg;                    /* 0x054E8A move.w d0,d2 */
            int16_t hp;
            r->d[2] = set_word(r->d[2], d2w);
            dmg = (uint16_t)(dmg + dmg);           /* 0x054E8C add.w d0,d0 */
            dmg = (uint16_t)(dmg + d2w);           /* 0x054E8E add.w d2,d0 */
            r->d[0] = set_word(r->d[0], dmg);
            hp = (int16_t)(rd16(m, a4 + 0x36u) - dmg); /* 0x054E90 sub.w d0,$36(a4) */
            wr16(m, a4 + 0x36u, (uint16_t)hp);
            if (hp < 0) {                          /* 0x054E94 bmi.w $54f94 */
                return -1;                         /* 0x054F94 (no capture reaches it yet, not counted) */
            }
            if ((int16_t)rd16(m, a4 + 0x3Au) < 0) { /* 0x054E98..0x054E9C */
                wr16(m, a4 + 0x3Au, 1u);           /* 0x054E9E move.w #$1,$3a(a4) */
            }
        }
    }

    r->a[0] = a4 + 0x3Cu;                          /* 0x054EA4 jsr $307f4.l (lea $3c(a4),a0 + Gl_0307F8) */
    push_long(m, r, 0x00054EAAu);
    Gl_0307F8(m, r);
    if ((uint16_t)r->d[1] != 0u) {                 /* 0x054EAA beq.w $54ec8 */
        uint16_t dmg = (uint16_t)(r->d[1] & 0x3FFFu); /* 0x054EAE..0x054EB0 */
        int16_t hp;
        r->d[0] = set_word(r->d[0], dmg);
        hp = (int16_t)(rd16(m, a4 + 0x36u) - dmg); /* 0x054EB4 sub.w d0,$36(a4) */
        wr16(m, a4 + 0x36u, (uint16_t)hp);
        if (hp < 0) {                              /* 0x054EB8 bmi.w $54fac */
            return -1;                             /* 0x054FAC (no capture reaches it yet, not counted) */
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {    /* 0x054EBC..0x054EC0 */
            wr16(m, a4 + 0x3Au, 1u);               /* 0x054EC2 move.w #$1,$3a(a4) */
        }
    }

    /* 0x054EC8 */
    {
        uint16_t d3w = rd16(m, a4 + 0x46u);        /* 0x054EC8 move.w $46(a4),d3 */
        int16_t flash = (int16_t)rd16(m, a4 + 0x3Au); /* 0x054ECC tst.w $3a(a4) */
        if (flash >= 0) {                          /* 0x054ED0 bmi $54ee0 */
            flash = (int16_t)(flash - 1);          /* 0x054ED2 subq.w #$1,$3a(a4) */
            wr16(m, a4 + 0x3Au, (uint16_t)flash);
            if (flash >= 0) {                      /* 0x054ED6 bmi $54ee0 */
                d3w = (uint16_t)((d3w & 0x00C0u) + 2u); /* 0x054ED8..0x054EDC */
            }
        }
        r->d[3] = set_word(r->d[3], d3w);
    }

    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x054EE0 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[5] = (uint16_t)((uint8_t)(rd8(m, a4 + 0x38u) + 8u) >> 4); /* 0x054EE6..0x054EF0 */
    r->a[0] = 0x000C1078u;                         /* 0x054EF2 lea.l $c1078.l,a0 */
    if (r->d[2] == 0u) {                           /* 0x054EF8 tst.l d2 ; bne $54f04 */
        push_long(m, r, 0x00054F02u);              /* 0x054EFC jsr $2db44.l */
        Gl_02DB44(m, r);
    } else {
        push_long(m, r, 0x00054F0Au);              /* 0x054F04 jsr $29bd8.l */
        Gl_029BD8(m, r);
    }
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);        /* 0x054F0A movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);          /* 0x054F10 move.b d4,$44(a4) */

    r->d[0] = rd32(m, a4 + 0x84u);                 /* 0x054F14 movem.l $84(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x88u);
    r->d[2] = rd32(m, a4 + 0x8Cu);
    r->d[5] = (uint16_t)((uint8_t)(rd8(m, a4 + 0x80u) + 8u) >> 4); /* 0x054F1A..0x054F24 */
    r->a[0] = 0x000C10D8u;                         /* 0x054F26 lea.l $c10d8.l,a0 */
    if (r->d[2] == 0u) {                           /* 0x054F2C tst.l d2 ; bne $54f38 */
        push_long(m, r, 0x00054F36u);              /* 0x054F30 jsr $2db44.l */
        Gl_02DB44(m, r);
    } else {
        r->d[2] += 0x00000100u;                    /* 0x054F38 addi.l #$100,d2 */
        push_long(m, r, 0x00054F44u);              /* 0x054F3E jsr $29bd8.l */
        Gl_029BD8(m, r);
    }

    if (rd32(m, a4 + 0x10u) != 0u) {               /* 0x054F44 tst.l $10(a4) ; beq $54f4e */
        push_long(m, r, 0x00054F4Eu);              /* 0x054F4A jsr $551de(pc) */
        Gl_0551DE(m, r);
    }

    {
        int16_t sx = (int16_t)rd16(m, a4 + 0x24u); /* 0x054F4E movem.w $24(a4),d0-d1 (sign-extended) */
        int16_t sy = (int16_t)rd16(m, a4 + 0x26u);
        uint16_t ux, uy;
        r->d[0] = (uint32_t)(int32_t)sx;
        r->d[1] = (uint32_t)(int32_t)sy;
        ux = (uint16_t)((uint16_t)sx + 0x0120u);   /* 0x054F54 addi.w #$120,d0 */
        r->d[0] = set_word(r->d[0], ux);
        if (ux > 0x0240u) {                        /* 0x054F58 cmpi.w #$240,d0 ; bhi $54f68 */
            goto L_054F68;
        }
        uy = (uint16_t)((uint16_t)sy + 0x0110u);   /* 0x054F5E addi.w #$110,d1 */
        r->d[1] = set_word(r->d[1], uy);
        if (uy > 0x0220u) {                        /* 0x054F62 cmpi.w #$220,d1 ; bls $54f72 */
            goto L_054F68;
        }
    }

    if ((int16_t)rd16(m, a4 + 0x36u) < 0) {        /* 0x054F72 tst.w $36(a4) ; bmi $54f92 */
        r->a[7] += 4u;                             /* 0x054F92 rts */
        return 0;
    }
    if (rd32(m, a4 + 0x10u) == 0u) {               /* 0x054F78 tst.l $10(a4) ; bne $54f86 */
        return Gl_030738(m, r);                    /* 0x054F80 jmp $30738.l */
    }
    r->d[2] = 5u;                                  /* 0x054F86 moveq #$5,d2 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u); /* 0x054F88 move.b $44(a4),d4 */
    return Gl_03058A(m, r);                        /* 0x054F8C jmp $3058a.l */

L_054F68:
    r->a[0] = a4 + 0x3Cu;                          /* 0x054F68 jsr $30880.l (lea $3c(a4),a0 + Gl_030884) */
    push_long(m, r, 0x00054F6Eu);
    Gl_030884(m, r);
    wr16(m, a4, 0u);                               /* 0x054F6E clr.w (a4) */
    r->a[7] += 4u;                                 /* 0x054F70 rts */
    return 0;
}
