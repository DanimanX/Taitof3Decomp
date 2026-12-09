/* ROM 0x07AB36: second home-missile state machine (the "dive" variant): after
 * 0x18 idle frames it drops toward the target slab, picks the launch angle
 * from 0x0AFA4, steers with sin/cos at A4+0x38 and queues a 0x02DB44 sprite
 * every frame; clr.w (A4) when the projection leaves the screen. */
#include "gl_auto.h"

/* ROM 0x009E4E / 0x009E5E: D0 = sign-extended word table entry (0x9EF6 sine,
 * 0x9F76 cosine) for the byte index in D0. */
static void sGl_TableWord(const f3mem_t *m, f3regs_t *r, uint32_t base)
{
    uint8_t idx = (uint8_t)r->d[0];                      /* 0x009E52 andi.w #$ff,d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)               /* 0x009E56 / 0x009E5A */
          rd16(m, base + 2u * (uint32_t)idx);
    r->a[7] += 4u;                                       /* 0x009E5C / 0x009E6C rts */
}

/* ROM 0x03A8EA: A1 = target record for the object at A4 (scroll group at
 * A5-0x34EC / A5-0x33EC, or the nearer of A5-0x34E4 / A5-0x33E4 with both mode
 * bits set); also loads the object position into D0/D1 and the mode into D4. */
static int sGl_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint8_t b;

    r->d[0] = rd32(m, r->a[4] + 0x08u);                  /* 0x03A8EA movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, r->a[4] + 0x0Cu);
    b = rd8(m, a5 - 0x34EEu);                            /* 0x03A8F0 move.b -$34ee(a5),d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | b;
    if (b == 0u) {                                       /* 0x03A8F4 beq.b $3a92a */
        r->a[1] = a5 - 0x34ECu;                          /* 0x03A92A lea.l -$34ec(a5),a1 */
        r->a[7] = sp + 4u;                               /* 0x03A92E rts */
        return 0;
    }
    if ((b & 0x02u) == 0u) {                             /* 0x03A8F6 btst.b #$1 ; 0x03A8FA beq */
        r->a[1] = a5 - 0x34ECu;
        r->a[7] = sp + 4u;
        return 0;
    }
    if ((b & 0x01u) == 0u) {                             /* 0x03A8FC btst.b #$0 ; 0x03A900 beq */
        r->a[1] = a5 - 0x33ECu;                          /* 0x03A930 */
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x03A902 movem.l d0-d1,-(a7) ; 0x03A906 movem.l -$34e4(a5),d2-d3 */
    r->a[7] = sp - 8u;
    wr32(m, sp - 8u, r->d[0]);
    wr32(m, sp - 4u, r->d[1]);
    r->d[2] = rd32(m, a5 - 0x34E4u);
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0003A912u);                        /* 0x03A90C jsr $b7b6.l */
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)r->d[1]; /* 0x03A912 move.w d1,d4 */
    r->d[0] = rd32(m, sp - 8u);                          /* 0x03A914 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, sp - 4u);
    r->a[7] = sp;
    r->d[2] = rd32(m, a5 - 0x33E4u);                     /* 0x03A918 movem.l -$33e4(a5),d2-d3 */
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0003A924u);                        /* 0x03A91E jsr $b7b6.l */
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] <= (uint16_t)r->d[4]) {        /* 0x03A924 cmp.w d4,d1 ; 0x03A926 bls */
        r->a[1] = a5 - 0x33ECu;                          /* 0x03A930 */
    } else {
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)r->d[4]; /* 0x03A928 move.w d4,d1 */
        r->a[1] = a5 - 0x34ECu;                          /* 0x03A92A */
    }
    r->a[7] = sp + 4u;                                   /* 0x03A934 rts */
    return 0;
}

/* ROM 0x0424AE: spawn a 0x18-slot object (0x3A51A) with the point (D0,D1),
 * store A4 into its +0x60 and the offset of (D0,D1) from A4's position into
 * +0x64/+0x68; returns 1 when the slot was taken, 0 otherwise. */
