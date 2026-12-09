/* ROM 0x07A760: home-missile state machine for the object at A4 (a "seeker"
 * that coasts 0x30 frames, then flies to its stored target): initialise the
 * speed/dwell fields, pick the scroll group, then per frame steer with
 * sin/cos of A4+0x38, spawn the sprite through 0x2DA84 and kill the object
 * (clr.w (A4)) when the projection leaves the screen or the range runs out. */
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

/* ROM 0x03A8EA: A1 = target record for the object at A4: the scroll group at
 * A5-0x34EC or A5-0x33EC, or (with both mode bits set) whichever of the two
 * A5-0x34E4 / A5-0x33E4 candidates is nearer. Also loads A4's position into
 * D0/D1 and the mode byte into D4. */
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

/* ROM 0x03C830: picks the 0x3C59C phase-table entry for the object's scroll
 * row (D4 selects one of 16 rows) and, unless A5-0x34EF is clear, stores the
 * sin/cos pair scaled by it at A1+0x14 / A1+0x18; a clear flag kills the
 * record with -1 and A1 = 0. */
static int sGl_03C830(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t w;

    push_long(m, r, 0x0003C834u);                        /* 0x03C830 jsr $3c61c(pc) */
    if (Gl_03C61C(m, r) < 0)
        return -1;

    w = (uint16_t)((uint16_t)r->d[4] & 0x0003u);         /* 0x03C834 andi.w #$3,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | w;
    w = (uint16_t)((w << 4) & 0xFFFFu);                  /* 0x03C838 lsl.w #$4,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | w;
    w = (uint16_t)(w + rd16(m, a5 - 0x5CF0u));           /* 0x03C83A add.w -$5cf0(a5),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) |
              rd16(m, 0x0003C59Cu + 2u * (uint32_t)(int32_t)(int16_t)w); /* 0x03C83E */

    if (rd8(m, a5 - 0x34EFu) == 0u) {                    /* 0x03C844 tst.b -$34ef(a5) */
        wr32(m, r->a[1], 0xFFFFFFFFu);                   /* 0x03C87A move.l #$ffffffff,(a1) */
        r->a[1] = 0u;                                    /* 0x03C880 suba.l a1,a1 */
        r->a[7] = sp + 4u;                               /* 0x03C884 rts */
        return 0;
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[5] & 0x000000FFu); /* 0x03C84C move.b d5,d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (r->d[0] & 0x000000FFu); /* 0x03C84E move.b d0,d1 */
    push_long(m, r, 0x0003C856u);                        /* 0x03C850 jsr $9e5e.l */
    sGl_TableWord(m, r, 0x00009F76u);
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] *   /* 0x03C856 muls.w d4,d0 */
                         (int32_t)(int16_t)r->d[4]);
    r->d[0] = (uint32_t)((int32_t)r->d[0] << 6);         /* 0x03C858 asl.l #$6,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);         /* 0x03C85A swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x03C85C ext.l d0 */
    wr32(m, r->a[1] + 0x14u, r->d[0]);                   /* 0x03C85E move.l d0,$14(a1) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[1] & 0x000000FFu); /* 0x03C862 move.b d1,d0 */
    push_long(m, r, 0x0003C86Au);                        /* 0x03C864 jsr $9e4e.l */
    sGl_TableWord(m, r, 0x00009EF6u);
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] *   /* 0x03C86A muls.w d4,d0 */
                         (int32_t)(int16_t)r->d[4]);
    r->d[0] = (uint32_t)((int32_t)r->d[0] << 6);         /* 0x03C86C asl.l #$6,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);         /* 0x03C86E swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x03C870 ext.l d0 */
    wr32(m, r->a[1] + 0x18u, r->d[0]);                   /* 0x03C872 move.l d0,$18(a1) */

    r->a[7] = sp + 4u;                                   /* 0x03C876 tst.l a1 ; 0x03C878 rts */
    return 0;
}

