/* ROM 0x06DD0C: aim the object at the nearest player slot (0x04B4F6 with the
 * two words at A4+0x24), store the angle byte in A4+0x64 and the distance word
 * in A4+0x66, then - only while the object is on screen ($82 not negative,
 * $80 non-zero) and idle ($34 == 0) - continue in the state routine held in
 * A4+0x90.  The states below are the 0x06DD3E..0x06DEF0 block of this file:
 * the "face the player / start the attack" brain of the mid boss, all of them
 * ending at the shared 0x06DEF0 rts. */
#include "gl_auto.h"

/* ROM 0x04B69A: snap the direction byte D0 to the 8-slice grid and, when it is
 * within 0x10 of D1, take D1's angle instead.  D0.b in/out, D1.b in/out. */
static void s04B69A(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0 = (uint8_t)((r->d[0] & 0xFFu) + 4u);   /* 0x04B69A addq.b #4,d0 */
    uint8_t d1 = (uint8_t)r->d[1];
    uint8_t d2;

    (void)m;

    d0 = (uint8_t)(d0 & 0xF8u);                       /* 0x04B69C andi.b #$f8,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;           /* both byte ops hit D0 */
    if ((d0 & 0x08u) == 0u) {                         /* 0x04B6A0 bclr.b #3,d0 ; beq */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d0;       /* 0x04B6B8 move.b d0,d1 */
        r->a[7] += 4u;                                /* 0x04B6BA rts */
        return;
    }
    d0 = (uint8_t)(d0 & 0xF7u);                       /* bclr cleared it */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d0;           /* 0x04B6A6 move.b d0,d2 */
    d2 = (uint8_t)(d0 - d1);                          /* 0x04B6A8 sub.b d1,d2 */
    if ((int8_t)d2 < 0)                               /* 0x04B6AA bpl */
        d2 = (uint8_t)(0u - d2);                      /* 0x04B6AC neg.b d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
    if (d2 > 0x10u) {                                 /* 0x04B6AE cmpi.b #$10 ; bhi */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d0;       /* 0x04B6B8 move.b d0,d1 */
        r->a[7] += 4u;                                /* 0x04B6BA rts */
        return;
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d1;           /* 0x04B6B4 move.b d1,d0 */
    r->a[7] += 4u;                                    /* 0x04B6B6 rts */
}

int Gl_06DD0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t target;
    uint16_t d0w, d1w;

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0024u); /* 0x06DD0C movem.w $24(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0026u);

    push_long(m, r, 0x06DD18u);                    /* 0x06DD12 jsr 0x4B4F6 */
    if (Gl_04B4F6(m, r) < 0)
        return -1;

    wr8(m, a4 + 0x0064u, (uint8_t)r->d[0]);        /* 0x06DD18 move.b d0,$64(a4) */
    wr16(m, a4 + 0x0066u, (uint16_t)r->d[1]);      /* 0x06DD1C move.w d1,$66(a4) */

    if ((int16_t)rd16(m, a4 + 0x0082u) < 0)        /* 0x06DD20 tst.w $82(a4) ; bmi.w */
        goto L6DEF0;
    if (rd16(m, a4 + 0x0080u) == 0u)               /* 0x06DD28 tst.w $80(a4) ; beq.w */
        goto L6DEF0;
    if (rd16(m, a4 + 0x0034u) != 0u)               /* 0x06DD30 tst.w $34(a4) ; bne.w */
        goto L6DEF0;

    /* 0x06DD38 jmp ([$90,a4]): continue in the current state routine */
    target = rd32(m, a4 + 0x0090u);
    switch (target) {
    case 0x0006DD3Eu: goto L6DD3E;
    case 0x0006DD46u: goto L6DD46;
    case 0x0006DD56u: goto L6DD56;
    case 0x0006DDDEu: goto L6DDDE;
    case 0x0006DE92u: goto L6DE92;
    case 0x0006DEA0u: goto L6DEA0;
    case 0x0006DEAEu: goto L6DEAE;
    case 0x0006DEE2u: goto L6DEE2;
    case 0x0006DEEAu: goto L6DEEA;
    default:           return -1;                  /* state not translated */
    }

L6DD3E:
    /* 0x06DD3E move.l #$6dd46,$90(a4) */
    wr32(m, a4 + 0x0090u, 0x0006DD46u);
