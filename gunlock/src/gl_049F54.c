/* ROM 0x049F54: init state of the 0x4A0xx object family (the "pop up" enemy):
 * clears the state block, sets energy +0x36 = 0x68, the height +0x7C = 0x6800
 * and the timer +0x60 = 0x5A, builds the sprite script at A4+0xA0 (0x047DEA)
 * and then either returns or, for the guard/drone variants, picks the target
 * record and switches to the 0x04A038 dispatch state. */
#include "gl_auto.h"
#include "gl_auto.h"

/* ROM 0x009E5E: D0.l = (int16)0x9F76[(uint8)D0] (cosine table), A0 = 0x9F76. */
static void sub_9E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E62 andi.w #$ff, d0 */

    r->a[0] = 0x00009F76u;                                             /* 0x009E5E lea.l $9f76(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009F76u + (uint32_t)idx * 2u); /* 0x009E66 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E6C rts */
}

/* ROM 0x009E4E: D0.l = (int16)0x9EF6[(uint8)D0] (sine table), A0 = 0x9EF6. */
static void sub_9E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E52 andi.w #$ff, d0 */

    r->a[0] = 0x00009EF6u;                                             /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009EF6u + (uint32_t)idx * 2u); /* 0x009E56 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E5C rts */
}

/* ROM 0x04B638: D0 = ((D1.w * sin[D0.b]) << 2 >> 16) sign-extended and
 * D1 = ((D3.w * cos[D0.b]) << 2 >> 16) sign-extended. */
static void sub_4B638(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d2b;
    uint16_t d3w;

    d2b = (uint8_t)r->d[0];
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;                           /* 0x04B638 move.b d0, d2 */
    d3w = (uint16_t)r->d[1];                                           /* 0x04B63A move.w d1, d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;

    push_long(m, r, 0x04B642u);                                        /* 0x04B63C jsr $9e4e.l */
    sub_9E4E(m, r);
    r->d[1] = (uint32_t)((int32_t)(int16_t)(r->d[1] & 0xFFFFu)
                         * (int32_t)(int16_t)(r->d[0] & 0xFFFFu));      /* 0x04B642 muls.w d0, d1 */
    r->d[1] = r->d[1] << 2;                                            /* 0x04B644 asl.l #$2, d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                       /* 0x04B646 swap d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)r->d[1];                     /* 0x04B648 ext.l d1 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d2b;                           /* 0x04B64A move.b d2, d0 */
    push_long(m, r, 0x04B652u);                                        /* 0x04B64C jsr $9e5e.l */
    sub_9E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu)
                         * (int32_t)(int16_t)d3w);                     /* 0x04B652 muls.w d3, d0 */
    r->d[0] = r->d[0] << 2;                                            /* 0x04B654 asl.l #$2, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x04B656 swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x04B658 ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x04B65A rts */
}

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

/* ROM 0x04A33A: common tail of the 0x4A0xx states: collision tally (0x030798),
 * energy +0x36, the two sprites around 0xC1078/0xC10D8, the hit test 0x03058A
 * and the "hit" byte +0x76. */
static int tail_4A33A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    push_long(m, r, 0x04A340u);                                        /* 0x04A33A jsr $30798.l */
    Gl_030798(m, r);
    if ((uint16_t)r->d[1] != 0u) {                                     /* 0x04A340 beq.b $4a356 */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]);       /* 0x04A342 sub.w d1, $36(a4) */
        wr16(m, a4 + 0x36u, w);
        if ((w & 0x8000u) != 0u) {                                     /* 0x04A346 bmi.w $4a46a */
            /* 0x04A46A: death tail (0x0308B8 / 0x0B562A / 0x03A606 not
             * translated) */
            return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)                          /* 0x04A34A tst.w $3a(a4) ; 0x04A34E bpl.b $4a356 */
            wr16(m, a4 + 0x3Au, 1u);                                   /* 0x04A350 move.w #$1, $3a(a4) */
    }

    r->d[5] = 0u;                                                      /* 0x04A356 moveq #$0, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);            /* 0x04A358 move.b $38(a4), d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] + 8u); /* 0x04A35C addi.b #$8, d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
               | (uint16_t)((uint16_t)r->d[5] >> 4);                   /* 0x04A360 lsr.w #$4, d5 */
    r->a[0] = 0x000C1078u;                                             /* 0x04A362 lea.l $c1078.l, a0 */

    if (rd32(m, a4 + 0x10u) != 0x00008000u) {                          /* 0x04A368 cmpi.l #$8000, $10(a4) ; 0x04A370 beq.b $4a382 */
        r->d[0] = rd32(m, a4 + 0x08u);                                 /* 0x04A372 movem.l $8(a4), d0-d2 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a4 + 0x10u);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x002Cu;                   /* 0x04A378 move.w #$2c, d3 */
        push_long(m, r, 0x04A382u);                                    /* 0x04A37C jsr $2b310.l */
        Gl_02B310(m, r);
    }

    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x002Cu;                       /* 0x04A382 move.w #$2c, d3 */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {                           /* 0x04A386 tst.w $3a(a4) ; 0x04A38A bmi.b $4a394 */
        w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);                      /* 0x04A38C subq.w #$1, $3a(a4) */
        wr16(m, a4 + 0x3Au, w);
        if ((w & 0x8000u) == 0u)                                       /* 0x04A390 bmi.b $4a394 */
            r->d[3] = 2u;                                              /* 0x04A392 moveq #$2, d3 */
    }

    if (rd32(m, a4 + 0x10u) == 0x00008000u)                            /* 0x04A394 cmpi.l #$8000, $10(a4) ; 0x04A39C beq.b $4a3ce */
        goto l_4A3CE;

    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x04A39E movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    push_long(m, r, 0x04A3AAu);                                        /* 0x04A3A4 jsr $29bd8.l */
    Gl_029BD8(m, r);
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                            /* 0x04A3AA movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);                              /* 0x04A3B0 move.b d4, $44(a4) */

    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x04A3B4 movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[2] += 0x00000100u;                                            /* 0x04A3BA addi.l #$100, d2 */
    r->a[0] = 0x000C10D8u;                                             /* 0x04A3C0 lea.l $c10d8.l, a0 */
    push_long(m, r, 0x04A3CCu);                                        /* 0x04A3C6 jsr $29bd8.l */
    Gl_029BD8(m, r);
    goto l_4A438;                                                      /* 0x04A3CC bra.b $4a438 */

