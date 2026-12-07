/* ROM 0x03116A: render beam trail history as interpolated 1x/2x/4x sprite chains */
#include "gl_auto.h"

static uint32_t divs16(uint32_t dividend, uint16_t divisor)
{
    int16_t sdiv = (int16_t)divisor;
    int32_t num = (int32_t)dividend;
    int32_t q;
    int32_t rem;

    if (sdiv == 0) {
        return dividend;
    }
    q = num / (int32_t)sdiv;
    if (q < -32768 || q > 32767) {
        return dividend;
    }
    rem = num % (int32_t)sdiv;
    return (((uint32_t)(uint16_t)rem) << 16) | (uint16_t)q;
}

/* 0x031E80 */
static int sGl_031E80(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t saved_a6 = r->a[6];
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint32_t a2;
    uint32_t a3;
    uint32_t d6;
    uint16_t d5w;
    uint16_t d7w;

    push_long(m, r, saved_a6);                        /* 0x031E80 move.l a6,-(a7) */

    a1 = rd32(m, a5 + 0x6204u) + 0x20u;                 /* 0x031E82..031E86 */
    a2 = 0x00035050u;                                   /* 0x031E8A */
    d6 = rd32(m, a5 - 0x2968u);                         /* 0x031E90 */
    a3 = a4 + 0x80u;                                    /* 0x031E94 */
    d5w = rd16(m, 0x000C7384u);                         /* 0x031E98 */
    if (rd32(m, a4 + 0x54u) != 0x00404B14u) {           /* 0x031E9E */
        d5w = (uint16_t)(d5w + 0x1Eu);                  /* 0x031EA8 */
    }
    r->a[1] = a1;
    r->a[2] = a2;
    r->d[6] = d6;
    r->d[5] = set_word(r->d[5], d5w);

    d7w = 3u;                                           /* 0x031EAC moveq #3,d7 */
    do {
        uint32_t d0 = rd32(m, a3);                      /* 0x031EAE */
        r->d[0] = d0;
        if (d0 != 0u && a0 > a1) {                      /* 0x031EB0..031EB8 */
            static const uint16_t k_flags[4] = { 0x0010u, 0x0210u, 0x0110u, 0x0310u };
            uint32_t a6 = d0;
            uint32_t d1 = rd8(m, a3 + 0x0Fu);
            uint16_t d1w;
            uint8_t mode;
            uint16_t div_w;
            int32_t sx;
            int32_t sy;

            d1 = (uint32_t)(uint16_t)(d1 << 6);
            d1w = rd16(m, a2 + (uint32_t)(int32_t)(int16_t)d1 + 2u);
            r->d[1] = set_word(d1, d1w);

            mode = rd8(m, a3 + 0x0Eu);
            if (mode >= 4u) {
                return -1;
            }
            a0 -= 8u;
            wr16(m, a0, (uint16_t)(k_flags[mode] | rd8(m, a4 + 0x51u)));

            div_w = rd16(m, a3 + 0x0Cu);
            sx = (int32_t)(int16_t)rd16(m, a6 + 2u) << 8;
            if ((mode & 1u) != 0u) {
                sx = -sx;
            }
            sx = (int32_t)((uint32_t)sx + rd32(m, a3 + 4u) + rd32(m, a3 + 0x10u));
            wr32(m, a3 + 4u, (uint32_t)sx);
            d0 = divs16((uint32_t)sx - d6, div_w);
            a0 -= 2u;
            wr16(m, a0, (uint16_t)(((uint16_t)d0 - d1w) & 0x0FFFu));

            sy = (int32_t)(int16_t)rd16(m, a6 + 4u) << 8;
            if ((mode & 2u) != 0u) {
                sy = -sy;
            }
            sy = (int32_t)((uint32_t)sy + rd32(m, a3 + 8u) + rd32(m, a3 + 0x14u));
            wr32(m, a3 + 8u, (uint32_t)sy);
            d0 = divs16((uint32_t)sy, div_w);
            a0 -= 2u;
            wr16(m, a0, (uint16_t)(((uint16_t)d0 - d1w) & 0x0FFFu));

            a0 -= 2u;
            wr16(m, a0, rd8(m, a3 + 0x0Fu));
            d0 = (uint16_t)(rd16(m, a6) + d5w);
            a0 -= 2u;
            wr16(m, a0, d0);
            r->d[0] = d0;

            a6 += 6u;
            wr32(m, a3, a6);
            if ((int16_t)rd16(m, a6) < 0) {
                wr32(m, a3, 0u);
            }
        }
        a3 += 0x18u;
        d7w = (uint16_t)(d7w - 1u);
    } while (d7w != 0xFFFFu);

    r->a[0] = a0;
    r->a[3] = a3;
    r->d[7] = set_word(r->d[7], d7w);
    r->a[6] = saved_a6;
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

static uint32_t swap32(uint32_t v)
{
    return (v >> 16) | (v << 16);
}

int Gl_03116A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t saved_a6;
    uint32_t a0;
    uint32_t a1;
    uint32_t a2;
    uint32_t a3;
    uint16_t d0w;
    uint16_t d1w;
    uint32_t d2;
    uint32_t d3;
    uint32_t d4;
    uint32_t d5;
    uint32_t d6;
    uint16_t d7w;

    push_long(m, r, 0x0003116Eu);                       /* 0x03116A jsr $31e80(pc) */
    if (sGl_031E80(m, r) < 0) {
        return -1;
    }

    a0 = r->a[0];
    a1 = a0 - 0x02C0u;                                  /* 0x03116E lea -$2c0(a0),a1 */
    r->a[1] = a1;
    if (a1 <= rd32(m, a5 + 0x6204u)) {                  /* 0x031172 cmpa.l $6204(a5),a1 ; bhi.b $3117a */
        r->a[7] += 4u;                                  /* 0x031178 rts */
        return 0;
    }

    saved_a6 = r->a[6];
    push_long(m, r, saved_a6);                          /* 0x03117A move.l a6,-(a7) */
    wr16(m, a4 + 0x20u, 0u);                            /* 0x03117C clr.w $20(a4) */
    if (rd32(m, a4 + 0x54u) == 0x00404B14u) {           /* 0x031180 cmpi.l #$404b14,$54(a4) ; bne.b $31192 */
        wr16(m, a4 + 0x1Cu, 2u);                        /* 0x03118A move.w #2,$1c(a4) */
    } else {
        wr16(m, a4 + 0x1Cu, 0x1Cu);                     /* 0x031192 move.w #$1c,$1c(a4) */
    }

    d7w = 0x000Au;                                      /* 0x031198 moveq #$a,d7 */
    d0w = rd16(m, a4 + 0x1Au);                          /* 0x03119A move.w $1a(a4),d0 */
    if ((int16_t)d0w >= 0) {                            /* 0x03119E bmi.b $311b4 */
        d0w = (uint16_t)(d0w - 4u);                     /* 0x0311A0 subq.w #4,d0 */
        if ((int16_t)d0w < 0) {                         /* 0x0311A2 bmi.w $312aa */
            r->d[0] = set_word(r->d[0], d0w);
            r->d[7] = d7w;
            r->a[6] = saved_a6;
            r->a[7] += 4u;                              /* 0x0312AA movea.l (a7)+,a6 */
            r->a[7] += 4u;                              /* 0x0312AC rts */
            return 0;
        }
        d7w = d0w;                                      /* 0x0311A6 move.w d0,d7 */
        d0w = (uint16_t)((uint16_t)(-d0w + 0x000Au) * 2u); /* 0x0311A8..0311AE */
        wr16(m, a4 + 0x1Cu, (uint16_t)(rd16(m, a4 + 0x1Cu) + d0w)); /* 0x0311B0 add.w d0,$1c(a4) */
    }

    d0w = (uint16_t)((r->d[0] & 0xFF00u) | rd8(m, a4 + 0x50u)); /* 0x0311B4 move.b $50(a4),d0 */
    wr8(m, a4 + 0x1Du, (uint8_t)(rd8(m, a4 + 0x1Du) | (uint8_t)d0w)); /* 0x0311B8 or.b d0,$1d(a4) */

    a3 = a4 + 0x0118u;                                  /* 0x0311BC lea $118(a4),a3 */
    a2 = rd32(m, a4 + 0x14u);                           /* 0x0311C0 movea.l $14(a4),a2 */
    d6 = divs16(rd32(m, a2) - rd32(m, a5 - 0x2968u), rd16(m, a2 + 4u)); /* 0x0311C4..0311CA */
    push_word(m, r, d7w);                               /* 0x0311CE move.w d7,-(a7) */

    d1w = (uint16_t)r->d[1];
    d2 = r->d[2];
    d3 = r->d[3];
    d4 = r->d[4];
    d5 = r->d[5];

    for (;;) {
        uint16_t d6w;
        uint16_t d4w;
        uint16_t d3w;
        uint16_t d2w;
        uint16_t loop_cnt;
        uint32_t a6;

        a1 = a2;                                        /* 0x0311D0 lea (a2),a1 */
        a2 -= 0x0Cu;                                    /* 0x0311D2 lea -$c(a2),a2 */
        if (a2 < a3) {                                  /* 0x0311D6 cmpa.l a3,a2 ; bcc.b $311de */
            a2 = a4 + 0x019Cu;                          /* 0x0311DA lea $19c(a4),a2 */
        }
        d5 = divs16(rd32(m, a2) - rd32(m, a5 - 0x2968u), rd16(m, a2 + 4u)); /* 0x0311DE..0311E4 */

        d0w = (uint16_t)(rd16(m, a2 + 6u) + 0x00D0u);   /* 0x0311E8..0311EC */
        if (d0w > 0x01A0u ||                            /* 0x0311F0 cmpi.w #$1a0,d0 ; bhi.w $31204 */
            (d0w = (uint16_t)((uint16_t)d5 + 0x00A0u)) > 0x0140u) { /* 0x0311F8..031202 */
            wr16(m, a4 + 0x20u, (uint16_t)(rd16(m, a4 + 0x20u) + 1u)); /* 0x031204 addq.w #1,$20(a4) */
            goto loop_next;
        }

        a0 -= 0x10u;                                    /* 0x03120C lea -$10(a0),a0 */
        wr16(m, a0 + 2u, rd16(m, a2 + 0x0Au));          /* 0x031210 move.w $a(a2),$2(a0) */
        d1w = rd16(m, a4 + 0x1Cu);                      /* 0x031216 move.w $1c(a4),d1 */
        d0w = rd16(m, a2 + 8u);                         /* 0x03121A move.w $8(a2),d0 */
        d2w = (uint16_t)d5;                             /* 0x03121E move.w d5,d2 */
        d6w = (uint16_t)((uint16_t)d6 - (uint16_t)d5);  /* 0x031220 sub.w d5,d6 */
        if ((int16_t)d6w >= 0) {                        /* 0x031222 bmi.b $3122c */
            d2w = (uint16_t)(d2w - rd16(m, (uint32_t)(0x00031726 + (int32_t)(int16_t)d0w * 2))); /* 0x031224 */
        } else {
            d6w = (uint16_t)(-d6w);                     /* 0x03122C neg.w d6 */
            d2w = (uint16_t)(d2w - rd16(m, (uint32_t)(0x00031746 + (int32_t)(int16_t)d0w * 2))); /* 0x03122E */
            d1w |= 0x0200u;                             /* 0x031234 ori.w #$200,d1 */
        }
        d2w &= 0x0FFFu;                                 /* 0x031238 andi.w #$fff,d2 */
        d2 = set_word(d2, d2w);
        wr16(m, a0 + 6u, d2w);                          /* 0x03123C move.w d2,$6(a0) */
        d7w = (uint16_t)(d6w + d0w);                    /* 0x031240..031242 */
        d6 = set_word(d6, d6w);

        if ((int16_t)d7w < 0x0F) {                      /* 0x031244 cmpi.w #$f,d7 ; bge.b $312ae */
            d3w = rd16(m, a2 + 6u);                     /* 0x03124A */
            d4w = (uint16_t)(rd16(m, a1 + 6u) - d3w);   /* 0x03124E..031252 */
            if ((int16_t)d4w >= 0) {
                d3w = (uint16_t)(d3w - rd16(m, (uint32_t)(0x00031726 + (int32_t)(int16_t)d0w * 2)));
            } else {
                d4w = (uint16_t)(-d4w);
                d3w = (uint16_t)(d3w - rd16(m, (uint32_t)(0x00031746 + (int32_t)(int16_t)d0w * 2)));
                d1w |= 0x0100u;
            }
            d3w &= 0x0FFFu;
            d3 = set_word(d3, d3w);
            wr16(m, a0 + 4u, d3w);
            d7w = (uint16_t)(d4w + d0w);
            d4 = set_word(d4, d4w);
            if ((int16_t)d7w < 0x0F) {                  /* 0x031278 cmpi.w #$f,d7 ; bge.b $312e4 */
                d0w = (uint16_t)(d0w << 4);             /* 0x03127E */
                a6 = (uint32_t)(0x00031766 + (int32_t)(int16_t)d0w * 2); /* 0x031280 */
                wr16(m, a0 + 8u, d1w);                  /* 0x031286 */
                d4w = rd16(m, (uint32_t)((int32_t)a6 + (int32_t)(int16_t)d4w * 2)); /* 0x03128A */
                d6w = rd16(m, (uint32_t)((int32_t)a6 + (int32_t)(int16_t)d6w * 2)); /* 0x03128E */
                d4w = (uint16_t)((d4w << 4) + d6w);     /* 0x031292..031294 */
                d4 = set_word(d4, d4w);
                d6 = set_word(d6, d6w);
                wr16(m, a0, rd16(m, (uint32_t)(0x00031966 + (int32_t)(int16_t)d4w * 2))); /* 0x031296 */
                goto loop_next;
            }
            goto check_2x_y;
        }

        if ((int16_t)d7w < 0x1E) {                      /* 0x0312AE cmpi.w #$1e,d7 ; bge.w $313fe */
            d3w = rd16(m, a2 + 6u);                     /* 0x0312B6 */
            d4w = (uint16_t)(rd16(m, a1 + 6u) - d3w);
            if ((int16_t)d4w >= 0) {
                d3w = (uint16_t)(d3w - rd16(m, (uint32_t)(0x00031726 + (int32_t)(int16_t)d0w * 2)));
            } else {
                d4w = (uint16_t)(-d4w);
                d3w = (uint16_t)(d3w - rd16(m, (uint32_t)(0x00031746 + (int32_t)(int16_t)d0w * 2)));
                d1w |= 0x0100u;
            }
            d3w &= 0x0FFFu;
            d3 = set_word(d3, d3w);
            wr16(m, a0 + 4u, d3w);
            d7w = (uint16_t)(d4w + d0w);
            d4 = set_word(d4, d4w);

        check_2x_y:
            if ((int16_t)d7w < 0x1E) {                  /* 0x0312E4 cmpi.w #$1e,d7 ; bge.w $31434 */
                uint32_t sd4 = ((uint32_t)d4w << 16) >> 1; /* 0x0312EC..0312F0 */
                uint32_t sd6 = ((uint32_t)d6w << 16) >> 1; /* 0x0312F2..0312F6 */
                uint16_t sel;

                wr16(m, a0 + 8u, d1w);                  /* 0x0312F8 */
                push_long(m, r, sd6);                   /* 0x0312FC movem.l d4/d6,-(a7) */
                push_long(m, r, sd4);
                d4w = (uint16_t)(sd4 >> 16);            /* 0x031300 swap d4 */
                d6w = (uint16_t)(sd6 >> 16);            /* 0x031302 swap d6 */
                wr16(m, a0 - 8u, d1w);                  /* 0x031304 */
                d0w = (uint16_t)(d0w << 4);             /* 0x031308 */
                a6 = (uint32_t)(0x00031766 + (int32_t)(int16_t)d0w * 2); /* 0x03130A */
                d4w = rd16(m, (uint32_t)((int32_t)a6 + (int32_t)(int16_t)d4w * 2)); /* 0x031310 */
                d6w = rd16(m, (uint32_t)((int32_t)a6 + (int32_t)(int16_t)d6w * 2)); /* 0x031314 */
                d4w = (uint16_t)((d4w << 4) + d6w);
                wr16(m, a0, rd16(m, (uint32_t)(0x00031966 + (int32_t)(int16_t)d4w * 2))); /* 0x03131C */
                wr16(m, a0 - 0x10u, rd16(m, (uint32_t)(0x00031966 + (int32_t)(int16_t)d4w * 2))); /* 0x031322 */
                r->a[7] += 8u;                          /* 0x03132A movem.l (a7)+,d4/d6 */
                d4 = sd4;
                d6 = sd6;

                sel = d1w >> 8;                         /* 0x03132E lsr.w #8,d1 */
                d1w = sel;
                /* 0x031330 jmp ([$31336,pc,d1.w*4]) */
                wr16(m, a0 - 0x0Eu, rd16(m, a2 + 0x0Au));
                d2 = (uint32_t)d2w << 16;               /* swap d2 ; clr.w d2 */
                d2 = ((sel & 2u) != 0u) ? (d2 - d6) : (d2 + d6);
                d2 = swap32(d2);
                d2w = (uint16_t)d2 & 0x0FFFu;
                d2 = set_word(d2, d2w);
                wr16(m, a0 - 0x0Au, d2w);

                d3 = (uint32_t)d3w << 16;               /* swap d3 ; clr.w d3 */
                d3 = ((sel & 1u) != 0u) ? (d3 - d4) : (d3 + d4);
                d3 = swap32(d3);
                d3w = (uint16_t)d3 & 0x0FFFu;
                d3 = set_word(d3, d3w);
                wr16(m, a0 - 0x0Cu, d3w);

                a0 -= 0x10u;
                goto loop_next;
            }
            goto case_4x;
        }

        /* 0x0313FE..031432 */
        if ((int16_t)d7w > 0x3C) {
            d6 = 0x3Cu;                                 /* 0x031404 moveq #$3c,d6 */
            d6w = 0x3Cu;
        }
        d3w = rd16(m, a2 + 6u);
        d4w = (uint16_t)(rd16(m, a1 + 6u) - d3w);
        if ((int16_t)d4w >= 0) {
            d3w = (uint16_t)(d3w - rd16(m, (uint32_t)(0x00031726 + (int32_t)(int16_t)d0w * 2)));
        } else {
            d4w = (uint16_t)(-d4w);
            d3w = (uint16_t)(d3w - rd16(m, (uint32_t)(0x00031746 + (int32_t)(int16_t)d0w * 2)));
            d1w |= 0x0100u;
        }
        d3w &= 0x0FFFu;
        d3 = set_word(d3, d3w);
        wr16(m, a0 + 4u, d3w);
        d7w = (uint16_t)(d4w + d0w);
        d4 = set_word(d4, d4w);

    case_4x:
        if ((int16_t)d7w > 0x3C) {                      /* 0x031434 cmpi.w #$3c,d7 ; ble.b $3143c */
            d4 = 0x3Cu;                                 /* 0x03143A moveq #$3c,d4 */
            d4w = 0x3Cu;
        }
        {
            uint32_t sd4 = ((uint32_t)d4w << 16) >> 2;  /* 0x03143C..031440 */
            uint32_t sd6 = ((uint32_t)d6w << 16) >> 2;  /* 0x031446..03144A */
            uint16_t sel;
            uint16_t tile;
            int step;

            wr16(m, a0 + 8u, d1w);                      /* 0x031442 */
            wr16(m, a0 - 8u, d1w);                      /* 0x03144C */
            push_long(m, r, sd6);                       /* 0x031450 movem.l d4/d6,-(a7) */
            push_long(m, r, sd4);
            d4w = (uint16_t)(sd4 >> 16);                /* 0x031454 */
            d6w = (uint16_t)(sd6 >> 16);                /* 0x031456 */
            wr16(m, a0 - 0x18u, d1w);                   /* 0x031458 */
            d0w = (uint16_t)(d0w << 4);                 /* 0x03145C */
            a6 = (uint32_t)(0x00031766 + (int32_t)(int16_t)d0w * 2); /* 0x03145E */
            d4w = rd16(m, (uint32_t)((int32_t)a6 + (int32_t)(int16_t)d4w * 2)); /* 0x031464 */
            wr16(m, a0 - 0x28u, d1w);                   /* 0x031468 */
            d6w = rd16(m, (uint32_t)((int32_t)a6 + (int32_t)(int16_t)d6w * 2)); /* 0x03146C */
            d4w = (uint16_t)((d4w << 4) + d6w);         /* 0x031470..031472 */
            tile = rd16(m, (uint32_t)(0x00031966 + (int32_t)(int16_t)d4w * 2));
            wr16(m, a0, tile);                          /* 0x031474 */
            wr16(m, a0 - 0x10u, tile);                  /* 0x03147A */
            wr16(m, a0 - 0x20u, tile);                  /* 0x031482 */
            wr16(m, a0 - 0x30u, tile);                  /* 0x03148A */
            r->a[7] += 8u;                              /* 0x031492 movem.l (a7)+,d4/d6 */
            d4 = sd4;
            d6 = sd6;

            wr16(m, a0 - 0x0Eu, rd16(m, a2 + 0x0Au));   /* 0x031496 */
            wr16(m, a0 - 0x1Eu, rd16(m, a2 + 0x0Au));   /* 0x03149C */
            sel = d1w >> 8;                             /* 0x0314A2 lsr.w #8,d1 */
            d1w = sel;
            /* 0x0314A4 jmp ([$314aa,pc,d1.w*4]) */
            wr16(m, a0 - 0x2Eu, rd16(m, a2 + 0x0Au));
            d2 = (uint32_t)d2w << 16;
            d3 = (uint32_t)d3w << 16;
            for (step = 0; step < 3; step++) {
                uint32_t off = (uint32_t)(step + 1) * 0x10u;
                if (step > 0) {
                    d2 = swap32(d2);
                    d3 = swap32(d3);
                }
                d2 = ((sel & 2u) != 0u) ? (d2 - d6) : (d2 + d6);
                d2 = swap32(d2);
                d2w = (uint16_t)d2 & 0x0FFFu;
                d2 = set_word(d2, d2w);
                wr16(m, a0 - off + 6u, d2w);

                d3 = ((sel & 1u) != 0u) ? (d3 - d4) : (d3 + d4);
                d3 = swap32(d3);
                d3w = (uint16_t)d3 & 0x0FFFu;
                d3 = set_word(d3, d3w);
                wr16(m, a0 - off + 4u, d3w);
            }
            a0 -= 0x30u;
        }

    loop_next:
        d6 = set_word(d6, (uint16_t)d5);                /* 0x03129C move.w d5,d6 */
        wr16(m, a4 + 0x1Cu, (uint16_t)(rd16(m, a4 + 0x1Cu) + 2u)); /* 0x03129E addq.w #2,$1c(a4) */
        loop_cnt = (uint16_t)(rd16(m, r->a[7]) - 1u);   /* 0x0312A2 subq.w #1,(a7) */
        wr16(m, r->a[7], loop_cnt);
        if ((int16_t)loop_cnt < 0) {                    /* 0x0312A4 bpl.w $311d0 */
            break;
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = set_word(r->d[7], d7w);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] += 2u;                                      /* 0x0312A8 addq.l #2,a7 */
    r->a[6] = saved_a6;                                 /* 0x0312AA movea.l (a7)+,a6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0312AC rts */
    return 0;
}