L6DD46:
    wr16(m, a4 + 0x0084u, (uint16_t)(rd16(m, a4 + 0x0084u) - 1u)); /* 0x06DD46 subq.w */
    if ((int16_t)rd16(m, a4 + 0x0084u) >= 0)       /* 0x06DD4A bpl.w $6de64 */
        goto L6DE64;
    wr32(m, a4 + 0x0090u, 0x0006DD56u);            /* 0x06DD4E move.l #$6dd56,$90(a4) */

L6DD56:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0064u); /* 0x06DD56 move.b $64(a4),d0 */
    if (rd8(m, a4 + 0x003Cu) != 0u)                /* 0x06DD5A tst.b $3c(a4) ; bne.w */
        goto L6DE64;
    if (rd8(m, a4 + 0x003Eu) != 0u)                /* 0x06DD62 tst.b $3e(a4) ; bne.w */
        goto L6DE64;
    /* 0x06DD6A sub.b $88(a4),d0 ; 0x06DD6E addi.b #$10,d0 ; 0x06DD72 cmpi.b #$20 */
    d0w = (uint16_t)((uint16_t)(uint8_t)((uint8_t)r->d[0] - rd8(m, a4 + 0x0088u)) + 0x0010u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)d0w;
    if ((uint8_t)r->d[0] > 0x20u)                  /* 0x06DD76 bhi.w */
        goto L6DE64;
    if (rd16(m, a4 + 0x0066u) <= 0x0060u)          /* 0x06DD7A cmpi.w #$60 ; bls.w */
        goto L6DE64;
    d0w = (uint16_t)(rd16(m, a4 + 0x0026u) + 0x0014u); /* 0x06DD84..0x06DD8C */
    if (d0w > 0x00B4u)                             /* 0x06DD90 bhi.w */
        goto L6DE64;
    d0w = (uint16_t)(rd16(m, a4 + 0x0024u) + 0x0078u); /* 0x06DD94..0x06DD9C */
    if (d0w > 0x00F0u)                             /* 0x06DDA0 bhi.w */
        goto L6DE64;
    d0w = (uint16_t)(uint8_t)(rd8(m, a4 + 0x0038u) - 0x38u); /* 0x06DDA4..0x06DDAC */
    if (d0w > 0x0010u)                             /* 0x06DDB0 bhi.w */
        goto L6DE64;
    if ((uint32_t)(rd32(m, a4 + 0x0010u) - rd32(m, 0x4056A0u)) > 0x00012000u) /* 0x06DDB4..0x06DDC2 */
        goto L6DE64;
    wr32(m, a4 + 0x0090u, 0x0006DDDEu);            /* 0x06DDC6 move.l #$6ddde,$90(a4) */
    d0w = (uint16_t)(rd16(m, 0x402310u) >> 3);     /* 0x06DDCE lsr.w #$3,d0 */
    d0w = (uint16_t)(d0w + 2u);                    /* 0x06DDD4 addq.w #$2,d0 */
    wr16(m, a4 + 0x0086u, d0w);                    /* 0x06DDD6 move.w d0,$86(a4) */
    wr16(m, a4 + 0x0084u, 0u);                     /* 0x06DDDA clr.w $84(a4) */

L6DDDE:
    wr16(m, a4 + 0x0084u, (uint16_t)(rd16(m, a4 + 0x0084u) - 1u)); /* 0x06DDDE subq.w */
    if ((int16_t)rd16(m, a4 + 0x0084u) >= 0)       /* 0x06DDE2 bpl.w $6def0 */
        goto L6DEF0;
    wr16(m, a4 + 0x0086u, (uint16_t)(rd16(m, a4 + 0x0086u) - 1u)); /* 0x06DDE6 subq.w */
    if ((int16_t)rd16(m, a4 + 0x0086u) < 0)        /* 0x06DDEA bmi.w $6de92 */
        goto L6DE92;
    d0w = (uint16_t)(rd16(m, 0x402310u) >> 3);     /* 0x06DDEE */
    d0w = (uint16_t)(0u - d0w);                    /* 0x06DDF4 neg.w d0 */
    d0w = (uint16_t)(d0w + 6u);                    /* 0x06DDF6 addq.w #$6,d0 */
    wr16(m, a4 + 0x0084u, d0w);                    /* 0x06DDF8 move.w d0,$84(a4) */
    if (rd8(m, a4 + 0x003Cu) != 0u)                /* 0x06DDFC bne.w $6def0 */
        goto L6DEF0;
    if (rd8(m, a4 + 0x003Eu) != 0u)                /* 0x06DE04 bne.w $6def0 */
        goto L6DEF0;

    /* 0x06DE0C..0x06DE5E: the attack burst - two calls of the untranslated
     * 0x48B8A with D0/D1 = the aimed pair at $24(a4), D2 = $10(a4)-0x4056A0,
     * D4 = 0x10002, D5 = ($4000F6>>5)+$88(a4), A0 = A4+0x24, D6 = 0xF and
     * D7 = 6 then 0xFA (the tail jmp at 0x06DE5E).  Undecompiled. */
    return -1;