l_4A3CE:
    /* 0x04A3CE: alternate projection from the world Y +0x14 (0x02A12C). */
    r->d[0] = rd32(m, a4 + 0x14u);                                     /* 0x04A3CE move.l $14(a4), d0 */
    r->d[0] -= rd32(m, 0x408000u - 0x2964u);                           /* 0x04A3D2 sub.l -$2964(a5), d0 */
    wr32(m, a4 + 0x0Cu, r->d[0]);                                      /* 0x04A3D6 move.l d0, $c(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x04A3DA move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x14u);                                     /* 0x04A3DE move.l $14(a4), d1 */
    push_long(m, r, 0x04A3E8u);                                        /* 0x04A3E2 jsr $2a12c.l */
    sub_2A12C(m, r);
    wr16(m, a4 + 0x48u, (uint16_t)r->d[0]);                            /* 0x04A3E8 movem.w d0-d1, $48(a4) */
    wr16(m, a4 + 0x4Au, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);                              /* 0x04A3EE move.b d4, $44(a4) */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);         /* 0x04A3F2 movem.w $48(a4), d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u);            /* 0x04A3F8 move.b $44(a4), d4 */
    push_long(m, r, 0x04A402u);                                        /* 0x04A3FC jsr $2aa14.l */
    Gl_02AA14(m, r);
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                            /* 0x04A402 movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);         /* 0x04A408 movem.w $48(a4), d0-d2 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Cu);
    r->a[0] = 0x000C10D8u;                                             /* 0x04A40E lea.l $c10d8.l, a0 */
    push_long(m, r, 0x04A41Au);                                        /* 0x04A414 jsr $2aa14.l */
    Gl_02AA14(m, r);
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u);         /* 0x04A41A movem.w $24(a4), d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
    {   uint16_t t;

        t = (uint16_t)((uint16_t)r->d[0] + 0x0110u);                   /* 0x04A420 addi.w #$110, d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | t;
        if (t > 0x0220u)                                               /* 0x04A424 cmpi.w #$220, d0 ; 0x04A428 bhi.w $4aa0e */
            return -1;                            /* 0x04AA0E not translated */
        t = (uint16_t)((uint16_t)r->d[1] + 0x00E0u);                   /* 0x04A42C addi.w #$e0, d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | t;
        if (t > 0x01C0u)                                               /* 0x04A430 cmpi.w #$1c0, d1 ; 0x04A434 bhi.w $4aa0e */
            return -1;                            /* 0x04AA0E not translated */
    }

l_4A438:
    if ((int16_t)rd16(m, a4 + 0x36u) < 0) {                            /* 0x04A438 tst.w $36(a4) ; 0x04A43C bmi.b $4a468 */
        r->a[7] += 4u;                                                 /* 0x04A468 rts */
        return 0;
    }
    if (rd32(m, a4 + 0x10u) == 0u) {                                   /* 0x04A43E tst.l $10(a4) ; 0x04A442 bne.b $4a44a */
        return Gl_030738(m, r);                                        /* 0x04A444 jmp $30738.l */
    }
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u);            /* 0x04A44A move.b $44(a4), d4 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 5u;                            /* 0x04A44E move.w #$5, d2 */
    push_long(m, r, 0x04A458u);                                        /* 0x04A452 jsr $3058a.l */
    Gl_03058A(m, r);
    r->d[0] = rd32(m, a4 + 0x3Cu) & 0x0F000F00u;                       /* 0x04A458..0x04A45C andi.l #$f000f00, d0 */
    if (r->d[0] != 0u)                                                 /* 0x04A462 beq.b $4a468 */
        wr8(m, a4 + 0x76u, 0xFFu);                                     /* 0x04A464 st.b $76(a4) */
    r->a[7] += 4u;                                                     /* 0x04A468 rts */
    return 0;
}

