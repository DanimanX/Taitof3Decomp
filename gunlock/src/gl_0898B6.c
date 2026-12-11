/* ROM 0x0898B6: initialize swooping enemy variant (anim 0xC273E, target player Y, arm Gl_089942) and run first tick. */
#include "gl_auto.h"

#define W16(reg, v) do { (reg) = ((reg) & 0xFFFF0000u) | (uint16_t)(v); } while (0)
#define B8(reg, v)  do { (reg) = ((reg) & 0xFFFFFF00u) | (uint8_t)(v); } while (0)

/* ROM 0x009E4E: cosine lookup from 0x009EF6. */
static void sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);
    r->a[0] = 0x00009EF6u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u);
    r->a[7] += 4u;
}

/* ROM 0x009E5E: sine lookup from 0x009F76. */
static void sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);
    r->a[0] = 0x00009F76u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u);
    r->a[7] += 4u;
}

/* ROM 0x03A8EA: pick nearest active player record (P1 at A5-0x34EC or P2 at A5-0x33EC) into A1. */
static int sGl_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint8_t active = rd8(m, a5 - 0x34EEu);

    r->d[0] = rd32(m, a4 + 8u);                            /* 0x03A8EA movem.l $8(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 12u);
    B8(r->d[4], active);                                   /* 0x03A8F0 move.b -$34ee(a5), d4 */
    if ((active & 2u) == 0u) {                             /* 0x03A8F4..0x03A8FA */
        r->a[1] = a5 - 0x34ECu;                            /* 0x03A92A */
    } else {
        r->a[1] = a5 - 0x33ECu;                            /* 0x03A930 */
        if ((active & 1u) != 0u) {                         /* 0x03A8FC..0x03A900 */
            push_long(m, r, r->d[1]);                      /* 0x03A902 movem.l d0-d1, -(a7) */
            push_long(m, r, r->d[0]);
            r->d[2] = rd32(m, a5 - 0x34E4u);               /* 0x03A906 movem.l -$34e4(a5), d2-d3 */
            r->d[3] = rd32(m, a5 - 0x34E0u);
            push_long(m, r, 0x0003A912u);                  /* 0x03A90C jsr $b7b6.l */
            if (Gl_00B7B6(m, r) < 0)
                return -1;
            W16(r->d[4], r->d[1]);                         /* 0x03A912 move.w d1, d4 */
            r->d[0] = rd32(m, r->a[7]);                    /* 0x03A914 movem.l (a7)+, d0-d1 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            r->d[2] = rd32(m, a5 - 0x33E4u);               /* 0x03A918 movem.l -$33e4(a5), d2-d3 */
            r->d[3] = rd32(m, a5 - 0x33E0u);
            push_long(m, r, 0x0003A924u);                  /* 0x03A91E jsr $b7b6.l */
            if (Gl_00B7B6(m, r) < 0)
                return -1;
            if ((uint16_t)r->d[1] > (uint16_t)r->d[4]) {   /* 0x03A924..0x03A926 */
                W16(r->d[1], r->d[4]);                     /* 0x03A928 */
                r->a[1] = a5 - 0x34ECu;                    /* 0x03A92A */
            }
        }
    }
    r->a[7] += 4u;                                         /* 0x03A92E / 0x03A934 rts */
    return 0;
}