L6DE64:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x008Au); /* 0x06DE64 move.w $8a(a4),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0300u;   /* 0x06DE68 move.w #$300,d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x0064u); /* 0x06DE6C move.b $64(a4),d2 */
    push_long(m, r, 0x06DE76u);                    /* 0x06DE70 jsr 0x3A982 */
    if (Gl_03A982(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x008Au, (uint16_t)r->d[0]);      /* 0x06DE76 move.w d0,$8a(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x008Au); /* 0x06DE7A */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x008Cu); /* 0x06DE7E */
    push_long(m, r, 0x06DE88u);                    /* 0x06DE82 jsr 0x4B69A */
    s04B69A(m, r);
    wr8(m, a4 + 0x0088u, (uint8_t)r->d[0]);        /* 0x06DE88 move.b d0,$88(a4) */
    wr8(m, a4 + 0x008Cu, (uint8_t)r->d[1]);        /* 0x06DE8C move.b d1,$8c(a4) */
    goto L6DEF0;                                   /* 0x06DE90 bra.b $6def0 */

L6DE92:
    wr32(m, a4 + 0x0090u, 0x0006DEA0u);            /* 0x06DE92 move.l #$6dea0,$90(a4) */
    wr16(m, a4 + 0x0084u, 0x0010u);                /* 0x06DE9A move.w #$10,$84(a4) */

L6DEA0:
    wr16(m, a4 + 0x0084u, (uint16_t)(rd16(m, a4 + 0x0084u) - 1u)); /* 0x06DEA0 subq.w */
    if ((int16_t)rd16(m, a4 + 0x0084u) >= 0)       /* 0x06DEA4 bpl.b $6def0 */
        goto L6DEF0;
    wr32(m, a4 + 0x0090u, 0x0006DEAEu);            /* 0x06DEA6 move.l #$6deae,$90(a4) */

L6DEAE:
    d1w = (uint16_t)(uint8_t)rd8(m, a4 + 0x0088u);
    if (rd8(m, a4 + 0x0038u) == (uint8_t)d1w)      /* 0x06DEAE cmp.b $88(a4),d2 ; beq */
        goto L6DEE2;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x008Au); /* 0x06DEB8 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0200u;   /* 0x06DEBC move.w #$200,d1 */
    push_long(m, r, 0x06DEC6u);                    /* 0x06DEC0 jsr 0x3A982 */
    if (Gl_03A982(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x008Au, (uint16_t)r->d[0]);      /* 0x06DEC6 move.w d0,$8a(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x008Au); /* 0x06DECA */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x008Cu); /* 0x06DECE */
    push_long(m, r, 0x06DED8u);                    /* 0x06DED2 jsr 0x4B69A */
    s04B69A(m, r);
    wr8(m, a4 + 0x0088u, (uint8_t)r->d[0]);        /* 0x06DED8 */
    wr8(m, a4 + 0x008Cu, (uint8_t)r->d[1]);        /* 0x06DEDC */
    goto L6DEF0;                                   /* 0x06DEE0 bra.b $6def0 */

L6DEE2:
    wr32(m, a4 + 0x0090u, 0x0006DEEAu);            /* 0x06DEE2 move.l #$6deea,$90(a4) */

L6DEEA:
    wr8(m, a4 + 0x0088u, rd8(m, a4 + 0x0038u));    /* 0x06DEEA move.b $38(a4),$88(a4) */

L6DEF0:
    r->a[7] = sp + 4u;                             /* 0x06DEF0 rts */
    return 0;
}
