/* ROM 0x04B1C6: arm firing delay timer at $60(a4) and fall through into 0x04B1DE tracking/firing state. */
#include "gl_auto.h"

/* ROM 0x04B69A: snap angle D0.b to nearest 16-step sector if within 0x10 of D1.b. */
static void sGl_04B69A(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0 = (uint8_t)(r->d[0] + 4u);                               /* 0x04B69A addq.b #$4, d0 */
    uint8_t d1 = (uint8_t)r->d[1];

    (void)m;
    d0 &= 0xF8u;                                                        /* 0x04B69C andi.b #$f8, d0 */
    if ((d0 & 0x08u) != 0u) {                                           /* 0x04B6A0 bclr.b #$3, d0 ; 0x04B6A4 beq.b $4b6b8 */
        uint8_t d2;
        d0 &= (uint8_t)~0x08u;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
        d2 = (uint8_t)(d0 - d1);                                        /* 0x04B6A6..0x04B6A8 */
        if ((int8_t)d2 < 0)                                             /* 0x04B6AA bpl.b $4b6ae */
            d2 = (uint8_t)(0u - d2);                                    /* 0x04B6AC neg.b d2 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
        if (d2 <= 0x10u) {                                              /* 0x04B6AE..0x04B6B2 cmpi.b #$10, d2 ; bhi.b $4b6b8 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d1;                     /* 0x04B6B4 move.b d1, d0 */
            r->a[7] += 4u;                                              /* 0x04B6B6 rts */
            return;
        }
    } else {
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    }
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d0;                             /* 0x04B6B8 move.b d0, d1 */
    r->a[7] += 4u;                                                      /* 0x04B6BA rts */
}

int Gl_04B1C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;

    wr32(m, a4 + 0x04u, 0x0004B1DEu);                                   /* 0x04B1C6 move.l #$4b1de, $4(a4) */
    w = rd16(m, a5 - 0x5CF0u);                                          /* 0x04B1CE move.w -$5cf0(a5), d0 */
    w = (uint16_t)(w >> 1);                                             /* 0x04B1D2 lsr.w #$1, d0 */
    w = (uint16_t)(0u - w);                                             /* 0x04B1D4 neg.w d0 */
    w = (uint16_t)(w + 0x0050u);                                        /* 0x04B1D6 addi.w #$50, d0 */
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a4 + 0x60u, w);                                             /* 0x04B1DA move.w d0, $60(a4) */

    /* 0x04B1DE */
    if (rd8(m, a4 + 0x3Cu) != 0u || rd8(m, a4 + 0x3Eu) != 0u)           /* 0x04B1DE..0x04B1EA */
        goto L_4B306;

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u);          /* 0x04B1EE movem.w $24(a4), d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
    push_long(m, r, 0x0004B1FAu);                                       /* 0x04B1F4 jsr $4b4f6.l */
    if (Gl_04B4F6(m, r) < 0)
        return -1;
    wr8(m, a4 + 0x64u, (uint8_t)r->d[0]);                               /* 0x04B1FA move.b d0, $64(a4) */
    wr16(m, a4 + 0x62u, (uint16_t)r->d[1]);                             /* 0x04B1FE move.w d1, $62(a4) */

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x66u));                   /* 0x04B202 move.w $66(a4), d0 */
    r->d[1] = set_word(r->d[1], 0x0240u);                               /* 0x04B206 move.w #$240, d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x64u);             /* 0x04B20A move.b $64(a4), d2 */
    push_long(m, r, 0x0004B214u);                                       /* 0x04B20E jsr $3a982.l */
    if (Gl_03A982(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x66u, (uint16_t)r->d[0]);                             /* 0x04B214 move.w d0, $66(a4) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x66u);             /* 0x04B218 move.b $66(a4), d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x6Au);             /* 0x04B21C move.b $6a(a4), d1 */
    push_long(m, r, 0x0004B226u);                                       /* 0x04B220 jsr $4b69a.l */
    sGl_04B69A(m, r);
    wr8(m, a4 + 0x68u, (uint8_t)r->d[0]);                               /* 0x04B226 move.b d0, $68(a4) */
    wr8(m, a4 + 0x6Au, (uint8_t)r->d[1]);                               /* 0x04B22A move.b d1, $6a(a4) */

    if ((int16_t)rd16(m, a4 + 0x60u) >= 0) {                            /* 0x04B22E tst.w $60(a4) ; 0x04B232 bmi.b */
        w = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);                       /* 0x04B234 subq.w #$1, $60(a4) */
        wr16(m, a4 + 0x60u, w);
        if ((int16_t)w >= 0)                                            /* 0x04B238 bpl.w $4b306 */
            goto L_4B306;
    }

    /* 0x04B23C (no capture reaches it yet, not counted) */
    return -1;