int Gl_07A760(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t a1, d0, d1;
    uint16_t w;

    wr16(m, a4 + 0x46u, 0x002Cu);                        /* 0x07A760 move.w #$2c,$46(a4) */
    if (rd8(m, a4 + 0x40u) != 0u)                        /* 0x07A766 tst.b $40(a4) ; beq */
        wr16(m, a4 + 0x46u, 0x0038u);                    /* 0x07A76C move.w #$38,$46(a4) */
    wr32(m, a4 + 0x28u, 0x00000E00u);                    /* 0x07A772 */
    wr32(m, a4 + 0x2Cu, 0x00000E00u);                    /* 0x07A77A */
    wr16(m, a4 + 0x36u, 0x0008u);                        /* 0x07A782 move.w #$8,$36(a4) */
    wr32(m, a4 + 0x10u, 0u);                             /* 0x07A788 clr.l $10(a4) */

    push_long(m, r, 0x0007A792u);                        /* 0x07A78C jsr $3a8ea.l */
    if (sGl_03A8EA(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x64u, r->a[1]);                        /* 0x07A792 move.l a1,$64(a4) */

    r->d[0] = rd32(m, a4 + 0x08u);                       /* 0x07A796 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    a1 = rd32(m, a4 + 0x64u);                            /* 0x07A79C movem.l ([$64,a4],$8),d2-d3 */
    r->d[2] = rd32(m, a1 + 0x08u);
    r->d[3] = rd32(m, a1 + 0x0Cu);
    push_long(m, r, 0x0007A7ACu);                        /* 0x07A7A6 jsr $a6c2.l */
    if (Gl_00A6C2(m, r) < 0)
        return -1;
    wr8(m, a4 + 0x68u, (uint8_t)r->d[0]);                /* 0x07A7AC move.b d0,$68(a4) */
    wr16(m, a4 + 0x6Au, (uint16_t)r->d[1]);              /* 0x07A7B0 move.w d1,$6a(a4) */

    wr16(m, a4 + 0x3Au, 0xFFFFu);                        /* 0x07A7B4 move.w #$ffff,$3a(a4) */
    wr16(m, a4 + 0x60u, rd16(m, a4 + 0x02u));            /* 0x07A7BA move.w $2(a4),$60(a4) */
    w = (uint16_t)(rd16(m, a4 + 0x43u) & 0xFF00u);       /* 0x07A7C0 move.w $43(a4),d1 ; 0x07A7C4 andi.w */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | w;
    wr16(m, a4 + 0x38u, w);                              /* 0x07A7C8 move.w d1,$38(a4) */
    wr32(m, a4 + 0x18u, 0u);                             /* 0x07A7CC clr.l $18(a4) */
    wr32(m, a4 + 0xB0u, 0u);                             /* 0x07A7D0 clr.l $b0(a4) */
    wr32(m, a4 + 0x1Cu, 0xFFFFFB00u);                    /* 0x07A7D4 move.l #$fffffb00,$1c(a4) */
    wr32(m, a4 + 0xB4u, 0xFFFFFB00u);                    /* 0x07A7DC move.l #$fffffb00,$b4(a4) */
    wr16(m, a4 + 0xB8u, 0x0500u);                        /* 0x07A7E4 move.w #$500,$b8(a4) */
    w = (uint16_t)(rd16(m, a4 + 0x02u) << 6);            /* 0x07A7EA move.w $2(a4),d0 ; 0x07A7EE lsl.w #$6 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, a4 + 0xA4u, w);                              /* 0x07A7F0 move.w d0,$a4(a4) */
    wr16(m, a4 + 0xA0u, 0x0030u);                        /* 0x07A7F4 move.w #$30,$a0(a4) */
    wr32(m, a4 + 0x04u, 0x0007A802u);                    /* 0x07A7FA move.l #$7a802,$4(a4) */

    w = (uint16_t)(rd16(m, a4 + 0xA0u) - 1u);            /* 0x07A802 subq.w #$1,$a0(a4) */
    wr16(m, a4 + 0xA0u, w);
    if ((int16_t)w < 0)                                  /* 0x07A806 bmi.w $7a8e6 */
        goto l8E6;

    r->d[7] = (r->d[7] & 0xFFFF0000u) |                /* 0x07A80A move.w $6a(a4),d7 */
              (uint16_t)((rd16(m, a4 + 0x6Au) << 2) & 0xFFFFu); /* 0x07A80E lsl.w #$2,d7 */
    wr16(m, a4 + 0xB8u, (uint16_t)r->d[7]);              /* 0x07A810 move.w d7,$b8(a4) */
    w = (uint16_t)(((rd16(m, r->a[5] - 0x5CF0u) << 5) + 0x0100u) & 0xFFFFu); /* 0x07A814..0x07A81A */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;

    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0xA4u); /* 0x07A81E move.w $a4(a4),d3 */
    w = (uint16_t)((uint16_t)r->d[3] - (uint16_t)r->d[0]); /* 0x07A822 sub.w d0,d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | w;
    wr16(m, a4 + 0xA4u, w);                              /* 0x07A824 move.w d3,$a4(a4) */
    if ((int16_t)w >= 0)                                 /* 0x07A828 bpl.b $7a86e */
        goto l86E;

    wr16(m, a4 + 0xA4u, 0x0E00u);                        /* 0x07A82A move.w #$e00,$a4(a4) */
    if ((int16_t)rd16(m, a4 + 0x0Du) <= 0x0060)          /* 0x07A830 cmpi.w #$60,$d(a4) ; 0x07A836 ble */
        goto l86E;

    w = (uint16_t)(rd16(m, a4 + 0x02u) & 0x001Fu);       /* 0x07A838 move.w $2(a4),d0 ; 0x07A83C andi.w #$1f */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    r->d[5] = rd32(m, r->a[5] - 0x7F0Au);                /* 0x07A840 move.l -$7f0a(a5),d5 */
    if (w != 0u)                                         /* 0x07A844 ror.l d0,d5 (count 0 = no rotate) */
        r->d[5] = (r->d[5] >> w) | (r->d[5] << ((32u - w) & 31u));
    r->d[5] = (r->d[5] & 0xFFFF0000u) |                /* 0x07A846 andi.w #$1f,d5 */
              (uint16_t)((uint16_t)r->d[5] & 0x001Fu);
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |                /* 0x07A84A subi.b #$f,d5 */
              (uint8_t)((uint8_t)r->d[5] - 0x0Fu);
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |                /* 0x07A84E add.b $68(a4),d5 */
              (uint8_t)((uint8_t)r->d[5] + rd8(m, a4 + 0x68u));

    r->d[0] = rd32(m, a4 + 0x08u);                       /* 0x07A852 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[4] = 0x00010000u;                               /* 0x07A858 moveq #$1,d4 ; 0x07A85A swap d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, r->a[5] - 0x7F0Au); /* 0x07A85C move.w -$7f0a(a5),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) |               /* 0x07A860 andi.w #$1,d4 */
              (uint16_t)((uint16_t)r->d[4] & 0x0001u);
    r->a[0] = a4 + 0x08u;                                /* 0x07A864 lea $8(a4),a0 */
    push_long(m, r, 0x0007A86Eu);                        /* 0x07A868 jsr $3c830.l */
    if (sGl_03C830(m, r) < 0)
        return -1;

l86E:
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x68u); /* 0x07A86E move.b $68(a4),d2 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0200u;         /* 0x07A872 move.w #$200,d1 */
    push_long(m, r, 0x0007A87Cu);                        /* 0x07A876 jsr $3a9ae.l */
    if (Gl_03A9AE(m, r) < 0)
        return -1;

    w = (uint16_t)(rd16(m, a4 + 0x60u) & 0x0003u);       /* 0x07A87C move.w $60(a4),d0 ; 0x07A880 andi.w #$3 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if (w == 0u) {                                       /* 0x07A884 bne.b $7a8b6 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u); /* 0x07A886 move.b $38(a4),d0 */
        push_long(m, r, 0x0007A890u);                    /* 0x07A88A jsr $9e5e.l */
        sGl_TableWord(m, r, 0x00009F76u);
        r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * /* 0x07A890 muls.w $b8(a4),d0 */
                             (int32_t)(int16_t)rd16(m, a4 + 0xB8u));
        r->d[0] = (uint32_t)((int32_t)r->d[0] << 2);     /* 0x07A894 asl.l #$2,d0 */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);     /* 0x07A896 swap d0 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x07A898 ext.l d0 */
        wr32(m, a4 + 0xB0u, r->d[0]);                    /* 0x07A89A move.l d0,$b0(a4) */

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u); /* 0x07A89E move.b $38(a4),d0 */
        push_long(m, r, 0x0007A8A8u);                    /* 0x07A8A2 jsr $9e4e.l */
        sGl_TableWord(m, r, 0x00009EF6u);
        r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * /* 0x07A8A8 muls.w $b8(a4),d0 */
                             (int32_t)(int16_t)rd16(m, a4 + 0xB8u));
        r->d[0] = (uint32_t)((int32_t)r->d[0] << 2);     /* 0x07A8AC asl.l #$2,d0 */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);     /* 0x07A8AE swap d0 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x07A8B0 ext.l d0 */
        wr32(m, a4 + 0xB4u, r->d[0]);                    /* 0x07A8B2 move.l d0,$b4(a4) */
    }

    /* 0x07A8B6 */
    d0 = rd32(m, a4 + 0xB0u);
    d1 = rd32(m, a4 + 0x18u);
    d0 -= d1;
    d0 = (uint32_t)((int32_t)d0 >> 4);                   /* 0x07A8C0 asr.l #$4,d0 */
    d1 += d0;                                            /* 0x07A8C2 add.l d0,d1 */
    wr32(m, a4 + 0x18u, d1);                             /* 0x07A8C4 move.l d1,$18(a4) */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d1);       /* 0x07A8C8 add.l d1,$8(a4) */
    d0 = rd32(m, a4 + 0xB4u);
    d1 = rd32(m, a4 + 0x1Cu);
    d0 -= d1;
    d0 = (uint32_t)((int32_t)d0 >> 4);                   /* 0x07A8D6 asr.l #$4,d0 */
    d1 += d0;
    wr32(m, a4 + 0x1Cu, d1);                             /* 0x07A8DA move.l d1,$1c(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);       /* 0x07A8DE add.l d1,$c(a4) */
    goto l9BA;                                           /* 0x07A8E2 bra.w $7a9ba */

