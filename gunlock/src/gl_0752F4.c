/* ROM 0x0752F4: initialize and step enemy object type 0x0752F4 (variants via A4+0x43). */
#include "gl_auto.h"

static uint32_t ror32(uint32_t v, unsigned n)
{
    n &= 31u;
    if (n == 0u)
        return v;
    return (v >> n) | (v << (32u - n));
}

static uint32_t divs_w(uint32_t d0, uint16_t d2)
{
    int32_t q, rem;

    if (d2 == 0u)
        return d0;
    q = (int32_t)d0 / (int32_t)(int16_t)d2;
    rem = (int32_t)d0 % (int32_t)(int16_t)d2;
    if (q < -32768 || q > 32767)
        return d0;
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)q;
}

/* ROM 0x047DEA: initialize animation slot A3 from tables 0x047ECC (d1) and 0x047EEC (d0). */
static int sGl_047DEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint32_t a0;

    wr16(m, a3, 0xFFFFu);                           /* 0x047DEA move.w #$ffff,(a3) */
    wr32(m, a3 + 0x0Cu, rd32(m, 0x00047ECCu + (uint32_t)(int32_t)(int16_t)d1 * 4u)); /* 0x047DEE */
    a0 = rd32(m, 0x00047EECu + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x047DF6 */
    wr32(m, a3 + 0x08u, rd32(m, a0));               /* 0x047DFC move.l (a0)+,$8(a3) */
    wr16(m, a3 + 0x02u, rd16(m, a0 + 4u));          /* 0x047E00 move.w (a0)+,$2(a3) */
    a0 += 6u;
    wr32(m, a3 + 0x04u, a0);                        /* 0x047E04 move.l a0,$4(a3) */
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x047E08 rts */
    return 0;
}