static int sGl_0424AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    r->a[7] = sp - 24u;                                  /* 0x0424AE movem.l d0-d4/a1,-(a7) */
    wr32(m, sp - 24u, r->d[0]);
    wr32(m, sp - 20u, r->d[1]);
    wr32(m, sp - 16u, r->d[2]);
    wr32(m, sp - 12u, r->d[3]);
    wr32(m, sp - 8u, r->d[4]);
    wr32(m, sp - 4u, r->a[1]);

    if (rd8(m, a5 - 0x34EFu) & 0x03u) {                  /* 0x0424B2 move.b ; 0x0424B6 andi.b #$3 ; beq */
        r->d[2] = 0u;                                    /* 0x0424BC clr.l d2 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0004u;     /* 0x0424BE move.w #$4,d3 */
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | 0x0001u;     /* 0x0424C2 move.b #$1,d4 */
        push_long(m, r, 0x000424CCu);                    /* 0x0424C6 jsr $3a51a.l */
        /* 0x0424CC beq.b $424e4 (0x0424C6 no capture reaches it yet, not
         * counted: 0x03A51A is not translated) */
        return -1;
    }

    r->d[0] = rd32(m, sp - 24u);                         /* 0x0424E4 movem.l (a7)+,d0-d4/a1 */
    r->d[1] = rd32(m, sp - 20u);
    r->d[2] = rd32(m, sp - 16u);
    r->d[3] = rd32(m, sp - 12u);
    r->d[4] = rd32(m, sp - 8u);
    r->a[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                                   /* 0x0424E8 rts */
    return 0;
}

int Gl_07AB36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0, d1;
    uint16_t w;
    uint8_t b;

    wr16(m, a4 + 0x46u, 0x0028u);                        /* 0x07AB36 move.w #$28,$46(a4) */
    if (rd8(m, a4 + 0x40u) != 0u)                        /* 0x07AB3C tst.b $40(a4) ; beq */
        wr16(m, a4 + 0x46u, 0x0038u);                    /* 0x07AB42 move.w #$38,$46(a4) */
    wr32(m, a4 + 0x28u, 0x00000D00u);                    /* 0x07AB48 */
    wr32(m, a4 + 0x2Cu, 0x00000E00u);                    /* 0x07AB50 */
    wr16(m, a4 + 0x36u, 0x0008u);                        /* 0x07AB58 */
    wr32(m, a4 + 0x18u, 0u);                             /* 0x07AB5E clr.l $18(a4) */
    wr32(m, a4 + 0x20u, 0u);                             /* 0x07AB62 clr.l $20(a4) */
    wr32(m, a4 + 0x10u, 0u);                             /* 0x07AB66 clr.l $10(a4) */
    wr16(m, a4 + 0x3Au, 0xFFFFu);                        /* 0x07AB6A move.w #$ffff,$3a(a4) */
    wr32(m, a4 + 0x70u, 0x000C0E86u);                    /* 0x07AB70 move.l #$c0e86,$70(a4) */
    wr32(m, a4 + 0x0Cu, 0x0000B400u);                    /* 0x07AB78 move.l #$b400,$c(a4) */
    wr32(m, a4 + 0x1Cu, 0xFFFFFEE0u);                    /* 0x07AB80 move.l #$fffffee0,$1c(a4) */
    wr8(m, a4 + 0xA2u, 0u);                              /* 0x07AB88 sf.b $a2(a4) */
    wr32(m, a4 + 0xA4u, 0x00030000u);                    /* 0x07AB8C move.l #$30000,$a4(a4) */
    wr16(m, a4 + 0xA0u, 0x0018u);                        /* 0x07AB94 move.w #$18,$a0(a4) */
    wr32(m, a4 + 0x04u, 0x0007ABA2u);                    /* 0x07AB9A move.l #$7aba2,$4(a4) */

    /* 0x07ABA2 */
    w = (uint16_t)(rd16(m, a4 + 0xA0u) - 1u);            /* 0x07ABA2 subq.w #$1,$a0(a4) */
    wr16(m, a4 + 0xA0u, w);
    if ((int16_t)w >= 0)                                 /* 0x07ABA6 bpl.b $7ac08 */
        goto lAC08;

    d0 = rd32(m, a4 + 0xA4u);                            /* 0x07ABA8 move.l $a4(a4),d0 */
    d0 = (uint32_t)((int32_t)d0 >> 3);                   /* 0x07ABAC asr.l #$3,d0 */
    wr32(m, a4 + 0xA4u, rd32(m, a4 + 0xA4u) - d0);       /* 0x07ABAE sub.l d0,$a4(a4) */
    if (rd32(m, a4 + 0xA4u) <= 0x00000400u)              /* 0x07ABB2 cmpi.l #$400,$a4(a4) ; 0x07ABBA bls */
        goto lAC1A;
    if ((int8_t)rd8(m, a4 + 0xA2u) < 0)                  /* 0x07ABBC tst.b $a2(a4) ; bmi */
        goto lAC08;
    if (rd32(m, a4 + 0xA4u) > 0x00002800u)               /* 0x07ABC2 cmpi.l #$2800 ; 0x07ABCA bhi */
        goto lAC08;
    wr8(m, a4 + 0xA2u, 0xFFu);                           /* 0x07ABCC st.b $a2(a4) */

    w = (uint16_t)(rd16(m, r->a[5] - 0x5CF0u) + 0x0038u); /* 0x07ABD0 move.w ; 0x07ABD4 addi.w #$38 */
    w = (uint16_t)(w << 8);                              /* 0x07ABD8 lsl.w #$8,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | w;
    r->d[4] &= 0x0000FF00u;                              /* 0x07ABDA andi.l #$ff00,d4 */
    r->d[4] |= 0x00000001u;                              /* 0x07ABE0 ori.b #$1,d4 */
    r->d[0] = rd32(m, a4 + 0x08u) - 0x00000800u;         /* 0x07ABE4 movem.l ; 0x07ABEA subi.l #$800,d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu) - 0x00000800u;         /* 0x07ABF0 subi.l #$800,d1 */
    push_long(m, r, 0x0007ABFCu);                        /* 0x07ABF6 jsr $424ae.l */
    if (sGl_0424AE(m, r) < 0)
        return -1;
    r->d[0] += 0x00001000u;                              /* 0x07ABFC addi.l #$1000,d0 */
    push_long(m, r, 0x0007AC08u);                        /* 0x07AC02 jsr $424ae.l */
    if (sGl_0424AE(m, r) < 0)
        return -1;