/* ROM 0x04A2CE: velocity integration, position update and the vertical speed
 * +0x10 (clamped to 0x80..0x2C0), then the 0x04A33A tail. */
static int s_4A2CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x72u);            /* 0x04A2CE move.b $72(a4), d0 */
    push_long(m, r, 0x04A2D8u);                                        /* 0x04A2D2 jsr $4b638.l */
    sub_4B638(m, r);

    r->d[0] -= rd32(m, a4 + 0x18u);                                    /* 0x04A2D8 sub.l $18(a4), d0 */
    r->d[1] -= rd32(m, a4 + 0x1Cu);                                    /* 0x04A2DC sub.l $1c(a4), d1 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                       /* 0x04A2E0 asr.l #$4, d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 4);                       /* 0x04A2E2 asr.l #$4, d1 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);                /* 0x04A2E4 add.l d0, $18(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[1]);                /* 0x04A2E8 add.l d1, $1c(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);                                     /* 0x04A2EC movem.l $18(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);                /* 0x04A2F2 add.l d0, $8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);                /* 0x04A2F6 add.l d1, $c(a4) */

    r->d[0] = rd32(m, a4 + 0x10u);                                     /* 0x04A2FA move.l $10(a4), d0 */
    if (r->d[0] == 0u) {                                               /* 0x04A2FE beq.w $4a8d4 */
        /* 0x04A8D4: distance-scaled sprite tail (0x0A6EA) not translated */
        return -1;
    }

    r->d[2] = r->d[2] >> 5;                                            /* 0x04A302 lsr.l #$5, d2 */
    if (r->d[0] > 0x000002C0u) {                                       /* 0x04A304 cmpi.l #$2c0, d0 ; 0x04A30A bls.b $4a314 */
        r->d[0] = 0x000002C0u;                                         /* 0x04A30C move.l #$2c0, d0 */
    } else if (r->d[0] < 0x00000080u) {                                /* 0x04A314 cmpi.l #$80, d0 ; 0x04A31A bcc.b $4a322 */
        r->d[0] = 0x00000080u;                                         /* 0x04A31C move.l #$80, d0 */
    }
    r->d[0] = (uint32_t)(-(int32_t)r->d[0]);                           /* 0x04A322 neg.l d0 */
    wr32(m, a4 + 0x20u, r->d[0]);                                      /* 0x04A324 move.l d0, $20(a4) */
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[0]);                /* 0x04A328 add.l d0, $10(a4) */
    if ((int32_t)rd32(m, a4 + 0x10u) >= 0)                             /* 0x04A32C bpl.b $4a33a */
        return tail_4A33A(m, r);

    wr32(m, a4 + 0x10u, 0u);                                           /* 0x04A32E clr.l $10(a4) */
    wr32(m, a4 + 0x20u, 0u);                                           /* 0x04A332 clr.l $20(a4) */
    /* 0x04A336 bra.w $4a8d4: not translated */
    return -1;
}

/* ROM 0x04A166: move the object by its velocity and run the sprite tail. */
static int s_4A166(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = rd32(m, a4 + 0x18u);                                     /* 0x04A166 movem.l $18(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);                /* 0x04A16C add.l d0, $8(a4) */
    wr32(m, a4 + 0x14u, rd32(m, a4 + 0x14u) + r->d[1]);                /* 0x04A170 add.l d1, $14(a4) */
    return tail_4A33A(m, r);                                           /* 0x04A174 bra.w $4a33a */
}