/* ROM 0x076330: update visibility, lock-on damage, sprite projection, and collision. */
static int sGl_076330_tail(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint16_t w;

    w = (uint16_t)(rd16(m, a4 + 0x60u) + 1u);       /* 0x076330 addq.w #1,$60(a4) */
    wr16(m, a4 + 0x60u, w);
    r->d[0] = set_word(r->d[0], (uint16_t)(w & 3u)); /* 0x076334..0x076338 */
    if ((w & 3u) != 0u) {                           /* 0x07633C beq.b $76344 */
        push_long(m, r, 0x00076344u);               /* 0x07633E jsr $28c52.l */
        if (Gl_028C52(m, r) < 0)
            return -1;
    }

    push_long(m, r, 0x0007634Au);                   /* 0x076344 jsr $30798.l */
    if (Gl_030798(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {                  /* 0x07634A beq.b $7636a */
        /* 0x07634C (no capture reaches it yet, not counted) */
        return -1;
    }

    wr8(m, a4 + 0x3Au, 0u);                         /* 0x07636A sf.b $3a(a4) */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u)); /* 0x07636E move.w $46(a4),d3 */
    r->d[0] = rd32(m, a4 + 0x08u);                  /* 0x076372 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[5] = set_word(r->d[5], (uint16_t)(rd16(m, a4 + 0x64u) & 0x000Fu)); /* 0x076378..0x07637C */
    r->a[0] = 0x000C2842u;                          /* 0x076380 lea.l $c2842.l,a0 */
    push_long(m, r, 0x0007638Cu);                   /* 0x076386 jsr $29bd8.l */
    if (Gl_029BD8(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);         /* 0x07638C movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);         /* 0x076392 move.w d4,$44(a4) */

    r->d[0] = rd32(m, a4 + 0x08u);                  /* 0x076396 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[5] = set_word(r->d[5], (uint16_t)(rd16(m, a4 + 0x64u) & 0x000Fu)); /* 0x07639C..0x0763A0 */
    r->a[0] = 0x000C2842u;                          /* 0x0763A4 lea.l $c2842.l,a0 */
    push_long(m, r, 0x000763B0u);                   /* 0x0763AA jsr $2c0de.l */
    if (Gl_02C0DE(m, r) < 0)
        return -1;

    if (rd32(m, a4 + 0x04u) != 0x000758BAu) {       /* 0x0763B0 cmpi.l #$758ba,$4(a4) ; beq.b $763ea */
        uint16_t x = rd16(m, a4 + 0x24u);           /* 0x0763BA movem.w $24(a4),d0-d1 */
        uint16_t y = rd16(m, a4 + 0x26u);
        uint16_t tx = (uint16_t)(x + 0x00C8u);      /* 0x0763C0 addi.w #$c8,d0 */

        r->d[0] = (uint32_t)(int32_t)(int16_t)tx;
        r->d[1] = (uint32_t)(int32_t)(int16_t)y;
        if (tx > 0x0190u) {                         /* 0x0763C4 cmpi.w #$190,d0 ; bhi.w $76588 */
            /* 0x076588 (no capture reaches it yet, not counted) */
            return -1;
        }
        if (rd8(m, a4 + 0x43u) < 0xFEu) {           /* 0x0763CC cmpi.b #$fe,$43(a4) ; bcc.b $763e2 */
            uint16_t ty = (uint16_t)(y + 0x00F8u);  /* 0x0763D4 addi.w #$f8,d1 */
            r->d[1] = set_word(r->d[1], ty);
            if (ty > 0x01F0u) {                     /* 0x0763D8 cmpi.w #$1f0,d1 ; bhi.w $76588 */
                /* 0x076588 (no capture reaches it yet, not counted) */
                return -1;
            }
        } else {
            /* 0x0763E2 (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    if (rd8(m, a4 + 0x70u) != 0u) {                 /* 0x0763EA tst.b $70(a4) ; beq.b $7640c */
        /* 0x0763F0 (no capture reaches it yet, not counted) */
        return -1;
    }

    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x44u)); /* 0x07640C move.w $44(a4),d4 */
    r->d[2] = set_word(r->d[2], 3u);                /* 0x076410 move.w #3,d2 */
    push_long(m, r, 0x0007641Au);                   /* 0x076414 jsr $3058a.l */
    if (Gl_03058A(m, r) < 0)
        return -1;

    if ((int8_t)rd8(m, a4 + 0x43u) >= 0) {          /* 0x07641A tst.b $43(a4) ; bmi.b $76428 */
        /* 0x076420 (no capture reaches it yet, not counted) */
        return -1;
    }

    {
        uint16_t sh = (uint16_t)(rd16(m, a4 + 2u) & 0x1Fu); /* 0x076428..0x076430 */
        uint32_t d0 = ror32(rd32(m, a5 - 0x7F0Au), sh); /* 0x076434 ror.l d1,d0 */
        r->d[1] = set_word(r->d[1], sh);
        r->d[0] = d0;
        wr32(m, a4 + 0x78u, d0);                    /* 0x076436 move.l d0,$78(a4) */
    }
    r->a[7] += 4u;                                  /* 0x07643A rts */
    return 0;
}