l8E6:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |                /* 0x07A8E6 move.b $38(a4),d0 ; 0x07A8EA addq.b #$8 */
              (uint8_t)((rd8(m, a4 + 0x38u) + 0x08u) & 0xF0u); /* 0x07A8EC andi.b #$f0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;         /* 0x07A8F0 move.w #$e,d1 */
    r->d[2] = 0x00010000u;                               /* 0x07A8F4 move.l #$10000,d2 */
    push_long(m, r, 0x0007A900u);                        /* 0x07A8FA jsr $3d370.l */
    if (Gl_03D370(m, r) < 0)
        return -1;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u); /* 0x07A900 move.b $38(a4),d0 */
    push_long(m, r, 0x0007A90Au);                        /* 0x07A904 jsr $9e5e.l */
    sGl_TableWord(m, r, 0x00009F76u);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);         /* 0x07A90A asr.l #$3,d0 */
    wr32(m, a4 + 0xA8u, r->d[0]);                        /* 0x07A90C move.l d0,$a8(a4) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u); /* 0x07A910 move.b $38(a4),d0 */
    push_long(m, r, 0x0007A91Au);                        /* 0x07A914 jsr $9e4e.l */
    sGl_TableWord(m, r, 0x00009EF6u);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);         /* 0x07A91A asr.l #$3,d0 */
    wr32(m, a4 + 0xACu, r->d[0]);                        /* 0x07A91C move.l d0,$ac(a4) */
    wr16(m, a4 + 0xB0u, 0u);                             /* 0x07A920 clr.w $b0(a4) */
    wr32(m, a4 + 0x04u, 0x0007A92Cu);                    /* 0x07A924 move.l #$7a92c,$4(a4) */

    /* 0x07A92C */
    d0 = rd32(m, a4 + 0xA8u);
    d1 = rd32(m, a4 + 0x18u);
    d0 -= d1;
    d0 = (uint32_t)((int32_t)d0 >> 5);                   /* 0x07A936 asr.l #$5,d0 */
    d1 += d0;
    wr32(m, a4 + 0x18u, d1);                             /* 0x07A93A */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d1);       /* 0x07A93E */
    d0 = rd32(m, a4 + 0xACu);
    d1 = rd32(m, a4 + 0x1Cu);
    d0 -= d1;
    d0 = (uint32_t)((int32_t)d0 >> 5);                   /* 0x07A94C asr.l #$5,d0 */
    d1 += d0;
    wr32(m, a4 + 0x1Cu, d1);                             /* 0x07A950 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);       /* 0x07A954 */

    w = (uint16_t)(((rd16(m, r->a[5] - 0x5CF0u) << 5) + 0x0100u) & 0xFFFFu); /* 0x07A958..0x07A95E */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0xB0u); /* 0x07A962 move.w $b0(a4),d3 */
    w = (uint16_t)((uint16_t)r->d[3] - (uint16_t)r->d[0]); /* 0x07A966 sub.w d0,d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | w;
    wr16(m, a4 + 0xB0u, w);                              /* 0x07A968 move.w d3,$b0(a4) */
    if ((int16_t)w >= 0)                                 /* 0x07A96C bpl.b $7a9b6 */
        goto l9BA;

    wr16(m, a4 + 0xB0u, 0x1E00u);                        /* 0x07A96E move.w #$1e00,$b0(a4) */
    push_long(m, r, 0x0007A97Au);                        /* 0x07A974 jsr $3a8ea.l */
    if (sGl_03A8EA(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, a4 + 0x08u);                       /* 0x07A97A movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, r->a[1] + 0x08u);                  /* 0x07A980 movem.l $8(a1),d2-d3 */
    r->d[3] = rd32(m, r->a[1] + 0x0Cu);
    push_long(m, r, 0x0007A98Cu);                        /* 0x07A986 jsr $a6c2.l */
    if (Gl_00A6C2(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] <= 0x0070u)                    /* 0x07A98C cmpi.w #$70,d1 ; 0x07A990 bls */
        goto l9BA;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |                /* 0x07A992 sub.b $38(a4),d0 */
              (uint8_t)((uint8_t)r->d[0] - rd8(m, a4 + 0x38u));
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |                /* 0x07A996 addi.b #$18,d0 */
              (uint8_t)((uint8_t)r->d[0] + 0x18u);
    if ((uint8_t)r->d[0] <= 0x30u)                       /* 0x07A99A cmpi.b #$30,d0 ; 0x07A99E bls */
        goto l9BA;
    r->d[0] = rd32(m, a4 + 0x08u);                       /* 0x07A9A0 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[4] = 0x00010000u;                               /* 0x07A9A6 move.l #$10000,d4 */
    r->a[0] = a4 + 0x08u;                                /* 0x07A9AC lea $8(a4),a0 */
    push_long(m, r, 0x0007A9B6u);                        /* 0x07A9B0 jsr $3c6b8.l */
    if (Gl_03C6B8(m, r) < 0)
        return -1;
    /* 0x07A9B6 bra.w $7a9ba */

l9BA:
    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u)); /* 0x07A9BA addq.w #$1,$60(a4) */
    w = (uint16_t)(rd16(m, a4 + 0x60u) & 0x0003u);       /* 0x07A9BE / 0x07A9C2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if (w != 0u)                                         /* 0x07A9C6 bne.b $7a9fa */
        goto l9FA;
    w = (uint16_t)(rd16(m, a4 + 0x60u) & 0x001Fu);       /* 0x07A9C8 / 0x07A9CC */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if (w == 0u) {                                       /* 0x07A9D0 bne.b $7a9dc */
        push_long(m, r, 0x0007A9D8u);                    /* 0x07A9D2 jsr $3a8ea.l */
        if (sGl_03A8EA(m, r) < 0)
            return -1;
        wr32(m, a4 + 0x64u, r->a[1]);                    /* 0x07A9D8 move.l a1,$64(a4) */
    }
    r->d[0] = rd32(m, a4 + 0x08u);                       /* 0x07A9DC movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    a1 = rd32(m, a4 + 0x64u);                            /* 0x07A9E2 movem.l ([$64,a4],$8),d2-d3 */
    r->d[2] = rd32(m, a1 + 0x08u);
    r->d[3] = rd32(m, a1 + 0x0Cu);
    push_long(m, r, 0x0007A9F2u);                        /* 0x07A9EC jsr $a6c2.l */
    if (Gl_00A6C2(m, r) < 0)
        return -1;
    wr8(m, a4 + 0x68u, (uint8_t)r->d[0]);                /* 0x07A9F2 move.b d0,$68(a4) */
    wr16(m, a4 + 0x6Au, (uint16_t)r->d[1]);              /* 0x07A9F6 move.w d1,$6a(a4) */