/* ROM 0x04A23E: turn +0x72 toward +0x74, advance the sprite, approach tail. */
static int s_4A23E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd32(m, a4 + 0x10u) != 0u) {                                   /* 0x04A23E tst.l $10(a4) ; 0x04A242 beq.b $4a26a */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x74u);        /* 0x04A244 move.b $74(a4), d2 */
        if ((uint8_t)r->d[2] != rd8(m, a4 + 0x72u)) {                  /* 0x04A248 cmp.b $72(a4), d2 ; 0x04A24C beq.b $4a260 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x72u);   /* 0x04A24E move.w $72(a4), d0 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0200u;               /* 0x04A252 move.w #$200, d1 */
            push_long(m, r, 0x04A25Cu);                                /* 0x04A256 jsr $3a982.l */
            Gl_03A982(m, r);
            wr16(m, a4 + 0x72u, (uint16_t)r->d[0]);                    /* 0x04A25C move.w d0, $72(a4) */
        }
        push_long(m, r, 0x04A264u);                                    /* 0x04A260 jsr $4ac48(pc) */
        Gl_04AC48(m, r);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0100u;                   /* 0x04A264 move.w #$100, d1 */
        return s_4A2CE(m, r);                                          /* 0x04A268 bra.b $4a2ce */
    }

    wr32(m, a4 + 0x04u, 0x0004A27Eu);                                  /* 0x04A26A move.l #$4a27e, $4(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x04A272 movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    wr32(m, a4 + 0x80u, r->d[0]);                                      /* 0x04A278 movem.l d0-d2, $80(a4) */
    wr32(m, a4 + 0x84u, r->d[1]);
    wr32(m, a4 + 0x88u, r->d[2]);

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | 0xC0u;                         /* 0x04A27E move.b #$c0, d2 */
    if ((uint8_t)r->d[2] != rd8(m, a4 + 0x38u)) {                      /* 0x04A282 cmp.b $38(a4), d2 ; 0x04A286 beq.b $4a2a0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x38u);       /* 0x04A288 move.w $38(a4), d0 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0300u;                   /* 0x04A28C move.w #$300, d1 */
        push_long(m, r, 0x04A296u);                                    /* 0x04A290 jsr $3a982.l */
        Gl_03A982(m, r);
        wr16(m, a4 + 0x38u, (uint16_t)r->d[0]);                        /* 0x04A296 move.w d0, $38(a4) */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x01C0u;                   /* 0x04A29A move.w #$1c0, d1 */
        return s_4A2CE(m, r);                                          /* 0x04A29E bra.b $4a2ce */
    }

    wr32(m, a4 + 0x04u, 0x0004A2B8u);                                  /* 0x04A2A0 move.l #$4a2b8, $4(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);                                     /* 0x04A2A8 movem.l $18(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 1);                       /* 0x04A2AE asr.l #$1, d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 1);                       /* 0x04A2B0 asr.l #$1, d1 */
    wr32(m, a4 + 0x18u, r->d[0]);                                      /* 0x04A2B2 movem.l d0-d1, $18(a4) */
    wr32(m, a4 + 0x1Cu, r->d[1]);

    r->d[0] = rd32(m, a4 + 0x7Cu);                                     /* 0x04A2B8 move.l $7c(a4), d0 */
    r->d[0] += 0x00000800u;                                            /* 0x04A2BC addi.l #$800, d0 */
    if ((int32_t)r->d[0] <= (int32_t)rd32(m, a4 + 0x0Cu))              /* 0x04A2C2 cmp.l $c(a4), d0 ; 0x04A2C6 ble.w $4a54a */
        return -1;                                /* 0x04A54A not translated */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0400u;                       /* 0x04A2CA move.w #$400, d1 */
    return s_4A2CE(m, r);                                              /* 0x04A2CE */
}

/* ROM 0x04A224: countdown +0x60 while the sprite advances, then switch to
 * the 0x04A23E state. */
static int s_4A224(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);                  /* 0x04A224 subq.w #$1, $60(a4) */

    wr16(m, a4 + 0x60u, w);
    if ((w & 0x8000u) == 0u) {                                         /* 0x04A228 bmi.b $4a236 */
        push_long(m, r, 0x04A22Eu);                                    /* 0x04A22A jsr $4ac48(pc) */
        Gl_04AC48(m, r);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0280u;                   /* 0x04A22E move.w #$280, d1 */
        return s_4A2CE(m, r);                                          /* 0x04A232 bra.w $4a2ce */
    }
    wr32(m, a4 + 0x04u, 0x0004A23Eu);                                  /* 0x04A236 move.l #$4a23e, $4(a4) */
    return s_4A23E(m, r);                                              /* falls into 0x04A23E */
}

/* ROM 0x04A1F4: countdown +0x60, then pick the target height +0x74 from the
 * random word A5-0x7F0A and switch to the 0x04A224 state. */
static int s_4A1F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);                  /* 0x04A1F4 subq.w #$1, $60(a4) */

    wr16(m, a4 + 0x60u, w);
    if ((w & 0x8000u) == 0u) {                                         /* 0x04A1F8 bmi.b $4a202 */
        push_long(m, r, 0x04A1FEu);                                    /* 0x04A1FA jsr $4ac48(pc) */
        Gl_04AC48(m, r);
        return tail_4A33A(m, r);                                       /* 0x04A1FE bra.w $4a33a */
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x408000u - 0x7F0Au);   /* 0x04A202 move.b -$7f0a(a5), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x1Fu); /* 0x04A206 andi.b #$1f, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] - 0x10u); /* 0x04A20A subi.b #$10, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0x40u); /* 0x04A20E addi.b #$40, d0 */
    wr8(m, a4 + 0x74u, (uint8_t)r->d[0]);                              /* 0x04A212 move.b d0, $74(a4) */
    wr32(m, a4 + 0x04u, 0x0004A224u);                                  /* 0x04A216 move.l #$4a224, $4(a4) */
    wr16(m, a4 + 0x60u, 0x000Au);                                      /* 0x04A21E move.w #$a, $60(a4) */
    return s_4A224(m, r);                                              /* falls into 0x04A224 */
}