/* ROM 0x03C830: spawn aimed projectile sprite at (D0,D1) around A0 with angle D5.b. */
static int sGl_03C830(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1, d4;

    push_long(m, r, 0x0003C834u);                          /* 0x03C830 jsr $3c61c(pc) */
    if (Gl_03C61C(m, r) < 0)
        return -1;
    a1 = r->a[1];
    d4 = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] & 3u)); /* 0x03C834 */
    W16(d4, (uint16_t)((uint16_t)d4 << 4));                /* 0x03C838 */
    W16(d4, (uint16_t)((uint16_t)d4 + rd16(m, a5 - 0x5CF0u))); /* 0x03C83A */
    d4 = set_word(d4, rd16(m, 0x0003C59Cu + (uint32_t)(int16_t)(uint16_t)d4 * 2u)); /* 0x03C83E */
    if (rd8(m, a5 - 0x34EFu) == 0u) {                      /* 0x03C844..0x03C848 */
        /* 0x03C87A (no capture reaches it yet, not counted) */
        wr32(m, a1, 0xFFFFFFFFu);
        r->a[1] = 0u;
        r->d[4] = d4;
        r->a[7] += 4u;
        return 0;
    }
    B8(r->d[0], (uint8_t)r->d[5]);                         /* 0x03C84C */
    B8(r->d[1], (uint8_t)r->d[0]);                         /* 0x03C84E */
    push_long(m, r, 0x0003C856u);                          /* 0x03C850 */
    sGl_009E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * (int32_t)(int16_t)(uint16_t)d4); /* 0x03C856 */
    r->d[0] <<= 6;                                         /* 0x03C858 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)((r->d[0] >> 16) & 0xFFFFu); /* 0x03C85A..0x03C85C */
    wr32(m, a1 + 0x14u, r->d[0]);                          /* 0x03C85E */
    B8(r->d[0], (uint8_t)r->d[1]);                         /* 0x03C862 */
    push_long(m, r, 0x0003C86Au);                          /* 0x03C864 */
    sGl_009E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * (int32_t)(int16_t)(uint16_t)d4); /* 0x03C86A */
    r->d[0] <<= 6;                                         /* 0x03C86C */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)((r->d[0] >> 16) & 0xFFFFu); /* 0x03C86E..0x03C870 */
    wr32(m, a1 + 0x18u, r->d[0]);                          /* 0x03C872 */
    r->d[4] = d4;
    r->a[1] = a1;
    r->a[7] += 4u;                                         /* 0x03C878 rts */
    return 0;
}

/* ROM 0x089836: decrement fire timer A4+0xB0 and fire aimed shot when < 0 and player dist > 0x68. */
static int sGl_089836(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0w = (uint16_t)((rd16(m, a5 - 0x5CF0u) << 5) + 0x0100u); /* 0x089836..0x08983C */
    uint16_t d3w = (uint16_t)(rd16(m, a4 + 0xB0u) - d0w);  /* 0x089840..0x089844 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[3] = set_word(r->d[3], d3w);
    wr16(m, a4 + 0xB0u, d3w);                              /* 0x089846 */
    if ((int16_t)d3w >= 0) {                               /* 0x08984A bpl.b $898b4 */
        r->a[7] += 4u;                                     /* 0x0898B4 rts */
        return 0;
    }

    wr16(m, a4 + 0xB0u, 0x1E00u);                          /* 0x08984C move.w #$1e00, $b0(a4) */
    push_long(m, r, 0x00089858u);                          /* 0x089852 jsr $3a8ea.l */
    if (sGl_03A8EA(m, r) < 0)
        return -1;

    r->d[0] = rd32(m, a4 + 8u);                            /* 0x089858 movem.l $8(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 12u);
    r->d[2] = rd32(m, r->a[1] + 8u);                       /* 0x08985E movem.l $8(a1), d2-d3 */
    r->d[3] = rd32(m, r->a[1] + 12u);
    push_long(m, r, 0x0008986Au);                          /* 0x089864 jsr $a6c2.l */
    if (Gl_00A6C2(m, r) < 0)
        return -1;

    if ((uint16_t)r->d[1] <= 0x0068u) {                    /* 0x08986A..0x08986E cmpi.w #$68, d1 ; bls $898b4 */
        r->a[7] += 4u;
        return 0;
    }

    uint8_t d5b = (uint8_t)r->d[0];                        /* 0x089870 move.b d0, d5 */
    uint8_t d0b = (uint8_t)((rd8(m, a5 + 3u) << 4) + rd8(m, a5 - 0x7F09u)); /* 0x089872..0x089878 */
    if ((d0b & 0x80u) == 0u) {                             /* 0x08987C bmi.b $8989e */
        d0b = (uint8_t)((d0b & 0x3Fu) - 0x1Fu);            /* 0x08987E..0x089882 */
        d5b = (uint8_t)(d5b + d0b);                        /* 0x089886 add.b d0, d5 */
        B8(r->d[0], d0b);
        B8(r->d[5], d5b);
        r->d[0] = rd32(m, a4 + 8u);                        /* 0x089888 */
        r->d[1] = rd32(m, a4 + 12u);
        r->d[4] = 0x00070000u;                             /* 0x08988E */
        r->a[0] = a4 + 8u;                                 /* 0x089894 */
        return sGl_03C830(m, r);                           /* 0x089898 jmp $3c830.l */
    }
    B8(r->d[0], d0b);
    B8(r->d[5], d5b);
    r->d[0] = rd32(m, a4 + 8u);                            /* 0x08989E */
    r->d[1] = rd32(m, a4 + 12u);
    r->d[4] = 0x00070001u;                                 /* 0x0898A4 */
    r->a[0] = a4 + 8u;                                     /* 0x0898AA */
    return Gl_03C6B8(m, r);                                /* 0x0898AE jmp $3c6b8.l */
}

