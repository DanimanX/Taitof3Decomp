/* ROM 0x04A23E: shared "approach" state of the 0x4A038/0x4A126/0x4A1BE/0x4A224
 * object family: turn +0x72 toward the target angle +0x74, advance the script
 * sprite (0x04AC48), then run the vertical-approach tail 0x04A2CE.  When the
 * vertical speed +0x10 has already run out it damps the velocity +0x18/+0x1C
 * and switches to the sub-state 0x04A27E instead. */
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

/* ROM 0x04B638: rotate the vector (D1.w, D0.w) by the angle D0.b.
 * D0 = ((D1.w * sin[D0.b]) << 2 >> 16) sign-extended, D1 likewise with cos. */
static void sub_4B638(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d2b;
    uint16_t d3w;

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)r->d[0];              /* 0x04B638 move.b d0, d2 */
    d2b = (uint8_t)r->d[0];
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

/* ROM 0x04A33A: common tail of the 0x4A0xx states.  Tally the collision
 * layers (0x030798 -> D1), subtract D1 from the energy +0x36 (death at
 * 0x04A46A when it goes negative), queue the two sprite primitives around
 * 0xC1078/0xC10D8, then run the hit test 0x03058A and set the "hit" byte
 * +0x76 when a locked-on layer is present. */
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
    /* 0x04A3CE: alternate projection from the world Y +0x14 (0x02A12C not
     * translated) */
    return -1;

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

/* ROM 0x04A2CE: integrate the velocity +0x18/+0x1C toward the vector (D1.w,
 * D0.b rotated), add it to the position, then drive the vertical speed +0x10
 * (clamped to 0x80..0x2C0) and fall into the 0x04A33A tail. */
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

int Gl_04A23E(const f3mem_t *m, f3regs_t *r)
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