int Gl_0752F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    int8_t b43;

    if (rd8(m, a4 + 0x41u) != 0u) {                 /* 0x0752F4 tst.b $41(a4) ; bne.w $76822 */
        /* 0x076822 (no capture reaches it yet, not counted) */
        return -1;
    }

    {
        uint16_t sh = (uint16_t)(rd16(m, a4 + 2u) & 0x1Fu); /* 0x0752FC..0x075304 */
        uint32_t d0 = ror32(rd32(m, a5 - 0x7F0Au), sh); /* 0x075308 ror.l d1,d0 */
        r->d[1] = set_word(r->d[1], sh);
        r->d[0] = d0;
        wr32(m, a4 + 0x78u, d0);                    /* 0x07530A move.l d0,$78(a4) */
    }

    r->d[0] = 0u;                                   /* 0x07530E moveq #0,d0 */
    r->d[1] = 6u;                                   /* 0x075310 moveq #6,d1 */
    r->a[3] = a4 + 0xE0u;                           /* 0x075312 lea.l $e0(a4),a3 */
    push_long(m, r, 0x0007531Cu);                   /* 0x075316 jsr $47dea.l */
    sGl_047DEA(m, r);

    if (rd8(m, a4 + 0x40u) != 0u) {                 /* 0x07531E..0x075324 */
        /* 0x075324 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->d[0] = 0x22u;                                /* 0x07531C moveq #$22,d0 */
    wr16(m, a4 + 0x46u, 0x0022u);                   /* 0x075326 move.w d0,$46(a4) */
    push_long(m, r, 0x00075330u);                   /* 0x07532A jsr $28c52.l */
    if (Gl_028C52(m, r) < 0)
        return -1;

    wr16(m, a4 + 0x36u, 0x002Bu);                   /* 0x075330 move.w #$2b,$36(a4) */
    wr32(m, a4 + 0x28u, 0x00000D00u);               /* 0x075336 move.l #$d00,$28(a4) */
    wr32(m, a4 + 0x2Cu, 0x00000C00u);               /* 0x07533E move.l #$c00,$2c(a4) */
    wr32(m, a4 + 0x6Cu, 0u);                        /* 0x075346 clr.l $6c(a4) */
    wr8(m, a4 + 0x70u, 0u);                         /* 0x07534A sf.b $70(a4) */

    b43 = (int8_t)rd8(m, a4 + 0x43u);
    if (b43 >= 0) {                                 /* 0x07534E..0x075374 */
        /* 0x07577C / 0x075880 / 0x0758FC / 0x07569C (no capture reaches it yet, not counted) */
        return -1;
    }

    if ((uint8_t)b43 == 0xFDu || (uint8_t)b43 == 0xFCu) { /* 0x075378..0x075388 */
        uint32_t d0;

        wr32(m, a4 + 0x10u, 0u);                    /* 0x0754B6 clr.l $10(a4) */
        wr32(m, a4 + 0x08u, 0x00008000u);           /* 0x0754BA move.l #$8000,$8(a4) */
        wr32(m, a4 + 0x18u, 0u);                    /* 0x0754C2 clr.l $18(a4) */
        wr32(m, a4 + 0xA4u, 0xFFFFFFF0u);           /* 0x0754C6 move.l #$fffffff0,$a4(a4) */
        wr32(m, a4 + 0x1Cu, 0u);                    /* 0x0754CE clr.l $1c(a4) */
        wr32(m, a4 + 0x20u, 0x00000800u);           /* 0x0754D2 move.l #$800,$20(a4) */
        wr32(m, a4 + 0x64u, 0xFFFE8000u);           /* 0x0754DA move.l #$fffe8000,$64(a4) */
        wr32(m, a4 + 0x68u, 0u);                    /* 0x0754E2 clr.l $68(a4) */
        wr32(m, a4 + 0x84u, 0x00000F00u);           /* 0x0754E6 move.l #$f00,$84(a4) */
        if ((uint8_t)b43 != 0xFDu) {                /* 0x0754EE cmpi.b #$fd,$43(a4) ; beq.b $75506 */
            wr32(m, a4 + 0x08u, 0u - rd32(m, a4 + 0x08u)); /* 0x0754F6 neg.l $8(a4) */
            wr32(m, a4 + 0xA4u, 0u - rd32(m, a4 + 0xA4u)); /* 0x0754FA neg.l $a4(a4) */
            wr32(m, a4 + 0x64u, 0x00028000u);       /* 0x0754FE move.l #$28000,$64(a4) */
        }
        d0 = rd32(m, a5 - 0x2968u);                 /* 0x075506 move.l -$2968(a5),d0 */
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0); /* 0x07550A add.l d0,$8(a4) */
        wr16(m, a4 + 0xA0u, 0x003Cu);               /* 0x07550E move.w #$3c,$a0(a4) */
        wr32(m, a4 + 0x04u, 0x0007551Cu);           /* 0x075514 move.l #$7551c,$4(a4) */

        wr16(m, a4 + 0xA0u, 0x003Bu);               /* 0x07551C subq.w #1,$a0(a4) */
        d0 = rd32(m, a4 + 0x84u) + rd32(m, a5 - 0x294Cu); /* 0x075522..0x075526 */
        wr32(m, a4 + 0x1Cu, d0);                    /* 0x07552A move.l d0,$1c(a4) */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0); /* 0x07552E add.l d0,$c(a4) */
        d0 = rd32(m, a4 + 0x18u) + rd32(m, a4 + 0xA4u); /* 0x075532..0x075536 */
        wr32(m, a4 + 0x18u, d0);                    /* 0x07553A move.l d0,$18(a4) */
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0); /* 0x07553E add.l d0,$8(a4) */
        d0 = rd32(m, a4 + 0x20u) - 0x10u;           /* 0x075542..0x075546 */
        r->d[0] = d0;
        wr32(m, a4 + 0x20u, d0);                    /* 0x07554C move.l d0,$20(a4) */
        wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + d0); /* 0x075550 add.l d0,$10(a4) */
        return sGl_076330_tail(m, r);               /* 0x075554 bra.w $76330 */
    }

    /* 0x07538C: b43 == -2 (0xFE) or -1 (0xFF) */
    {
        uint16_t cnt = (uint16_t)((uint16_t)rd8(m, a4 + 0x42u) << 2); /* 0x07538C..0x075394 */
        uint32_t d0;
        uint16_t d1;

        wr16(m, a4 + 0xA0u, cnt);                   /* 0x075396 move.w d0,$a0(a4) */
        wr32(m, a4 + 0x18u, 0u);                    /* 0x07539A clr.l $18(a4) */
        wr32(m, a4 + 0x1Cu, 0u);                    /* 0x07539E clr.l $1c(a4) */
        wr32(m, a4 + 0x20u, 0u);                    /* 0x0753A2 clr.l $20(a4) */
        wr32(m, a4 + 0x64u, 0x00008000u);           /* 0x0753A6 move.l #$8000,$64(a4) */
        wr32(m, a4 + 0x68u, 0u);                    /* 0x0753AE clr.l $68(a4) */
        wr8(m, a4 + 0xA2u, 0u);                     /* 0x0753B2 sf.b $a2(a4) */
        wr32(m, a4 + 0x04u, 0x000753BEu);           /* 0x0753B6 move.l #$753be,$4(a4) */

        cnt = (uint16_t)(cnt - 1u);                 /* 0x0753BE subq.w #1,$a0(a4) */
        wr16(m, a4 + 0xA0u, cnt);
        if ((int16_t)cnt < 0) {                     /* 0x0753C2 bmi.b $75406 */
            /* 0x075406 (no capture reaches it yet, not counted) */
            return -1;
        }
        d0 = 0x00000C00u + rd32(m, a5 - 0x294Cu);   /* 0x0753C4..0x0753CA */
        wr32(m, a4 + 0x1Cu, d0);                    /* 0x0753CE move.l d0,$1c(a4) */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0); /* 0x0753D2 add.l d0,$c(a4) */
        d0 = 0u - rd32(m, a5 - 0x2950u);            /* 0x0753D6..0x0753DA */
        wr32(m, a4 + 0x20u, d0);                    /* 0x0753DC move.l d0,$20(a4) */
        wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + d0); /* 0x0753E0 add.l d0,$10(a4) */
        /* 0x0753E4 a2(a4) was just cleared to 0 */
        d1 = (uint16_t)(rd16(m, a4 + 0x11u) + 0x0100u); /* 0x0753EC..0x0753F0 */
        r->d[1] = set_word(r->d[1], d1);
        d0 = divs_w(rd32(m, a4 + 0x0Cu), d1);       /* 0x0753F4..0x0753F8 */
        r->d[0] = d0;
        if ((int16_t)d0 < 0x00B8) {                 /* 0x0753FA cmpi.w #$b8,d0 ; bge.b $75404 */
            wr8(m, a4 + 0xA2u, 0xFFu);              /* 0x075400 st.b $a2(a4) */
        }
        r->a[7] += 4u;                              /* 0x075404 rts */
        return 0;
    }
}