/* ROM 0x04A1BE: hold the approach until the frame +0x43 reaches the target
 * +0x26, then drop in (velocity +0x18/+0x1C = 0 / A5-0x294C, +0x10 = 0x7E00)
 * and switch to 0x04A1F4. */
static int s_4A1BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd8(m, a4 + 0x76u) != 0u)                                      /* 0x04A1BE tst.b $76(a4) ; 0x04A1C2 bne.w $4a33a */
        return tail_4A33A(m, r);

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x43u);            /* 0x04A1C6 moveq #$0, d0 ; 0x04A1C8 move.b $43(a4), d0 */
    if ((int16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0x26u)) < 0)        /* 0x04A1CC cmp.w $26(a4), d0 ; 0x04A1D0 blt.w $4a33a */
        return tail_4A33A(m, r);

    wr32(m, a4 + 0x18u, 0u);                                           /* 0x04A1D4 clr.l $18(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, 0x408000u - 0x294Cu));                 /* 0x04A1D8 move.l -$294c(a5), $1c(a4) */
    wr32(m, a4 + 0x10u, 0x00007E00u);                                  /* 0x04A1DE move.l #$7e00, $10(a4) */
    wr32(m, a4 + 0x04u, 0x0004A1F4u);                                  /* 0x04A1E6 move.l #$4a1f4, $4(a4) */
    wr16(m, a4 + 0x60u, 6u);                                           /* 0x04A1EE move.w #$6, $60(a4) */
    return s_4A1F4(m, r);                                              /* falls into 0x04A1F4 */
}

/* ROM 0x04A126: turn +0x38 toward +0x42 (0x03A982), rotate the velocity by
 * the new angle (0x04B638) and move the object, then the sprite tail.  Once
 * +0x38 already matches it switches to the 0x04A1BE state. */
static int s_4A126(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x42u);            /* 0x04A126 move.b $42(a4), d2 */
    if ((uint8_t)r->d[2] != rd8(m, a4 + 0x38u)) {                      /* 0x04A12A cmp.b $38(a4), d2 ; 0x04A12E beq.w $4a1b6 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x38u);       /* 0x04A132 move.w $38(a4), d0 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0280u;                   /* 0x04A136 move.w #$280, d1 */
        push_long(m, r, 0x04A140u);                                    /* 0x04A13A jsr $3a982.l */
        Gl_03A982(m, r);
        wr16(m, a4 + 0x38u, (uint16_t)r->d[0]);                        /* 0x04A140 move.w d0, $38(a4) */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);        /* 0x04A144 move.b $38(a4), d0 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0040u;                   /* 0x04A148 move.w #$40, d1 */
        push_long(m, r, 0x04A152u);                                    /* 0x04A14C jsr $4b638.l */
        sub_4B638(m, r);
        r->d[0] -= rd32(m, a4 + 0x18u);                                /* 0x04A152 sub.l $18(a4), d0 */
        r->d[1] -= rd32(m, a4 + 0x1Cu);                                /* 0x04A156 sub.l $1c(a4), d1 */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                   /* 0x04A15A asr.l #$4, d0 */
        r->d[1] = (uint32_t)((int32_t)r->d[1] >> 4);                   /* 0x04A15C asr.l #$4, d1 */
        wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);            /* 0x04A15E add.l d0, $18(a4) */
        wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[1]);            /* 0x04A162 add.l d1, $1c(a4) */
        return s_4A166(m, r);                                          /* falls into 0x04A166 */
    }
    wr32(m, a4 + 0x04u, 0x0004A1BEu);                                  /* 0x04A1B6 move.l #$4a1be, $4(a4) */
    return s_4A1BE(m, r);                                              /* falls into 0x04A1BE */
}

/* ROM 0x04A178: damp the velocity while the object is close (both components
 * |v| < 8 after >>4 are zeroed), then move and run the sprite tail. */
static int s_4A178(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x04u, 0x0004A180u);                                  /* 0x04A178 move.l #$4a180, $4(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);                                     /* 0x04A180 movem.l $18(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                       /* 0x04A186 asr.l #$4, d0 */
    if ((int32_t)r->d[0] <= 8 && (int32_t)r->d[0] >= -8)               /* 0x04A188..0x04A196 cmpi.l #$8 / #-$8 */
        r->d[0] = 0u;                                                  /* 0x04A198 clr.l d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 4);                       /* 0x04A19A asr.l #$4, d1 */
    if ((int32_t)r->d[1] <= 8 && (int32_t)r->d[1] >= -8)               /* 0x04A19C..0x04A1AA */
        r->d[1] = 0u;                                                  /* 0x04A1AC clr.l d1 */
    wr32(m, a4 + 0x18u, r->d[0]);                                      /* 0x04A1AE movem.l d0-d1, $18(a4) */
    wr32(m, a4 + 0x1Cu, r->d[1]);
    return s_4A166(m, r);                                              /* 0x04A1B4 bra.b $4a166 */
}

