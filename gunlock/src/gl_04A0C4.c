/* ROM 0x04A0C4: case 2 of the 0x4A038 dispatch: check Z distance against (a0), either move at current velocity or turn toward target (0x04A11E), and run the 0x4A33A sprite tail. */
#include "gl_auto.h"

/* divs.w: 32-bit dividend / 16-bit divisor -> quotient in the low word, remainder
 * in the high word; the register is unchanged on overflow or by zero. */
static uint32_t divs_w32(uint32_t dividend, int16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t q, rem;

    if (divisor == 0 || (num == (-0x7FFFFFFF - 1) && divisor == -1))
        return dividend;
    q = num / (int32_t)divisor;
    if (q < -32768 || q > 32767)
        return dividend;
    rem = num % (int32_t)divisor;
    return ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
}

/* ROM 0x02A12C: perspective-divide D0 and (D1 - A5-0x4100) by the scale
 * A5-0x40FC and look the palette class D4 up in 0x2EE74 + scale. */
static void sub_2A12C(const f3mem_t *m, f3regs_t *r)
{
    int16_t d2 = (int16_t)rd16(m, 0x408000u - 0x40FCu);                /* 0x02A12C move.w -$40fc(a5), d2 */

    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)d2;
    r->d[0] = divs_w32(r->d[0], d2);                                   /* 0x02A130 divs.w d2, d0 */
    r->d[1] -= rd32(m, 0x408000u - 0x4100u);                           /* 0x02A132 sub.l -$4100(a5), d1 */
    r->d[1] = divs_w32(r->d[1], d2);                                   /* 0x02A136 divs.w d2, d1 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u)
               | rd8(m, 0x0002EE74u + (uint32_t)(int32_t)d2);          /* 0x02A138 move.b $4d3a(a16,d2.w), d4 */
    r->a[7] += 4u;                                                     /* 0x02A13E rts */
}

/* ROM 0x04A33A: common tail: collision tally, energy +0x36, two sprites around 0xC1078/0xC10D8, hit test 0x03058A. */
static int tail_4A33A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    push_long(m, r, 0x0004A340u);                                       /* 0x04A33A jsr $30798.l */
    if (Gl_030798(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {                                      /* 0x04A340 beq.b $4a356 */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]);        /* 0x04A342 */
        wr16(m, a4 + 0x36u, w);
        if ((int16_t)w < 0)                                             /* 0x04A346 bmi.w $4a46a */
            return -1;                                                  /* 0x04A46A (no capture reaches it yet, not counted) */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)                           /* 0x04A34A */
            wr16(m, a4 + 0x3Au, 1u);                                    /* 0x04A350 */
    }

    r->d[5] = rd8(m, a4 + 0x38u);                                       /* 0x04A356 moveq #0, d5 ; 0x04A358 move.b $38(a4), d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] + 8u); /* 0x04A35C */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] >> 4));    /* 0x04A360 */
    r->a[0] = 0x000C1078u;                                              /* 0x04A362 */

    if (rd32(m, a4 + 0x10u) != 0x00008000u) {                           /* 0x04A368 */
        r->d[0] = rd32(m, a4 + 0x08u);                                  /* 0x04A372 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a4 + 0x10u);
        r->d[3] = set_word(r->d[3], 0x002Cu);                           /* 0x04A378 */
        push_long(m, r, 0x0004A382u);                                   /* 0x04A37C jsr $2b310.l */
        if (Gl_02B310(m, r) < 0)
            return -1;
    }

    r->d[3] = set_word(r->d[3], 0x002Cu);                               /* 0x04A382 */
    w = rd16(m, a4 + 0x3Au);                                            /* 0x04A386 */
    if ((int16_t)w >= 0) {
        w = (uint16_t)(w - 1u);                                         /* 0x04A38C */
        wr16(m, a4 + 0x3Au, w);
        if ((int16_t)w >= 0)                                            /* 0x04A390 */
            r->d[3] = 2u;                                               /* 0x04A392 */
    }

    if (rd32(m, a4 + 0x10u) == 0x00008000u)                             /* 0x04A394 */
        goto l_4A3CE;

    r->d[0] = rd32(m, a4 + 0x08u);                                      /* 0x04A39E */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    push_long(m, r, 0x0004A3AAu);                                       /* 0x04A3A4 jsr $29bd8.l */
    if (Gl_029BD8(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                             /* 0x04A3AA */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);                               /* 0x04A3B0 */

    r->d[0] = rd32(m, a4 + 0x08u);                                      /* 0x04A3B4 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u) + 0x00000100u;                        /* 0x04A3BA */
    r->a[0] = 0x000C10D8u;                                              /* 0x04A3C0 */
    push_long(m, r, 0x0004A3CCu);                                       /* 0x04A3C6 jsr $29bd8.l */
    if (Gl_029BD8(m, r) < 0)
        return -1;
    goto l_4A438;                                                       /* 0x04A3CC bra.b $4a438 */

l_4A3CE:
    /* 0x04A3CE: alternate projection from the world Y +0x14 (0x02A12C). */
    r->d[0] = rd32(m, a4 + 0x14u);                                      /* 0x04A3CE move.l $14(a4), d0 */
    r->d[0] -= rd32(m, 0x408000u - 0x2964u);                            /* 0x04A3D2 sub.l -$2964(a5), d0 */
    wr32(m, a4 + 0x0Cu, r->d[0]);                                       /* 0x04A3D6 move.l d0, $c(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                                      /* 0x04A3DA move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x14u);                                      /* 0x04A3DE move.l $14(a4), d1 */
    push_long(m, r, 0x0004A3E8u);                                       /* 0x04A3E2 jsr $2a12c.l */
    sub_2A12C(m, r);
    wr16(m, a4 + 0x48u, (uint16_t)r->d[0]);                             /* 0x04A3E8 movem.w d0-d1, $48(a4) */
    wr16(m, a4 + 0x4Au, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);                               /* 0x04A3EE move.b d4, $44(a4) */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);          /* 0x04A3F2 movem.w $48(a4), d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u);             /* 0x04A3F8 move.b $44(a4), d4 */
    push_long(m, r, 0x0004A402u);                                       /* 0x04A3FC jsr $2aa14.l */
    if (Gl_02AA14(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                             /* 0x04A402 movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);          /* 0x04A408 movem.w $48(a4), d0-d2 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Cu);
    r->a[0] = 0x000C10D8u;                                              /* 0x04A40E lea.l $c10d8.l, a0 */
    push_long(m, r, 0x0004A41Au);                                       /* 0x04A414 jsr $2aa14.l */
    if (Gl_02AA14(m, r) < 0)
        return -1;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u);          /* 0x04A41A movem.w $24(a4), d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
    {
        uint16_t t;
        t = (uint16_t)((uint16_t)r->d[0] + 0x0110u);                    /* 0x04A420 addi.w #$110, d0 */
        r->d[0] = set_word(r->d[0], t);
        if (t > 0x0220u)                                                /* 0x04A424 cmpi.w #$220, d0 ; 0x04A428 bhi.w $4aa0e */
            return -1;                                                  /* 0x04AA0E (no capture reaches it yet, not counted) */
        t = (uint16_t)((uint16_t)r->d[1] + 0x00E0u);                    /* 0x04A42C addi.w #$e0, d1 */
        r->d[1] = set_word(r->d[1], t);
        if (t > 0x01C0u)                                                /* 0x04A430 cmpi.w #$1c0, d1 ; 0x04A434 bhi.w $4aa0e */
            return -1;                                                  /* 0x04AA0E (no capture reaches it yet, not counted) */
    }

