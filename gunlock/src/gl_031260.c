/* ROM 0x031260: beam trail interpolation, entered at the ori-$100/neg-dy branch (0x031260..0x0312AC) */
#include "gl_auto.h"

static uint32_t divs16_260(uint32_t dividend, uint16_t divisor)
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
    return (((uint32_t)(uint16_t)rem) << 16) | (uint16_t)(int16_t)q;
}

static uint32_t swap32_260(uint32_t v)
{
    return (v >> 16) | (v << 16);
}

int Gl_031260(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint32_t d6 = r->d[6];
    uint16_t d7w = (uint16_t)r->d[7];
    uint16_t d3w = (uint16_t)d3;
    uint16_t d4w = (uint16_t)d4;
    uint16_t d6w = (uint16_t)d6;
    uint16_t d2w = (uint16_t)d2;
    uint16_t loop_cnt;
    uint32_t a6;

    /* 0x031260 neg.w d4 */
    d4w = (uint16_t)(0u - d4w);
    /* 0x031262 sub.w $4e2(pc, d0.w * 2), d3 */
    d3w = (uint16_t)(d3w - rd16(m, (uint32_t)(0x00031746 + (int32_t)(int16_t)d0w * 2)));
    d1w |= 0x0100u;                                     /* 0x031268 ori.w #$100,d1 */
    d3w &= 0x0FFFu;                                     /* 0x03126C andi.w #$fff,d3 */
    d3 = set_word(d3, d3w);
    wr16(m, a0 + 4u, d3w);                              /* 0x031270 move.w d3,$4(a0) */
    d7w = (uint16_t)(d4w + d0w);                        /* 0x031274 move.w d4,d7 ; add.w d0,d7 */
    if ((int16_t)d7w >= 0x0F) {                         /* 0x031278 cmpi.w #$f,d7 ; bge.b $312e4 */
        goto check_2x_y;
    }
    d0w = (uint16_t)(d0w << 4);                         /* 0x03127E lsl.w #$4,d0 */
    a6 = (uint32_t)(0x00031766 + (int32_t)(int16_t)d0w * 2); /* 0x031280 lea $4e4(a16,d0.w*2),a6 */
    wr16(m, a0 + 8u, d1w);                              /* 0x031286 move.w d1,$8(a0) */
    d4w = rd16(m, (uint32_t)((int32_t)a6 + (int32_t)(int16_t)d4w * 2)); /* 0x03128A */
    d6w = rd16(m, (uint32_t)((int32_t)a6 + (int32_t)(int16_t)d6w * 2)); /* 0x03128E */
    d4w = (uint16_t)((d4w << 4) + d6w);                 /* 0x031292..0x031294 */
    d4 = set_word(d4, d4w);
    d6 = set_word(d6, d6w);
    wr16(m, a0, rd16(m, (uint32_t)(0x00031966 + (int32_t)(int16_t)d4w * 2))); /* 0x031296 */
    goto loop_next;

    for (;;) {
        a1 = a2;                                        /* 0x0311D0 lea (a2),a1 */
        a2 -= 0x0Cu;                                    /* 0x0311D2 lea -$c(a2),a2 */
        if (a2 < a3) {                                  /* 0x0311D6 cmpa.l a3,a2 ; bcc.b $311de */
            a2 = a4 + 0x019Cu;                          /* 0x0311DA lea $19c(a4),a2 */
        }
        d5 = divs16_260(rd32(m, a2) - rd32(m, a5 - 0x2968u), rd16(m, a2 + 4u)); /* 0x0311DE..0x0311E4 */

        d0w = (uint16_t)(rd16(m, a2 + 6u) + 0x00D0u);   /* 0x0311E8..0x0311EC */
        if (d0w > 0x01A0u ||                            /* 0x0311F0 cmpi.w #$1a0,d0 ; bhi.w $31204 */
            (d0w = (uint16_t)((uint16_t)d5 + 0x00A0u)) > 0x0140u) { /* 0x0311F8..0x031202 */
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
        d7w = (uint16_t)(d6w + d0w);                    /* 0x031240..0x031242 */
        d6 = set_word(d6, d6w);

        if ((int16_t)d7w < 0x0F) {                      /* 0x031244 cmpi.w #$f,d7 ; bge.b $312ae */
            d3w = rd16(m, a2 + 6u);                     /* 0x03124A */
            d4w = (uint16_t)(rd16(m, a1 + 6u) - d3w);   /* 0x03124E..0x031252 */
            if ((int16_t)d4w >= 0) {
                d3w = (uint16_t)(d3w - rd16(m, (uint32_t)(0x00031726 + (int32_t)(int16_t)d0w * 2)));
            } else {
                d4w = (uint16_t)(-d4w);
                d3w = (uint16_t)(d3w - rd16(m, (uint32_t)(0x00031746 + (int32_t)(int16_t)d0w * 2)));
                d1w |= 0x0100u;
            }
            d3w &= 0x0FFFu;                                            /* 0x03126C */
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
                d4w = (uint16_t)((d4w << 4) + d6w);     /* 0x031292..0x031294 */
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
                uint32_t sd4 = ((uint32_t)d4w << 16) >> 1; /* 0x0312EC..0x0312F0 */
                uint32_t sd6 = ((uint32_t)d6w << 16) >> 1; /* 0x0312F2..0x0312F6 */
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
                d2 = swap32_260(d2);
                d2w = (uint16_t)d2 & 0x0FFFu;
                d2 = set_word(d2, d2w);
                wr16(m, a0 - 0x0Au, d2w);

                d3 = (uint32_t)d3w << 16;               /* swap d3 ; clr.w d3 */
                d3 = ((sel & 1u) != 0u) ? (d3 - d4) : (d3 + d4);
                d3 = swap32_260(d3);
                d3w = (uint16_t)d3 & 0x0FFFu;
                d3 = set_word(d3, d3w);
                wr16(m, a0 - 0x0Cu, d3w);

                a0 -= 0x10u;
                goto loop_next;
            }
            goto case_4x;
        }

        /* 0x0313FE..0x031432 */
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
            uint32_t sd4 = ((uint32_t)d4w << 16) >> 2;  /* 0x03143C..0x031440 */
            uint32_t sd6 = ((uint32_t)d6w << 16) >> 2;  /* 0x031446..0x03144A */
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
            d4w = (uint16_t)((d4w << 4) + d6w);         /* 0x031470..0x031472 */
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
                    d2 = swap32_260(d2);
                    d3 = swap32_260(d3);
                }
                d2 = ((sel & 2u) != 0u) ? (d2 - d6) : (d2 + d6);
                d2 = swap32_260(d2);
                d2w = (uint16_t)d2 & 0x0FFFu;
                d2 = set_word(d2, d2w);
                wr16(m, a0 - off + 6u, d2w);

                d3 = ((sel & 1u) != 0u) ? (d3 - d4) : (d3 + d4);
                d3 = swap32_260(d3);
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
    r->a[6] = rd32(m, r->a[7]);                         /* 0x0312AA movea.l (a7)+,a6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0312AC rts */
    return 0;
}