lAC08:
    d0 = rd32(m, a4 + 0x1Cu);                            /* 0x07AC08 move.l $1c(a4),d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);       /* 0x07AC0C add.l d0,$c(a4) */
    wr16(m, a4 + 0x74u, rd16(m, a4 + 0xA4u));            /* 0x07AC10 move.w $a4(a4),$74(a4) */
    goto lADA8;                                          /* 0x07AC16 bra.w $7ada8 */

lAC1A:
    wr32(m, a4 + 0x70u, 0x000C0E5Cu);                    /* 0x07AC1A move.l #$c0e5c,$70(a4) */
    push_long(m, r, 0x0007AC28u);                        /* 0x07AC22 jsr $3a8ea.l */
    if (sGl_03A8EA(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, a4 + 0x08u);                       /* 0x07AC28 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, r->a[1] + 0x08u);                  /* 0x07AC2E movem.l $8(a1),d2-d3 */
    r->d[3] = rd32(m, r->a[1] + 0x0Cu);
    push_long(m, r, 0x0007AC3Au);                        /* 0x07AC34 jsr $afa4.l */
    if (Gl_00AFA4(m, r) < 0)
        return -1;

    b = (uint8_t)((uint8_t)r->d[0] - 0xC0u);             /* 0x07AC3A subi.b #$c0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if ((int8_t)b < 0) {                                 /* 0x07AC3E bmi.b $7ac56 */
        b = (uint8_t)(b - 0x0Cu);                        /* 0x07AC56 subi.b #$c,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if (b > 0xF0u)                                   /* 0x07AC5A cmpi.b #$f0 ; 0x07AC5E bls */
            b = 0xF0u;                                   /* 0x07AC60 moveq #$f0,d0 */
        if (b < 0xD8u)                                   /* 0x07AC62 cmpi.b #$d8 ; 0x07AC66 bcc */
            b = 0xD8u;                                   /* 0x07AC68 moveq #$d8,d0 */
    } else {
        b = (uint8_t)(b + 0x0Cu);                        /* 0x07AC40 addi.b #$c,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if (b < 0x10u)                                   /* 0x07AC44 cmpi.b #$10 ; 0x07AC48 bcc */
            b = 0x10u;                                   /* 0x07AC4A moveq #$10,d0 */
        if (b > 0x28u)                                   /* 0x07AC4C cmpi.b #$28 ; 0x07AC50 bls */
            b = 0x28u;                                   /* 0x07AC52 moveq #$28,d0 */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;

    wr32(m, a4 + 0xA4u, 0x00028000u);                    /* 0x07AC6A move.l #$28000,$a4(a4) */
    if ((int8_t)b >= 0)                                  /* 0x07AC72 tst.b d0 ; bmi */
        wr32(m, a4 + 0xA4u, 0x00048000u);                /* 0x07AC76 move.l #$48000,$a4(a4) */

    w = (uint16_t)((rd16(m, r->a[5] - 0x5CF0u) >> 1) + 0x0026u); /* 0x07AC7E..0x07AC84 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | w;
    b = (uint8_t)(b + 0xC0u);                            /* 0x07AC88 addi.b #$c0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | b;               /* 0x07AC8C move.w d0,d2 */
    push_long(m, r, 0x0007AC94u);                        /* 0x07AC8E jsr $9e5e.l */
    sGl_TableWord(m, r, 0x00009F76u);
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] *   /* 0x07AC94 muls.w d1,d0 */
                         (int32_t)(int16_t)r->d[1]);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);         /* 0x07AC96 asr.l #$8,d0 */
    wr32(m, a4 + 0xB0u, r->d[0]);                        /* 0x07AC98 move.l d0,$b0(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[2]; /* 0x07AC9C move.w d2,d0 */
    push_long(m, r, 0x0007ACA4u);                        /* 0x07AC9E jsr $9e4e.l */
    sGl_TableWord(m, r, 0x00009EF6u);
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] *   /* 0x07ACA4 muls.w d1,d0 */
                         (int32_t)(int16_t)r->d[1]);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);         /* 0x07ACA6 asr.l #$8,d0 */
    wr32(m, a4 + 0xB4u, r->d[0]);                        /* 0x07ACA8 move.l d0,$b4(a4) */

    w = (uint16_t)((rd16(m, a4 + 0x02u) & 0x000Fu) << 8); /* 0x07ACAC..0x07ACB4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, a4 + 0xA8u, w);                              /* 0x07ACB6 move.w d0,$a8(a4) */
    wr16(m, a4 + 0xA0u, 0x0010u);                        /* 0x07ACBA move.w #$10,$a0(a4) */
    wr32(m, a4 + 0x04u, 0x0007ACC8u);                    /* 0x07ACC0 move.l #$7acc8,$4(a4) */

    /* 0x07ACC8 */
    w = (uint16_t)(rd16(m, a4 + 0xA0u) - 1u);            /* 0x07ACC8 subq.w #$1,$a0(a4) */
    wr16(m, a4 + 0xA0u, w);
    if (w != 0u)                                         /* 0x07ACCC bne.b $7ad06 */
        goto lAD06;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x00C0u;         /* 0x07ACCE move.b #$c0,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0010u;         /* 0x07ACD2 move.w #$10,d1 */
    r->d[2] = 0x00010000u;                               /* 0x07ACD6 move.l #$10000,d2 */
    push_long(m, r, 0x0007ACE2u);                        /* 0x07ACDC jsr $3d370.l */
    if (Gl_03D370(m, r) < 0)
        return -1;
    d0 = rd32(m, a4 + 0xB0u) + 0x00000600u;              /* 0x07ACE2 / 0x07ACE6 */
    if (d0 <= 0x00000C00u)                               /* 0x07ACEC cmpi.l #$c00 ; 0x07ACF2 bls */
        goto lAD06;
    d0 = 0x00010000u;                                    /* 0x07ACF4 move.l #$10000,d0 */
    if ((int32_t)rd32(m, a4 + 0xB0u) < 0)                /* 0x07ACFA tst.l $b0(a4) ; bpl */
        d0 = 0xFFFF0000u;                                /* 0x07AD00 neg.l d0 */
    wr32(m, a4 + 0xA4u, rd32(m, a4 + 0xA4u) + d0);       /* 0x07AD02 add.l d0,$a4(a4) */