l9FA:
    push_long(m, r, 0x0007AA00u);                        /* 0x07A9FA jsr $25632.l */
    if (Gl_025632(m, r) < 0)
        return -1;
    w = (uint16_t)r->d[1];                               /* 0x07AA00 move.w d1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if (w != 0u) {                                       /* 0x07AA02 beq.b $7aa1c */
        w &= 0x3FFFu;                                    /* 0x07AA04 andi.w #$3fff,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        w = (uint16_t)(rd16(m, a4 + 0x36u) - w);         /* 0x07AA08 sub.w d0,$36(a4) */
        wr16(m, a4 + 0x36u, w);
        if ((int16_t)w < 0)                              /* 0x07AA0C bmi.w $7aa6c */
            goto lAA6C;
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)            /* 0x07AA10 tst.w $3a(a4) ; bpl */
            wr16(m, a4 + 0x3Au, 0x0001u);                /* 0x07AA16 move.w #$1,$3a(a4) */
    }

    r->d[5] = 0u;                                        /* 0x07AA1C moveq #$0,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |                /* 0x07AA1E move.b $38(a4),d5 ; 0x07AA22 addq.b #$8 */
              (uint8_t)(rd8(m, a4 + 0x38u) + 0x08u);
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |                /* 0x07AA24 lsr.b #$4,d5 */
              (uint8_t)((uint8_t)r->d[5] >> 4);
    r->a[0] = 0x000C3ECEu;                               /* 0x07AA26 lea $c3ece.l,a0 */
    w = rd16(m, a4 + 0x46u);                             /* 0x07AA2C move.w $46(a4),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | w;
    w = (uint16_t)rd16(m, a4 + 0x3Au);                   /* 0x07AA30 move.w $3a(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if ((int16_t)w >= 0) {                               /* 0x07AA34 bmi.b $7aa40 */
        w = (uint16_t)(w - 1u);                          /* 0x07AA36 subq.w #$1,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        wr16(m, a4 + 0x3Au, w);                          /* 0x07AA38 move.w d0,$3a(a4) */
        if ((int16_t)w >= 0)                             /* 0x07AA3C bmi.b $7aa40 */
            r->d[3] = 0x00000002u;                       /* 0x07AA3E moveq #$2,d3 */
    }

    r->d[0] = rd32(m, a4 + 0x08u);                       /* 0x07AA40 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    push_long(m, r, 0x0007AA4Cu);                        /* 0x07AA46 jsr $2da84.l */
    if (Gl_02DA84(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);              /* 0x07AA4C movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    w = (uint16_t)((uint16_t)r->d[0] + 0x0080u);         /* 0x07AA52 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if (w > 0x0100u)                                     /* 0x07AA56 bls.. bhi.w $7aa8a */
        goto lAA8A;
    w = (uint16_t)((uint16_t)r->d[1] + 0x00B0u);         /* 0x07AA5E */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | w;
    if (w > 0x0160u)                                     /* 0x07AA62 bhi.w $7aa8a */
        goto lAA8A;
    r->a[7] = sp + 4u;                                   /* 0x07AA6A rts */
    return 0;

lAA6C:
    r->d[0] = 0x00000300u;                               /* 0x07AA6C move.l #$300,d0 */
    push_long(m, r, 0x0007AA78u);                        /* 0x07AA72 jsr $1f24.l */
    if (Gl_001F24(m, r) < 0)
        return -1;
    push_long(m, r, 0x0007AA7Eu);                        /* 0x07AA78 jsr $27cae.l */
    if (Gl_027CAE(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x4732u,                          /* 0x07AA7E addq.w #$1,-$4732(a5) */
         (uint16_t)(rd16(m, r->a[5] - 0x4732u) + 1u));
    r->d[4] = 0u;                                        /* 0x07AA82 moveq #$0,d4 */
    /* 0x07AA84 jmp $3afba.l tail call (0x07AA84 no capture reaches it yet,
     * not counted; 0x03AFBA is not translated) */
    return -1;

lAA8A:
    wr16(m, a4, 0u);                                     /* 0x07AA8A clr.w (a4) */
    r->a[7] = sp + 4u;                                   /* 0x07AA8C rts */
    return 0;
}
