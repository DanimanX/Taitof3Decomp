/* ROM 0x0427B0: project and draw the 9-character 3D select ring for side A6-0x40 using trig (0x02A182/0x02A1E0), palette fade (0x02A060), and sprite draw (0x003E3C). */
#include "kk_auto.h"

static uint32_t divs_w(uint32_t prev, int32_t num, int16_t den)
{
    int32_t q, rem;
    if (den == 0) {
        return prev;
    }
    q = num / (int32_t)den;
    if (q < -32768 || q > 32767) {
        return prev;
    }
    rem = num % (int32_t)den;
    return (((uint32_t)(uint16_t)rem) << 16) | (uint16_t)q;
}

static int sKk_0432CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d0b = (uint8_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];

    if (d0b == 0u) {                                               /* 0x0432CA..0x0432CC tst.b d0 ; bne.b $432f2 */
        int8_t f0 = (int8_t)rd8(m, a5 + 0x455Au);
        if (f0 != 0 && rd16(m, a5 + 0x454Cu) == d1w) {             /* 0x0432CE..0x0432D8 */
            if (f0 < 0) {                                          /* 0x0432DA..0x0432DE */
                r->a[0] += 0x40u;                                  /* 0x043316 lea.l $40(a0),a0 */
            }
            r->a[7] += 4u;
            return 0;
        }
        if (rd16(m, a5 + 0x454Eu) == d1w) {                        /* 0x0432E2..0x0432E6 */
            int8_t f1 = (int8_t)rd8(m, a5 + 0x455Bu);
            if (f1 != 0 && f1 >= 0) {
                r->a[0] += 0x40u;
            }
        }
        r->a[7] += 4u;
        return 0;
    }

    {
        int8_t f1 = (int8_t)rd8(m, a5 + 0x455Bu);
        if (f1 != 0 && rd16(m, a5 + 0x454Eu) == d1w) {             /* 0x0432F2..0x0432FC */
            if (f1 < 0) {
                r->a[0] += 0x40u;
            }
            r->a[7] += 4u;
            return 0;
        }
        if (rd16(m, a5 + 0x454Cu) == d1w) {                        /* 0x043306..0x04330A */
            int8_t f0 = (int8_t)rd8(m, a5 + 0x455Au);
            if (f0 != 0 && f0 >= 0) {
                r->a[0] += 0x40u;
            }
        }
    }
    r->a[7] += 4u;                                                 /* 0x043314/0x04331A rts */
    return 0;
}