lAD06:
    if ((int16_t)rd16(m, a4 + 0xA0u) >= 0) {             /* 0x07AD06 tst.w $a0(a4) ; bmi */
        d0 = rd32(m, a4 + 0x1Cu);                        /* 0x07AD0C move.l $1c(a4),d0 */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);   /* 0x07AD10 add.l d0,$c(a4) */
        goto lAD9E;                                      /* 0x07AD14 bra.w $7ad9e */
    }

    d0 = rd32(m, a4 + 0xB0u);                            /* 0x07AD18 */
    d1 = rd32(m, a4 + 0x18u);
    d0 -= d1;
    d0 = (uint32_t)((int32_t)d0 >> 7);                   /* 0x07AD22 asr.l #$7,d0 */
    d1 += d0;
    wr32(m, a4 + 0x18u, d1);                             /* 0x07AD26 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d1);       /* 0x07AD2A */
    d0 = rd32(m, a4 + 0xB4u);                            /* 0x07AD2E */
    d1 = rd32(m, a4 + 0x1Cu);
    d0 -= d1;
    d0 = (uint32_t)((int32_t)d0 >> 6);                   /* 0x07AD38 asr.l #$6,d0 */
    d1 += d0;
    wr32(m, a4 + 0x1Cu, d1);                             /* 0x07AD3C */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);       /* 0x07AD40 */

    w = (uint16_t)(((rd16(m, r->a[5] - 0x5CF0u) << 4) + 0x0100u) & 0xFFFFu); /* 0x07AD44..0x07AD4A */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    w = (uint16_t)((uint16_t)rd16(m, a4 + 0xA8u) - w);   /* 0x07AD4E sub.w d0,d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | w;
    wr16(m, a4 + 0xA8u, w);                              /* 0x07AD54 */
    if ((int16_t)w >= 0)                                 /* 0x07AD58 bpl.b $7ad9e */
        goto lAD9E;

    wr16(m, a4 + 0xA8u, 0x0C00u);                        /* 0x07AD5A move.w #$c00,$a8(a4) */
    push_long(m, r, 0x0007AD66u);                        /* 0x07AD60 jsr $3a8ea.l */
    if (sGl_03A8EA(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, a4 + 0x08u);                       /* 0x07AD66 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, r->a[1] + 0x08u);                  /* 0x07AD6C movem.l $8(a1),d2-d3 */
    r->d[3] = rd32(m, r->a[1] + 0x0Cu);
    push_long(m, r, 0x0007AD78u);                        /* 0x07AD72 jsr $a6c2.l */
    if (Gl_00A6C2(m, r) < 0)
        return -1;
    b = (uint8_t)((uint8_t)r->d[0] - 0x2Cu);             /* 0x07AD78 subi.b #$2c,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b > 0x28u)                                       /* 0x07AD7C cmpi.b #$28 ; 0x07AD80 bhi */
        goto lAD9E;
    if ((uint16_t)r->d[1] <= 0x0078u)                    /* 0x07AD82 cmpi.w #$78,d1 ; 0x07AD86 bls */
        goto lAD9E;
    r->d[0] = rd32(m, a4 + 0x08u);                       /* 0x07AD88 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[4] = 0x00010000u;                               /* 0x07AD8E move.l #$10000,d4 */
    r->a[0] = a4 + 0x08u;                                /* 0x07AD94 lea $8(a4),a0 */
    push_long(m, r, 0x0007AD9Eu);                        /* 0x07AD98 jsr $3c6b8.l */
    if (Gl_03C6B8(m, r) < 0)
        return -1;

lAD9E:
    wr16(m, a4 + 0x74u, rd16(m, a4 + 0xA4u));            /* 0x07AD9E move.w $a4(a4),$74(a4) */

lADA8:
    push_long(m, r, 0x0007ADAEu);                        /* 0x07ADA8 jsr $25632.l */
    if (Gl_025632(m, r) < 0)
        return -1;
    w = (uint16_t)r->d[1];                               /* 0x07ADAE move.w d1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if (w != 0u) {                                       /* 0x07ADB0 beq.b $7adca */
        w &= 0x3FFFu;                                    /* 0x07ADB2 andi.w #$3fff,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        w = (uint16_t)(rd16(m, a4 + 0x36u) - w);         /* 0x07ADB6 sub.w d0,$36(a4) */
        wr16(m, a4 + 0x36u, w);
        if ((int16_t)w < 0)                              /* 0x07ADBA bmi.w $7ae14 */
            goto lAE14;
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)            /* 0x07ADBE tst.w $3a ; 0x07ADC2 bpl */
            wr16(m, a4 + 0x3Au, 0x0001u);                /* 0x07ADC4 move.w #$1,$3a(a4) */
    }

    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x74u); /* 0x07ADCA move.w $74(a4),d5 */
    r->a[0] = rd32(m, a4 + 0x70u);                       /* 0x07ADCE movea.l $70(a4),a0 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x07ADD2 move.w $46(a4),d3 */
    w = (uint16_t)rd16(m, a4 + 0x3Au);                   /* 0x07ADD6 move.w $3a(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if ((int16_t)w >= 0) {                               /* 0x07ADDA bmi.b $7ade6 */
        w = (uint16_t)(w - 1u);                          /* 0x07ADDC subq.w #$1,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        wr16(m, a4 + 0x3Au, w);                          /* 0x07ADDE move.w d0,$3a(a4) */
        if ((int16_t)w >= 0)                             /* 0x07ADE2 bmi.b $7ade6 */
            r->d[3] = 0x00000002u;                       /* 0x07ADE4 moveq #$2,d3 */
    }
    r->d[0] = rd32(m, a4 + 0x08u);                       /* 0x07ADE6 move.l $8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                       /* 0x07ADEA move.l $c(a4),d1 */
    push_long(m, r, 0x0007ADF4u);                        /* 0x07ADEE jsr $2db44.l */
    if (Gl_02DB44(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);              /* 0x07ADF4 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    w = (uint16_t)((uint16_t)r->d[0] + 0x0090u);         /* 0x07ADFA */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if (w > 0x0120u)                                     /* 0x07ADFE cmpi.w #$120 ; 0x07AE02 bhi */
        goto lAE36;
    w = (uint16_t)((uint16_t)r->d[1] + 0x00B8u);         /* 0x07AE06 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | w;
    if (w > 0x0170u)                                     /* 0x07AE0A cmpi.w #$170 ; 0x07AE0E bhi */
        goto lAE36;
    r->a[7] = sp + 4u;                                   /* 0x07AE12 rts */
    return 0;

lAE14:
    r->d[0] = 0x00000300u;                               /* 0x07AE14 move.l #$300,d0 */
    push_long(m, r, 0x0007AE1Au);                        /* 0x07AE1A jsr $1f24.l */
    if (Gl_001F24(m, r) < 0)
        return -1;
    push_long(m, r, 0x0007AE20u);                        /* 0x07AE20 jsr $27cae.l */
    if (Gl_027CAE(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x4732u,                          /* 0x07AE26 addq.w #$1,-$4732(a5) */
         (uint16_t)(rd16(m, r->a[5] - 0x4732u) + 1u));
    r->d[4] = 1u;                                        /* 0x07AE2A moveq #$1,d4 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | 0x00C0u;         /* 0x07AE2C move.b #$c0,d6 */
    /* 0x07AE30 jmp $3b000.l tail call (0x07AE30 no capture reaches it yet,
     * not counted; 0x03B000 is not translated) */
    return -1;

lAE36:
    wr16(m, a4, 0u);                                     /* 0x07AE36 clr.w (a4) */
    r->a[7] = sp + 4u;                                   /* 0x07AE38 rts */
    return 0;
}