L_4B306:
    push_long(m, r, 0x0004B30Cu);                                       /* 0x04B306 jsr $30798.l */
    if (Gl_030798(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {                                      /* 0x04B30C beq.b $4b322 */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]);        /* 0x04B30E sub.w d1, $36(a4) */
        wr16(m, a4 + 0x36u, w);
        if ((int16_t)w < 0)                                             /* 0x04B312 bmi.w $4b3ec */
            return -1;                                                  /* 0x04B3EC (no capture reaches it yet, not counted) */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)                           /* 0x04B316 tst.w $3a(a4) */
            wr16(m, a4 + 0x3Au, 1u);                                    /* 0x04B31C move.w #$1, $3a(a4) */
    }

    /* 0x04B322 shared body */
    r->d[0] = rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u);             /* 0x04B322..0x04B326 */
    wr32(m, a4 + 0x0Cu, r->d[0]);                                       /* 0x04B32A move.l d0, $c(a4) */

    if (rd8(m, a4 + 0x42u) == 0u) {                                     /* 0x04B32E tst.b $42(a4) */
        r->d[3] = set_word(r->d[3], 0x0028u);                           /* 0x04B334 move.w #$28, d3 */
        if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {                        /* 0x04B338 tst.w $3a(a4) */
            w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);                   /* 0x04B33E subq.w #$1, $3a(a4) */
            wr16(m, a4 + 0x3Au, w);
            if ((int16_t)w >= 0)                                        /* 0x04B342 bmi.b */
                r->d[3] = set_word(r->d[3], 2u);                        /* 0x04B344 moveq #2, d3 */
        }
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);      /* 0x04B346 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
        r->d[5] = rd8(m, a4 + 0x68u);                                   /* 0x04B34C..0x04B34E */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | ((uint8_t)r->d[5] >> 4);    /* 0x04B352 lsr.b #4, d5 */
        r->a[0] = 0x000C11A4u;                                          /* 0x04B354 lea.l $c11a4, a0 */
        push_long(m, r, 0x0004B360u);                                   /* 0x04B35A jsr $2a514.l */
        if (Gl_02A514(m, r) < 0)
            return -1;
        wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                         /* 0x04B360 movem.w d0-d1, $24(a4) */
        wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    } else {
        /* 0x04B368 path B */
        r->d[3] = set_word(r->d[3], 0x0034u);                           /* 0x04B368 move.w #$34, d3 */
        if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {                        /* 0x04B36C tst.w $3a(a4) */
            w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);                   /* 0x04B372 subq.w #$1, $3a(a4) */
            wr16(m, a4 + 0x3Au, w);
            if ((int16_t)w >= 0)                                        /* 0x04B376 bmi.b */
                r->d[3] = set_word(r->d[3], 2u);                        /* 0x04B378 moveq #2, d3 */
        }
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);      /* 0x04B37A */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
        r->d[5] = rd8(m, a4 + 0x68u);                                   /* 0x04B380..0x04B382 */
        r->d[5] = set_word(r->d[5], (uint16_t)(((uint16_t)r->d[5]) >> 4)); /* 0x04B386 lsr.w #4, d5 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] + (uint8_t)r->d[5]); /* 0x04B388 add.b */
        r->a[0] = 0x000C2D34u;                                          /* 0x04B38A lea.l $c2d34, a0 */
        push_long(m, r, 0x0004B396u);                                   /* 0x04B390 jsr $2a514.l */
        if (Gl_02A514(m, r) < 0)
            return -1;
        wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                         /* 0x04B396 */
        wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);      /* 0x04B39C */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
        r->d[3] = set_word(r->d[3], 0x0028u);                           /* 0x04B3A2 moveq #$28, d3 */
        r->a[0] = 0x000C1198u;                                          /* 0x04B3A4 lea.l $c1198, a0 */
        push_long(m, r, 0x0004B3B0u);                                   /* 0x04B3AA jsr $2a454.l */
        if (Gl_02A454(m, r) < 0)
            return -1;

        r->d[3] = set_word(r->d[3], 0x0026u);                           /* 0x04B3B0 move.w #$26, d3 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);      /* 0x04B3B4 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
        r->a[0] = 0x000C480Cu;                                          /* 0x04B3BA lea.l $c480c, a0 */
        push_long(m, r, 0x0004B3C6u);                                   /* 0x04B3C0 jsr $2a454.l */
        if (Gl_02A454(m, r) < 0)
            return -1;
    }

    if ((int16_t)rd16(m, a4 + 0x26u) < (int16_t)0xFF40)                 /* 0x04B3C6 cmpi.w #$ff40, $26(a4) ; 0x04B3CC bge.b */
        return -1;                                                      /* 0x04B3CE (no capture reaches it yet, not counted) */

    if ((int16_t)rd16(m, a4 + 0x36u) < 0) {                             /* 0x04B3D8 tst.w $36(a4) ; bmi */
        r->a[7] += 4u;                                                  /* 0x04B3EA rts */
        return 0;
    }
    r->d[4] = 0u;                                                       /* 0x04B3DE moveq #0, d4 */
    r->d[2] = set_word(r->d[2], 4u);                                    /* 0x04B3E0 move.w #$4, d2 */
    return Gl_03058A(m, r);                                             /* 0x04B3E4 jmp $3058a (tail) */
}