l_4A438:
    if ((int16_t)rd16(m, a4 + 0x36u) < 0) {                             /* 0x04A438 */
        r->a[7] += 4u;                                                  /* 0x04A468 rts */
        return 0;
    }
    if (rd32(m, a4 + 0x10u) == 0u)                                      /* 0x04A43E */
        return Gl_030738(m, r);                                         /* 0x04A444 jmp $30738.l */

    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u);             /* 0x04A44A */
    r->d[2] = set_word(r->d[2], 5u);                                    /* 0x04A44E */
    push_long(m, r, 0x0004A458u);                                       /* 0x04A452 jsr $3058a.l */
    if (Gl_03058A(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, a4 + 0x3Cu) & 0x0F000F00u;                        /* 0x04A458..0x04A45C */
    if (r->d[0] != 0u)                                                  /* 0x04A462 */
        wr8(m, a4 + 0x76u, 0xFFu);                                      /* 0x04A464 */
    r->a[7] += 4u;                                                      /* 0x04A468 rts */
    return 0;
}

/* ROM 0x04A166: move the object by its velocity and run the sprite tail. */
static int s_4A166(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = rd32(m, a4 + 0x18u);                                      /* 0x04A166 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);                 /* 0x04A16C */
    wr32(m, a4 + 0x14u, rd32(m, a4 + 0x14u) + r->d[1]);                 /* 0x04A170 */
    return tail_4A33A(m, r);                                            /* 0x04A174 bra.w $4a33a */
}

int Gl_04A0C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = rd32(m, a4 + 0x14u);                                      /* 0x04A0C4 move.l $14(a4), d0 */
    r->d[0] -= rd32(m, r->a[0]);                                        /* 0x04A0C8 sub.l (a0), d0 */
    if ((int32_t)r->d[0] > 0x00001400)                                  /* 0x04A0CA..0x04A0D0 bgt.w $4a166 */
        return s_4A166(m, r);

    /* 0x04A0D4 bra.b $4a11e -> Gl_04A11E */
    wr32(m, a4 + 0x04u, 0x0004A126u);                                   /* 0x04A11E move.l #$4a126, $4(a4) */
    return Gl_04A126(m, r);                                             /* 0x04A126 fallthrough */
}