/* ROM 0x0308A4: set the sprite slot byte of every bit in D0 (D2 slots, stride 0x1C0). */
static void sGl_0308A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t d1 = 0u;
    uint16_t d2 = (uint16_t)r->d[2];

    for (;;) {
        if (((r->d[0] >> (d1 & 31u)) & 1u) != 0u)
            wr8(m, a1, 0xFFu);
        a1 += 0x1C0u;
        d1 = (uint16_t)(d1 + 1u);
        if (d1 >= d2)
            break;
    }
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], d1);
    r->a[7] += 4u;
}

/* ROM 0x030880: release the object's collision layers and zero A4+0x3C. */
static int sGl_030880(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[4] + 0x3Cu;
    uint8_t d0;

    r->a[0] = a0;
    r->d[2] = 8u;                                          /* 0x030884 moveq #$8, d2 */
    d0 = rd8(m, a0);
    B8(r->d[0], d0);
    if (d0 != 0u) {
        r->a[1] = a5 + 0x464Au;
        push_long(m, r, 0x00030892u);
        sGl_0308A4(m, r);
    }
    d0 = rd8(m, a0 + 2u);
    B8(r->d[0], d0);
    if (d0 != 0u) {
        r->a[1] = a5 + 0x544Au;
        push_long(m, r, 0x000308A0u);
        sGl_0308A4(m, r);
    }
    wr32(m, a0, 0u);
    r->a[7] += 4u;
    return 0;
}