static int s_4A038(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->a[0] = rd32(m, a4 + 0x64u);                                     /* 0x04A038 movea.l $64(a4), a0 */
    r->d[0] &= 0xFFFF0000u;                                            /* 0x04A03C clr.w d0 */
    if ((int16_t)rd16(m, r->a[0]) < 0)                                 /* 0x04A03E tst.w (a0) ; 0x04A040 bpl.b $4a046 */
        r->d[0] |= 1u;                                                 /* 0x04A042 bset.b #$0, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(rd8(m, a4 + 0x41u) & 0x0Fu); /* 0x04A046 move.b $41(a4), d1 ; 0x04A04A andi.b #$f, d1 */
    if ((uint8_t)r->d[1] == 0u) {                                      /* 0x04A04E bne.b $4a05a */
        if ((int16_t)rd16(m, r->a[0] + 4u) < 0)                        /* 0x04A050 tst.w $4(a0) ; 0x04A054 bpl.b $4a05a */
            r->d[0] |= 2u;                                             /* 0x04A056 bset.b #$1, d0 */
    }

    /* 0x04A05A jmp ([$4a060, pc, d0.w*4]): 0x4A0C4 / 0x4A070 / 0x4A094 / 0x4A0AC */
    switch (r->d[0] & 3u) {
    case 0:                                                            /* 0x04A0C4 */
l_4A0C4:
        r->d[0] = rd32(m, a4 + 0x14u);                                 /* 0x04A0C4 move.l $14(a4), d0 */
        r->d[1] = rd32(m, r->a[0]) & 0x7FFFFFFFu;                      /* 0x04A0C8 move.l (a0), d1 ; 0x04A0CA bclr.b #$1f */
        r->d[0] -= r->d[1];                                            /* 0x04A0CC sub.l d1, d0 */
        if ((int32_t)r->d[0] > 0x00001400)                             /* 0x04A0CE cmpi.l #$1400, d0 ; 0x04A0D0 bgt.w $4a166 */
            return s_4A166(m, r);
        goto l_4A11E;                                                  /* 0x04A0D4 bra.b $4a11e */
    case 1:                                                            /* 0x04A070 */
        r->d[0] = rd32(m, a4 + 0x14u);                                 /* 0x04A070 move.l $14(a4), d0 */
        r->d[1] = rd32(m, r->a[0] + 4u) & 0x7FFFFFFFu;                 /* 0x04A074 move.l $4(a0), d1 ; 0x04A078 bclr.b #$1f */
        r->d[0] -= r->d[1];                                            /* 0x04A07C sub.l d1, d0 */
        if ((int32_t)r->d[0] < 0x00000800)                             /* 0x04A07E cmpi.l #$800, d0 ; 0x04A084 blt.b $4a0d6 */
            goto l_4A0D6;
        if ((int32_t)r->d[0] > 0x00001400)                             /* 0x04A086 cmpi.l #$1400, d0 ; 0x04A08C bgt.w $4a166 */
            return s_4A166(m, r);
        goto l_4A11E;                                                  /* 0x04A090 bra.w $4a11e */
    case 2:                                                            /* 0x04A094 */
        r->d[0] = rd32(m, a4 + 0x14u);                                 /* 0x04A094 move.l $14(a4), d0 */
        r->d[1] = rd32(m, r->a[0] + 4u) & 0x7FFFFFFFu;                 /* 0x04A098 move.l $4(a0), d1 ; 0x04A09C bclr.b #$1f */
        r->d[0] -= r->d[1];                                            /* 0x04A0A0 sub.l d1, d0 */
        if ((int32_t)r->d[0] >= 0x00000800)                            /* 0x04A0A2 cmpi.l #$800, d0 ; 0x04A0A8 bge.b $4a0fa */
            goto l_4A0FA;
        goto l_4A0C4;                                                  /* 0x04A0AA bra.b $4a0c4 */
    default:                                                           /* 0x04A0AC */
        r->d[0] = rd32(m, a4 + 0x14u);                                 /* 0x04A0AC move.l $14(a4), d0 */
        r->d[1] = rd32(m, r->a[0] + 4u) & 0x7FFFFFFFu;                 /* 0x04A0B0 move.l $4(a0), d1 ; 0x04A0B4 bclr.b #$1f */
        r->d[0] -= r->d[1];                                            /* 0x04A0B8 sub.l d1, d0 */
        if ((int32_t)r->d[0] < 0x00000800)                             /* 0x04A0BA cmpi.l #$800, d0 ; 0x04A0C0 blt.b $4a0d6 */
            goto l_4A0D6;
        goto l_4A0FA;                                                  /* 0x04A0C2 bra.b $4a0fa */
    }

l_4A0D6:
    wr32(m, a4 + 0x04u, 0x0004A0DEu);                                  /* 0x04A0D6 move.l #$4a0de, $4(a4) */
    r->a[0] = rd32(m, a4 + 0x64u);                                     /* 0x04A0DE movea.l $64(a4), a0 */
    r->d[0] = rd32(m, a4 + 0x14u);                                     /* 0x04A0E2 move.l $14(a4), d0 */
    r->d[1] = rd32(m, r->a[0]) & 0x7FFFFFFFu;                          /* 0x04A0E6 move.l (a0), d1 ; 0x04A0E8 bclr.b #$1f */
    r->d[0] -= r->d[1];                                                /* 0x04A0EC sub.l d1, d0 */
    if (r->d[0] > 0x00001400u)                                         /* 0x04A0EE cmpi.l #$1400, d0 ; 0x04A0F4 bhi.b $4a166 */
        return s_4A166(m, r);
    return s_4A178(m, r);                                              /* 0x04A0F6 bra.w $4a178 */

l_4A0FA:
    wr32(m, a4 + 0x04u, 0x0004A102u);                                  /* 0x04A0FA move.l #$4a102, $4(a4) */
    r->a[0] = rd32(m, a4 + 0x64u);                                     /* 0x04A102 movea.l $64(a4), a0 */
    r->d[0] = rd32(m, a4 + 0x14u);                                     /* 0x04A106 move.l $14(a4), d0 */
    r->d[1] = rd32(m, r->a[0] + 4u) & 0x7FFFFFFFu;                     /* 0x04A10A move.l $4(a0), d1 ; 0x04A10E bclr.b #$1f */
    r->d[0] -= r->d[1];                                                /* 0x04A112 sub.l d1, d0 */
    if (r->d[0] > 0x00001400u)                                         /* 0x04A114 cmpi.l #$1400, d0 ; 0x04A11A bhi.b $4a166 */
        return s_4A166(m, r);
    return s_4A178(m, r);                                              /* 0x04A11C bra.b $4a178 */

l_4A11E:
    wr32(m, a4 + 0x04u, 0x0004A126u);                                  /* 0x04A11E move.l #$4a126, $4(a4) */
    return s_4A126(m, r);                                              /* falls into 0x04A126 */
}