int Kk_0427B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t a3;
    uint16_t d0w, d7w;

    d0w = (uint16_t)(rd16(m, a6 - 0x3Au) + 1u);                    /* 0x0427B0..0x0427B4 move.w -$3a(a6),d0 ; addq.w #1,d0 */
    if (d0w >= 9u) {                                               /* 0x0427B6..0x0427BA cmpi.w #9,d0 ; bcs.b $427be */
        r->d[0] = 0u;                                              /* 0x0427BC moveq #$0,d0 */
        d0w = 0u;
    } else {
        r->d[0] = set_word(r->d[0], d0w);
    }
    wr16(m, a6 - 0x3Au, d0w);                                      /* 0x0427BE move.w d0,-$3a(a6) */

    d0w = (uint16_t)(rd16(m, a6 - 0x14u) * 4u);                    /* 0x0427C2..0x0427C8 move.w -$14(a6),d0 ; add.w d0,d0 ; add.w d0,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a6 - 4u, d0w);                                         /* 0x0427CA move.w d0,-$4(a6) */

    r->d[7] = 0u;                                                  /* 0x0427CE moveq #$0,d7 */
    d7w = 0u;
    a3 = 0x0003F1ACu;                                              /* 0x0427D0 lea.l $3f1ac(pc),a3 */
    r->a[3] = a3;

    while (d7w < 9u) {
        uint32_t d6 = rd32(m, a6 - 0x1Cu) + 0x00008000u;           /* 0x0427D4..0x0427D8 move.l -$1c(a6),d6 ; addi.l #$8000,d6 */
        uint32_t d4, d0, d2, d3;
        uint16_t d1w, d5w, scale_b;
        int16_t scale4;

        d6 = (d6 << 16) | (d6 >> 16);                              /* 0x0427DE swap d6 */
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 - rd16(m, 0x00042000u + (uint32_t)(int32_t)(int16_t)d7w * 2u))); /* 0x0427E0 sub.w ($42000,pc,d7.w*2),d6 */
        r->d[6] = d6;

        r->d[0] = set_word(r->d[0], rd16(m, a6 - 0x18u));          /* 0x0427E6 move.w -$18(a6),d0 */
        push_long(m, r, 0x000427F0u);                              /* 0x0427EA jsr $2a1e0.l */
        if (Kk_02A1E0(m, r) < 0) {
            return -1;
        }
        d4 = (uint32_t)((int32_t)r->d[0] >> 6);                    /* 0x0427F0..0x0427F2 asr.l #$6,d0 ; move.l d0,d4 */
        r->d[4] = d4;

        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)d6 + 0x0300u)); /* 0x0427F4..0x0427F6 move.w d6,d0 ; addi.w #$300,d0 */
        push_long(m, r, 0x00042800u);                              /* 0x0427FA jsr $2a182.l */
        if (Kk_02A182(m, r) < 0) {
            return -1;
        }
        d0 = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)d4); /* 0x042800 muls.w d4,d0 */
        d0 = (uint32_t)((int32_t)d0 >> 8);                         /* 0x042802 asr.l #$8,d0 */
        scale4 = (int16_t)rd16(m, a6 - 4u);
        d0 = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)scale4);   /* 0x042804 muls.w -$4(a6),d0 */
        d0 = (d0 << 16) | (d0 >> 16);                              /* 0x042808 swap d0 */
        r->d[0] = d0;

        d1w = (uint16_t)((uint16_t)d0 + rd16(m, a6 - 7u) + 0x0100u); /* 0x04280A..0x042810 move.w d0,d1 ; add.w -$7(a6),d1 ; addi.w #$100,d1 */
        r->d[1] = set_word(r->d[1], d1w);
        if ((int16_t)d1w <= 0) {                                   /* 0x042814..0x042818 beq.w $42966 ; bmi.w $42966 */
            goto next_slot;
        }

        {
            int do_pal = 0;
            if (rd16(m, a5 + 0x455Cu) != 0u) {                     /* 0x04281C..0x042820 tst.w $455c(a5) ; beq.b $42836 */
                if (rd16(m, a6 - 0x40u) == 0u) {                   /* 0x042822..0x042826 tst.w -$40(a6) ; bne.b $42830 */
                    if (rd16(m, a5 + 0x454Eu) == d7w) {            /* 0x042828..0x04282C cmp.w $454e(a5),d7 ; beq.b $4283e */
                        do_pal = 1;
                    }
                } else {
                    if (rd16(m, a5 + 0x454Cu) == d7w) {            /* 0x042830..0x042834 cmp.w $454c(a5),d7 ; beq.b $4283e */
                        do_pal = 1;
                    }
                }
            }
            if (!do_pal && rd16(m, a6 - 0x3Au) == d7w) {           /* 0x042836..0x04283A cmp.w -$3a(a6),d7 ; bne.w $428a6 */
                do_pal = 1;
            }
            if (do_pal) {
                uint32_t ent = rd32(m, a3);
                int got_alt = 0;
                push_long(m, r, r->d[1]);                          /* 0x04283E move.l d1,-(a7) */
                if ((int8_t)rd8(m, a5 + 0x4558u) < 0 || (int8_t)rd8(m, a5 + 0x4559u) < 0) { /* 0x042840..0x04284A */
                    uint16_t bit = rd16(m, ent);                   /* 0x042852 move.w ([a3]),d1 */
                    uint16_t mask = rd16(m, a5 + 0x45BCu);         /* 0x042856 move.w $45bc(a5),d0 */
                    r->a[0] = rd32(m, ent + 12u);                  /* 0x04284C movea.l ([a3],$c),a0 */
                    r->d[1] = set_word(r->d[1], bit);
                    r->d[0] = set_word(r->d[0], mask);
                    if ((mask & (1u << (bit & 31u))) != 0u) {      /* 0x04285A..0x04285C btst.l d1,d0 ; bne.b $4286e */
                        got_alt = 1;
                    }
                }
                if (!got_alt) {
                    r->a[0] = rd32(m, ent + 8u);                   /* 0x04285E movea.l ([a3],$8),a0 */
                    r->d[0] = set_word(r->d[0], rd16(m, a6 - 0x40u)); /* 0x042864 move.w -$40(a6),d0 */
                    r->d[1] = set_word(r->d[1], d7w);              /* 0x042868 move.w d7,d1 */
                    push_long(m, r, 0x0004286Eu);                  /* 0x04286A jsr $432ca(pc) */
                    sKk_0432CA(m, r);
                }
                r->a[0] += 2u;                                     /* 0x04286E addq.l #$2,a0 */
                d0w = (uint16_t)(d7w << 7);                        /* 0x042870..0x042872 move.w d7,d0 ; lsl.w #$7,d0 */
                r->a[1] = 0x0041AD50u + (uint32_t)(int32_t)(int16_t)d0w; /* 0x042874..0x04287A lea.l $41ad50.l,a1 ; adda.w d0,a1 */
                if (rd16(m, a6 - 0x40u) == 0u) {                   /* 0x04287C..0x042880 tst.w -$40(a6) ; bne.b $42888 */
                    d0w = (uint16_t)(d0w + 0x6084u);               /* 0x042882 addi.w #$6084,d0 */
                } else {
                    d0w = (uint16_t)(d0w + 0x6504u);               /* 0x042888 addi.w #$6504,d0 */
                    r->a[1] += 0x0480u;                            /* 0x04288C lea.l $480(a1),a1 */
                }
                r->d[0] = set_word(r->d[0], d0w);
                d2 = rd32(m, r->a[7]);                             /* 0x042890 move.l (a7),d2 */
                {
                    int16_t fade = (int16_t)(uint16_t)((uint16_t)d2 - 0x0200u); /* 0x042892 subi.w #$200,d2 */
                    fade >>= 2;                                    /* 0x042896 asr.w #$2,d2 */
                    if (fade < 0) {                                /* 0x042898 bpl.b $4289c */
                        d2 = 0u;                                   /* 0x04289A moveq #$0,d2 */
                    } else {
                        d2 = set_word(d2, (uint16_t)fade);
                    }
                }
                r->d[2] = d2;
                r->d[1] = 0x1Eu;                                   /* 0x04289C moveq #$1e,d1 */
                push_long(m, r, 0x000428A4u);                      /* 0x04289E jsr $2a060.l */
                if (Kk_02A060(m, r) < 0) {
                    return -1;
                }
                r->d[1] = rd32(m, r->a[7]);                        /* 0x0428A4 move.l (a7)+,d1 */
                r->a[7] += 4u;
                d1w = (uint16_t)r->d[1];
            }
        }

        r->d[0] = set_word(r->d[0], rd16(m, a6 - 0x18u));          /* 0x0428A6 move.w -$18(a6),d0 */
        push_long(m, r, 0x000428B0u);                              /* 0x0428AA jsr $2a182.l */
        if (Kk_02A182(m, r) < 0) {
            return -1;
        }
        d4 = (uint32_t)((int32_t)r->d[0] >> 6);                    /* 0x0428B0..0x0428B2 asr.l #$6,d0 ; move.l d0,d4 */
        r->d[4] = d4;

        r->d[0] = set_word(r->d[0], (uint16_t)d6);                 /* 0x0428B4 move.w d6,d0 */
        push_long(m, r, 0x000428BCu);                              /* 0x0428B6 jsr $2a1e0.l */
        if (Kk_02A1E0(m, r) < 0) {
            return -1;
        }
        d0 = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)d4); /* 0x0428BC muls.w d4,d0 */
        d0 = (uint32_t)((int32_t)d0 >> 8);                         /* 0x0428BE asr.l #$8,d0 */
        d0 = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)scale4);   /* 0x0428C0 muls.w -$4(a6),d0 */
        d0 = (uint32_t)((int32_t)d0 >> 8);                         /* 0x0428C4 asr.l #$8,d0 */
        d0 += rd32(m, a6 - 0x10u);                                 /* 0x0428C6 add.l -$10(a6),d0 */
        d2 = d0;                                                   /* 0x0428CA move.l d0,d2 */

        r->d[0] = set_word(r->d[0], (uint16_t)d6);                 /* 0x0428CC move.w d6,d0 */
        push_long(m, r, 0x000428D4u);                              /* 0x0428CE jsr $2a182.l */
        if (Kk_02A182(m, r) < 0) {
            return -1;
        }
        d0 = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)scale4); /* 0x0428D4 muls.w -$4(a6),d0 */
        d0 = (uint32_t)((int32_t)d0 >> 8);                         /* 0x0428D8 asr.l #$8,d0 */
        d0 += rd32(m, a6 - 0x0Cu);                                 /* 0x0428DA add.l -$c(a6),d0 */
        d3 = d0;                                                   /* 0x0428DE move.l d0,d3 */

        d2 = divs_w(d2, (int32_t)d2, (int16_t)d1w);                /* 0x0428E0 divs.w d1,d2 */
        if (rd16(m, a6 - 0x40u) == 0u) {                           /* 0x0428E2..0x0428E6 tst.w -$40(a6) ; bne.b $428ea */
            d2 = set_word(d2, (uint16_t)(-(int16_t)(uint16_t)d2)); /* 0x0428E8 neg.w d2 */
        }
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 0x00A0u));     /* 0x0428EA addi.w #$a0,d2 */
        r->d[2] = d2;

        d3 = divs_w(d3, (int32_t)d3, (int16_t)d1w);                /* 0x0428EE divs.w d1,d3 */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 0x0080u));     /* 0x0428F0 addi.w #$80,d3 */
        r->d[3] = d3;

        d0 = divs_w(r->d[0], 0x00020000, (int16_t)d1w);            /* 0x0428F4..0x0428FA move.l #$20000,d0 ; divs.w d1,d0 */
        r->d[0] = d0;
        {
            int16_t inv = (int16_t)(0x0100u - (uint16_t)d0);       /* 0x0428FC..0x042900 move.w #$100,d4 ; sub.w d0,d4 */
            if (inv < 0) {                                         /* 0x042902 bpl.b $42906 */
                d4 = 0u;                                           /* 0x042904 moveq #$0,d4 */
            } else {
                d4 = set_word(d4, (uint16_t)inv);
            }
        }
        scale_b = (uint8_t)d4;                                     /* 0x042906 move.b d4,d0 */
        d4 = (((uint32_t)((scale_b << 8) | scale_b)) << 16) | (uint16_t)(-(int16_t)d1w); /* 0x042908..0x042910 lsl.w #8,d4 ; move.b d0,d4 ; swap d4 ; move.w d1,d4 ; neg.w d4 */
        r->d[4] = d4;

        if (rd16(m, a6 - 0x3Eu) == d7w && rd8(m, a6 - 0x3Bu) != 0u) { /* 0x042912..0x04291C cmp.w -$3e(a6),d7 ; tst.b -$3b(a6) */
            d5w = (rd16(m, a6 - 0x40u) == 0u) ? 0x0324u : 0x0226u; /* 0x04291E..0x04292A */
        } else {
            d5w = (uint16_t)(d7w * 2u);                            /* 0x04292E..0x042930 move.w d7,d5 ; add.w d5,d5 */
            d5w = (uint16_t)(d5w + ((rd16(m, a6 - 0x40u) == 0u) ? 0x0382u : 0x0294u)); /* 0x042932..0x04293E */
        }
        r->d[5] = set_word(r->d[5], d5w);

        {
            uint32_t ent = rd32(m, a3);
            if (rd16(m, 0x001FFFFEu) == 1u) {                      /* 0x042942..0x04294A cmpi.w #1,$1ffffe.l ; beq.b $4295a */
                /* 0x04295A (no capture reaches it yet, not counted) */
                r->d[0] = set_word(r->d[0], rd16(m, ent + 2u));    /* 0x04295A move.w ([a3],$2),d0 */
                push_long(m, r, 0x00042966u);                      /* 0x042960 jsr $3e3c.l */
            } else {
                r->d[0] = set_word(r->d[0], rd16(m, ent + 4u));    /* 0x04294C move.w ([a3],$4),d0 */
                push_long(m, r, 0x00042958u);                      /* 0x042952 jsr $3e3c.l */
            }
            if (Kk_003E3C(m, r) < 0) {
                return -1;
            }
        }

next_slot:
        a3 += 4u;                                                  /* 0x042966 addq.l #$4,a3 */
        r->a[3] = a3;
        d7w = (uint16_t)(d7w + 1u);                                /* 0x042968 addq.w #$1,d7 */
        r->d[7] = set_word(r->d[7], d7w);
    }

    r->a[7] += 4u;                                                 /* 0x042972 rts */
    return 0;
}