int Gl_0898B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;
    int32_t vy;
    int go_pos;

    wr32(m, a4 + 0x80u, 0x000C273Eu);                      /* 0x0898B6 move.l #$c273e, $80(a4) */
    wr32(m, a4 + 0x6Cu, 0xFFFFFE00u);                      /* 0x0898BE move.l #$fffffe00, $6c(a4) */
    wr32(m, a4 + 0x84u, 0x00008000u);                      /* 0x0898D8 move.l #$8000, $84(a4) */

    vy = (int32_t)rd32(m, a4 + 0x1Cu);                     /* 0x0898E0 tst.l $1c(a4) */
    if (vy == 0) {                                         /* 0x0898E4 beq.b $898ea */
        push_long(m, r, 0x000898F0u);                      /* 0x0898EA jsr $3a8ea.l */
        if (sGl_03A8EA(m, r) < 0)
            return -1;
        d0 = rd32(m, r->a[1] + 0x0Cu) - rd32(m, a4 + 0x0Cu); /* 0x0898F0..0x0898F4 */
        r->d[0] = d0;
        go_pos = ((int32_t)d0 >= 0);                       /* 0x0898F8 bpl.b $89914 */
    } else {
        go_pos = (vy < 0);                                 /* 0x0898E6 bpl.b $898fa ; 0x0898E8 bra.b $89914 */
    }

    if (!go_pos) {
        wr32(m, a4 + 0x70u, 0xFFFFFFF4u);                  /* 0x0898FA */
        wr32(m, a4 + 0xA8u, 0x00008000u);                  /* 0x089902 */
        wr32(m, a4 + 0xA4u, 0x00000700u);                  /* 0x08990A */
    } else {
        wr32(m, a4 + 0x70u, 0x0000000Cu);                  /* 0x089914 */
        wr32(m, a4 + 0xA8u, 0xFFFF8000u);                  /* 0x08991C */
        wr32(m, a4 + 0xA4u, 0xFFFFF900u);                  /* 0x089924 */
    }

    {
        uint16_t w = (uint16_t)((rd16(m, a4 + 2u) & 7u) << 8); /* 0x08992C..0x089934 */
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a4 + 0xB0u, w);                            /* 0x089936 move.w d0, $b0(a4) */
    }
    wr32(m, a4 + 4u, 0x00089942u);                         /* 0x08993A move.l #$89942, $4(a4) */

    /* Fall through into 0x089942 */
    d0 = rd32(m, a4 + 0xA8u);                              /* 0x089942 */
    d1 = rd32(m, a4 + 0xA4u);                              /* 0x089946 */
    d0 = (uint32_t)((int32_t)(d0 - d1) >> 4);              /* 0x08994A..0x08994C */
    d1 += d0;                                              /* 0x08994E */
    wr32(m, a4 + 0xA4u, d1);                               /* 0x089950 */
    if ((int32_t)d1 >= 0) {                                /* 0x089954 bmi.b $89968 */
        uint32_t f = rd32(m, a4 + 0x84u) + d1;             /* 0x089956 add.l d1, $84(a4) */
        wr32(m, a4 + 0x84u, f);
        if (rd16(m, a4 + 0x84u) >= 6u) {                   /* 0x08995A..0x089960 */
            wr16(m, a4 + 0x84u, (uint16_t)(rd16(m, a4 + 0x84u) - 6u)); /* 0x089962 */
            /* 0x089966 bcs $89972 is never taken; falls through to 0x089968 */
            goto add_neg_frame;
        }
    } else {
add_neg_frame:
        {
            uint32_t f = rd32(m, a4 + 0x84u) + d1;         /* 0x089968 add.l d1, $84(a4) */
            wr32(m, a4 + 0x84u, f);
            if ((int32_t)f < 0)                            /* 0x08996C bpl.b $89972 */
                wr16(m, a4 + 0x84u, (uint16_t)(rd16(m, a4 + 0x84u) + 6u)); /* 0x08996E */
        }
    }

    d0 = rd32(m, a4 + 0x1Cu) + rd32(m, a4 + 0x70u);        /* 0x089972..0x089976 */
    wr32(m, a4 + 0x1Cu, d0);                               /* 0x08997A */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);         /* 0x08997E */

    d0 = rd32(m, a4 + 0x6Cu);                              /* 0x089982 */
    d1 = rd32(m, a4 + 0x18u);                              /* 0x089986 */
    d0 = (uint32_t)((int32_t)(d0 - d1) >> 5);              /* 0x08998A..0x08998C */
    d1 += d0;                                              /* 0x08998E */
    wr32(m, a4 + 0x18u, d1);                               /* 0x089990 */
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + d1);               /* 0x089994 */

    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x0008999Cu);                          /* 0x089998 jsr $89836(pc) */
    if (sGl_089836(m, r) < 0)
        return -1;

    /* 0x08999C bra.w $89ab8 */
    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u)); /* 0x089AB8 addq.w #$1, $60(a4) */
    wr8(m, a4 + 0x3Bu, 0u);                                /* 0x089ABC sf.b $3b(a4) */

    push_long(m, r, 0x00089AC6u);                          /* 0x089AC0 jsr $30798.l */
    if (Gl_030798(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {                         /* 0x089AC6 beq.b $89ad4 */
        uint16_t hp = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]); /* 0x089AC8 */
        wr16(m, a4 + 0x36u, hp);
        if ((int16_t)hp < 0) {                             /* 0x089ACC bmi.w $89b52 */
            /* 0x089B52 (no capture reaches it yet, not counted) */
            return -1;
        }
        wr8(m, a4 + 0x3Bu, 0xFFu);                         /* 0x089AD0 st.b $3b(a4) */
    }

    push_long(m, r, 0x00089ADAu);                          /* 0x089AD4 jsr $25632.l */
    if (Gl_025632(m, r) < 0)
        return -1;
    {
        uint16_t d0w = (uint16_t)r->d[1];                  /* 0x089ADA move.w d1, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w != 0u) {                                   /* 0x089ADC beq.b $89aee */
            d0w &= 0x3FFFu;                                /* 0x089ADE andi.w #$3fff, d0 */
            r->d[0] = set_word(r->d[0], d0w);
            uint16_t hp = (uint16_t)(rd16(m, a4 + 0x36u) - d0w); /* 0x089AE2 */
            wr16(m, a4 + 0x36u, hp);
            if ((int16_t)hp < 0) {                         /* 0x089AE6 bmi.w $89b70 */
                /* 0x089B70 (no capture reaches it yet, not counted) */
                return -1;
            }
            wr8(m, a4 + 0x3Bu, 0xFFu);                     /* 0x089AEA st.b $3b(a4) */
        }
    }

    {
        uint16_t d3w;
        if (rd8(m, a4 + 0x3Au) == 0u && rd8(m, a4 + 0x3Bu) != 0u) { /* 0x089AEE..0x089AF8 */
            /* 0x089AFA (no capture reaches it yet, not counted) */
            wr8(m, a4 + 0x3Au, 0xFFu);
            d3w = (uint16_t)((rd16(m, a4 + 0x46u) & 0x00C0u) + 2u);
        } else {
            wr8(m, a4 + 0x3Au, 0u);                        /* 0x089B0A sf.b $3a(a4) */
            d3w = rd16(m, a4 + 0x46u);                     /* 0x089B0E move.w $46(a4), d3 */
        }
        r->d[3] = set_word(r->d[3], d3w);
    }

    r->d[0] = rd32(m, a4 + 8u);                            /* 0x089B12 movem.l $8(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 12u);
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x84u));      /* 0x089B18 move.w $84(a4), d5 */
    r->a[0] = rd32(m, a4 + 0x80u);                         /* 0x089B1C movea.l $80(a4), a0 */
    push_long(m, r, 0x00089B26u);                          /* 0x089B20 jsr $2db44.l */
    if (Gl_02DB44(m, r) < 0)
        return -1;

    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                /* 0x089B26 movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    {
        uint16_t xw = (uint16_t)(rd16(m, a4 + 0x24u) + 0x0088u); /* 0x089B2C..0x089B30 */
        r->d[0] = set_word(r->d[0], xw);
        if (xw <= 0x0110u) {                               /* 0x089B34..0x089B38 cmpi.w #$110, d0 ; bhi $89b98 */
            uint16_t yw = (uint16_t)(rd16(m, a4 + 0x26u) + 0x00B8u); /* 0x089B3C..0x089B40 */
            r->d[0] = set_word(r->d[0], yw);
            if (yw <= 0x0170u) {                           /* 0x089B44..0x089B48 cmpi.w #$170, d0 ; bhi $89b98 */
                return Gl_030738(m, r);                    /* 0x089B4C jmp $30738.l */
            }
        }
    }

    push_long(m, r, 0x00089B9Eu);                          /* 0x089B98 jsr $30880.l */
    sGl_030880(m, r);
    wr16(m, a4, 0u);                                       /* 0x089B9E clr.w (a4) */
    r->a[7] += 4u;                                         /* 0x089BA0 rts */
    return 0;
}