/* ROM 0x047DEA: build a sprite script record at (A3): the queue routine from
 * the long table 0x47ECC (index D1.w), the record at 0x47EEC (index D0.w)
 * copied as a long + a word, and A0 = the cursor just past that word. */
static void sub_47DEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a0;

    wr16(m, a3, 0xFFFFu);                                              /* 0x047DEA move.w #$ffff, (a3) */
    wr32(m, a3 + 0x0Cu,
         rd32(m, 0x00047ECCu + (uint32_t)(int32_t)(int16_t)r->d[1] * 4u)); /* 0x047DEE move.l $dc(a16,d1.w*4), $c(a3) */
    a0 = rd32(m, 0x00047EECu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u); /* 0x047DF6 movea.l $f4(a16,d0.w*4), a0 */
    r->a[0] = a0;
    wr32(m, a3 + 0x08u, rd32(m, a0));                                  /* 0x047DFC move.l (a0)+, $8(a3) */
    a0 += 4u;
    wr16(m, a3 + 0x02u, rd16(m, a0));                                  /* 0x047E00 move.w (a0)+, $2(a3) */
    a0 += 2u;
    wr32(m, a3 + 0x04u, a0);                                           /* 0x047E04 move.l a0, $4(a3) */
    r->a[0] = a0;
    r->a[7] += 4u;                                                     /* 0x047E08 rts */
}

int Gl_049F54(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t b;

    wr16(m, a4 + 0x3Au, 0xFFFFu);                                      /* 0x049F54 move.w #$ffff, $3a(a4) */
    r->d[0] = 0x00001400u;                                             /* 0x049F5A move.l #$1400, d0 */
    wr32(m, a4 + 0x28u, r->d[0]);                                      /* 0x049F60 move.l d0, $28(a4) */
    wr32(m, a4 + 0x2Cu, r->d[0]);                                      /* 0x049F64 move.l d0, $2c(a4) */
    wr8(m, a4 + 0x38u, 0xC0u);                                         /* 0x049F68 move.b #$c0, $38(a4) */
    wr8(m, a4 + 0x72u, rd8(m, a4 + 0x42u));                            /* 0x049F6E move.b $42(a4), $72(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x049F74 movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    wr32(m, a4 + 0x80u, r->d[0]);                                      /* 0x049F7A movem.l d0-d2, $80(a4) */
    wr32(m, a4 + 0x84u, r->d[1]);
    wr32(m, a4 + 0x88u, r->d[2]);
    wr8(m, a4 + 0x76u, 0u);                                            /* 0x049F80 sf.b $76(a4) */
    wr8(m, a4 + 0x77u, 0u);                                            /* 0x049F84 sf.b $77(a4) */
    wr32(m, a4 + 0x18u, 0u);                                           /* 0x049F88 clr.l $18(a4) */
    wr32(m, a4 + 0x1Cu, 0u);                                           /* 0x049F8C clr.l $1c(a4) */
    r->d[0] = 2u;                                                      /* 0x049F90 moveq #$2, d0 */
    r->d[1] = 6u;                                                      /* 0x049F92 moveq #$6, d1 */
    r->a[3] = a4 + 0x00A0u;                                            /* 0x049F94 lea.l $a0(a4), a3 */
    push_long(m, r, 0x049F9Eu);                                        /* 0x049F98 jsr $47dea.l */
    sub_47DEA(m, r);
    wr16(m, a4 + 0x36u, 0x0068u);                                      /* 0x049F9E move.w #$68, $36(a4) */
    wr32(m, a4 + 0x7Cu, 0x00006800u);                                  /* 0x049FA4 move.l #$6800, $7c(a4) */
    wr16(m, a4 + 0x60u, 0x005Au);                                      /* 0x049FAC move.w #$5a, $60(a4) */

    b = rd8(m, a4 + 0x40u);                                            /* 0x049FB2 move.b $40(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b == 0u)                                                       /* 0x049FB6 beq.b $49fde */
        goto l_49FDE;
    if (b == 1u)                                                       /* 0x049FB8 cmpi.b #$1, d0 ; 0x049FBC beq.w $4a54a */
        return -1;                                /* 0x04A54A not translated */
    if (b != 2u) {                                                     /* 0x049FC0 cmpi.b #$2, d0 ; 0x049FC4 beq.b $49fd0 */
        if (rd16(m, 0x408000u - 0x5CF0u) >= 0x000Cu)                   /* 0x049FC6 cmpi.w #$c, -$5cf0(a5) ; 0x049FCC bcc.w $4a54a */
            return -1;                            /* 0x04A54A not translated */
    }
    if (rd16(m, 0x0040E20Eu) <= 0x0002u)                               /* 0x049FD0 cmpi.w #$2, $620e(a5) ; 0x049FD6 bls.w $4a54a */
        return -1;                                /* 0x04A54A not translated */
    wr16(m, a4, 0u);                                                   /* 0x049FDA clr.w (a4) */
    r->a[7] += 4u;                                                     /* 0x049FDC rts */
    return 0;

l_49FDE:
    wr16(m, a4 + 0x36u, 0x00BCu);                                      /* 0x049FDE move.w #$bc, $36(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x02u);           /* 0x049FE4 move.w $2(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint16_t)r->d[0] & 0x000Fu);  /* 0x049FE8 andi.w #$f, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] << 3); /* 0x049FEC lsl.w #$3, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)r->d[0]); /* 0x049FEE neg.w d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x0050u); /* 0x049FF0 addi.w #$50, d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x049FF4 ext.l d0 */
    r->d[0] = r->d[0] << 7;                                            /* 0x049FF6 asl.l #$7, d0 */
    wr32(m, a4 + 0x7Cu, r->d[0]);                                      /* 0x049FF8 move.l d0, $7c(a4) */

    r->a[0] = 0x0040E8E6u;                                             /* 0x049FFC lea.l $68e6(a5), a0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x41u);            /* 0x04A000 move.b $41(a4), d0 */
    if (((uint8_t)r->d[0] & 0x10u) != 0u)                              /* 0x04A004 btst.b #$4, d0 ; 0x04A008 beq.b $4a00e */
        r->a[0] += 0x10u;                                              /* 0x04A00A lea.l $10(a0), a0 */
    r->d[0] &= 0x00000001u;                                            /* 0x04A00E andi.l #$1, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] << 1); /* 0x04A014 add.w d0, d0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 4u;     /* 0x04A016 lea.l (a0,d0.w*4), a0 */
    if ((int16_t)rd16(m, r->a[0]) < 0)                                 /* 0x04A01A tst.w (a0) ; 0x04A01C bmi.w $4aa0e */
        return -1;                                /* 0x04AA0E not translated */
    wr32(m, a4 + 0x64u, r->a[0]);                                      /* 0x04A020 move.l a0, $64(a4) */
    wr32(m, a4 + 0x04u, 0x0004A038u);                                  /* 0x04A024 move.l #$4a038, $4(a4) */
    wr32(m, a4 + 0x18u, 0u);                                           /* 0x04A02C clr.l $18(a4) */
    wr32(m, a4 + 0x1Cu, 0xFFFFFE80u);                                  /* 0x04A030 move.l #$fffffe80, $1c(a4) */
    return s_4A038(m, r);                                              /* falls into 0x04A038 */
}
