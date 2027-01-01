/* ROM 0x0AD526: draw lower-half ceiling-chain sprites and update/draw the mode-2 ceiling-break boss/ropes effect. */
#include "pb_auto.h"

/* ROM 0x0AE0BE: look up sprite tile/palette entry D2.w -> A1, fallback D2.w from A0+2 if 0xFFFF. */
static int sub_0AE0BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = 0x000C80DCu;                          /* 0x0AE0BE */
    int16_t d2s = (int16_t)(uint16_t)r->d[2];
    uint16_t d2w;

    a1 = rd32(m, a1 + (uint32_t)(d2s * 4));             /* 0x0AE0C4 */
    d2w = rd16(m, a1);                                  /* 0x0AE0C8 */
    if (d2w == 0xFFFFu) {                               /* 0x0AE0CA..0x0AE0CE */
        d2w = (uint16_t)((uint16_t)rd8(m, r->a[0] + 2u) - 1u + 0x0108u);
        r->d[2] = (uint32_t)d2w;
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }
    a1 += 4u;                                           /* 0x0AE0DE */
    r->a[1] = rd32(m, a1);                              /* 0x0AE0E4 */
    r->a[7] += 4u;                                      /* 0x0AE0E6 */
    return 0;
}

/* ROM 0x0AE0E8: advance animation timer/frame on object A0 for table entry D2.w -> A1/D2.w. */
static int sub_0AE0E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint16_t d2w;
    uint8_t d0b, d1b;

    r->a[7] -= 8u;                                      /* 0x0AE0E8 movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u));         /* 0x0AE0EC */
    a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4));
    d2w = rd16(m, a1);                                  /* 0x0AE0FA */
    a1 += 2u;
    if (d2w == 0xFFFFu) {
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u);
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }

    d0b = rd8(m, a1++);                                 /* 0x0AE112..0x0AE114 */
    if (d0b == 0u) {                                    /* 0x0AE116 */
        r->d[2] = set_word(r->d[2], 0xFFFFu);           /* 0x0AE118 */
    } else {
        d1b = rd8(m, a1++);                             /* 0x0AE11E */
        if (d1b == 0u || d1b <= rd8(m, a0 + 7u)) {
            wr8(m, a0 + 7u, 0u);
            wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u));
        } else {
            wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) + 1u));
        }
        if (d0b <= rd8(m, a0 + 6u)) {
            wr8(m, a0 + 7u, 0u);
            wr8(m, a0 + 6u, 0u);
            wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));
        }
        a1 = rd32(m, a1 + (uint32_t)rd8(m, a0 + 6u) * 4u);
    }

    r->a[1] = a1;
    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0AE156 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                      /* 0x0AE15A rts */
    return 0;
}

/* ROM 0x0AD798: pick chain/ceiling sprite table index D2.w from 0x41F77E and step animation via sub_0AE0E8. */
static int sub_0AD798(const f3mem_t *m, f3regs_t *r)
{
    uint16_t v = rd16(m, 0x0041F77Eu);
    uint16_t d2w;

    switch (v) {
    case 1u:  d2w = 0x0060u; break;                     /* 0x0AD798, 0x0AD7A0, 0x0AD7DA, 0x0AD7DE */
    case 3u:  d2w = 0x0067u; break;                     /* 0x0AD7A2, 0x0AD7AA, 0x0AD7E0, 0x0AD7E4 */
    case 6u:  d2w = 0x0061u; break;                     /* 0x0AD7AC, 0x0AD7B4, 0x0AD7E6, 0x0AD7EA */
    case 8u:  d2w = 0x0062u; break;                     /* 0x0AD7B6, 0x0AD7BE, 0x0AD7F8 */
    case 10u: d2w = 0x0063u; break;                     /* 0x0AD7C0, 0x0AD7C8, 0x0AD7EC, 0x0AD7F0 */
    case 12u: d2w = 0x0064u; break;                     /* 0x0AD7CA, 0x0AD7D2, 0x0AD7F2, 0x0AD7F6 */
    default:  d2w = 0x005Fu; break;                     /* 0x0AD7D4, 0x0AD7D8 */
    }
    r->d[2] = set_word(r->d[2], d2w);
    return sub_0AE0E8(m, r);                            /* 0x0AD7FC jmp $ae0e8 */
}

/* ROM 0x0AD708: draw lower-half ceiling-chain sprites (offset+1 < 0x80 and Y != 0x100) with attr 0. */
static int sub_0AD708(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0041F090u;                          /* 0x0AD708 */
    uint16_t d0w = 7u;                                  /* 0x0AD70E */

    for (;;) {
        r->a[0] = a0;
        r->d[0] = set_word(r->d[0], d0w);
        if (rd8(m, a0 + 1u) < 0x80u && rd16(m, a0 + 0xEu) != 0x0100u) { /* 0x0AD712..0x0AD720 */
            push_long(m, r, 0x000AD726u);               /* 0x0AD722 bsr.w $ad798 */
            sub_0AD798(m, r);

            push_word(m, r, 0u);                        /* 0x0AD726 */
            push_word(m, r, (uint16_t)r->d[2]);         /* 0x0AD72A */
            push_word(m, r, rd16(m, a0 + 0xEu));        /* 0x0AD72C */
            push_word(m, r, rd16(m, a0 + 0xCu));        /* 0x0AD730 */
            push_word(m, r, 0u);                        /* 0x0AD734 */
            push_long(m, r, r->a[1]);                   /* 0x0AD738 */
            push_long(m, r, 0x000AD740u);               /* 0x0AD73A jsr $2a70 */
            if (Pb_002A70(m, r) < 0)
                return -1;
            r->a[7] += 14u;                             /* 0x0AD740 */
        }
        a0 += 0x10u;                                    /* 0x0AD744 */
        d0w = (uint16_t)(d0w - 1u);                     /* 0x0AD74A dbra d0,$ad712 */
        if (d0w == 0xFFFFu)
            break;
    }

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                      /* 0x0AD74E rts */
    return 0;
}

/* ROM 0x0ADB44: update and draw ceiling-break weights, ropes, and falling debris in states 4 and 5. */
static int sub_0ADB44(const f3mem_t *m, f3regs_t *r)
{
    uint16_t st = rd16(m, 0x0041F772u);
    uint32_t a0;
    uint16_t d0w, d1w, d2w, d3w;

    if (st != 4u && st != 5u) {                         /* 0x0ADB44..0x0ADB56 */
        r->a[7] += 4u;                                  /* 0x0ADE24 rts */
        return 0;
    }

    a0 = 0x0041F110u;                                   /* 0x0ADB5A */
    r->a[0] = a0;
    if ((rd8(m, a0) & 0x80u) == 0u) {                   /* 0x0ADB60..0x0ADB64 */
        d0w = (uint16_t)(rd16(m, 0x0041F802u) - 0x0040u); /* 0x0ADB68..0x0ADB6E */
        if ((int16_t)d0w >= 0 && d0w >= 0x0010u) {      /* 0x0ADB72..0x0ADB78 */
            d0w = 0x0010u;                              /* 0x0ADB7A */
            wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x80u));  /* 0x0ADB7E */
            r->d[0] = set_word(r->d[0], d0w);
            r->a[7] -= 8u;                              /* 0x0ADB82 movem.l d0/a0,-(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, a0);
            a0 += 0x10u;                                /* 0x0ADB86 */
            d1w = 0x0035u;                              /* 0x0ADB8C */
            d0w = (uint16_t)(d0w + 8u);                 /* 0x0ADB90 */
            do {
                wr16(m, a0 + 0xEu, d0w);                /* 0x0ADB94 */
                a0 += 0x10u;                            /* 0x0ADB98 */
                d1w = (uint16_t)(d1w - 1u);             /* 0x0ADB9E dbra d1,$adb94 */
            } while (d1w != 0xFFFFu);
            r->d[1] = set_word(r->d[1], d1w);
            r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0ADBA2 movem.l (a7)+,d0/a0 */
            a0 = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            r->a[0] = a0;
            d0w = (uint16_t)r->d[0];
        }
        wr16(m, 0x0041F80Au, d0w);                      /* 0x0ADBA6 */
        wr16(m, a0 + 0xEu, d0w);                        /* 0x0ADBAC */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[2] = set_word(r->d[2], rd16(m, a0 + 2u));  /* 0x0ADBB0 */
        push_long(m, r, 0x000ADBBau);                   /* 0x0ADBB4 jsr $ae0be */
        sub_0AE0BE(m, r);                               /* 0x0ADBBA bra.w $addec */
    } else {
        for (;;) {
            a0 = 0x0041F110u;                           /* 0x0ADBBE */
            r->a[0] = a0;
            if ((rd8(m, a0) & 0x40u) != 0u) {           /* 0x0ADBC4..0x0ADBC8 */
                a0 += 0x10u;                            /* 0x0ADBCC */
                d0w = 0x000Eu;                          /* 0x0ADBD2 */
                for (;;) {
                    uint32_t a2, a3;
                    r->d[0] = set_word(r->d[0], d0w);
                    r->a[0] = a0;
                    r->a[7] -= 8u;                      /* 0x0ADBD6 movem.l d0/a0,-(a7) */
                    wr32(m, r->a[7] + 0u, r->d[0]);
                    wr32(m, r->a[7] + 4u, a0);

                    r->d[2] = set_word(r->d[2], rd16(m, a0 + 2u)); /* 0x0ADBDA */
                    push_long(m, r, 0x000ADBE4u);       /* 0x0ADBDE jsr $ae0e8 */
                    sub_0AE0E8(m, r);

                    a3 = 0x0041F110u;                   /* 0x0ADBE4 */
                    a2 = 0x000ADEC0u;                   /* 0x0ADBEA */
                    d3w = (uint16_t)(rd8(m, a3 + 6u) << 2); /* 0x0ADBF0..0x0ADBF6 */
                    d0w = (uint16_t)(rd16(m, a2 + (uint32_t)(int32_t)(int16_t)d3w) + rd16(m, a3 + 0xCu)); /* 0x0ADBF8..0x0ADBFC */
                    d1w = (uint16_t)(rd16(m, a2 + 2u + (uint32_t)(int32_t)(int16_t)d3w) + rd16(m, a3 + 0xEu)); /* 0x0ADC00..0x0ADC04 */

                    d3w = (uint16_t)(rd16(m, a0 + 8u) << 3); /* 0x0ADC0E..0x0ADC12 */
                    a2 = 0x000ADE28u + (uint32_t)(int32_t)(int16_t)d3w; /* 0x0ADC08..0x0ADC14 */
                    d0w = (uint16_t)(d0w + rd16(m, a2)); /* 0x0ADC16 */
                    wr16(m, a0 + 0xCu, d0w);            /* 0x0ADC18 */
                    d1w = (uint16_t)(d1w + rd16(m, a2 + 2u)); /* 0x0ADC1C */
                    wr16(m, a0 + 0xEu, d1w);            /* 0x0ADC20 */
                    d2w = rd16(m, a2 + 4u);             /* 0x0ADC24 */
                    d3w = (rd16(m, a0 + 8u) >= 5u) ? 1u : 0u; /* 0x0ADC28..0x0ADC34 */

                    r->d[0] = set_word(r->d[0], d0w);
                    r->d[1] = set_word(r->d[1], d1w);
                    r->d[2] = set_word(r->d[2], d2w);
                    r->d[3] = set_word(r->d[3], d3w);
                    r->a[2] = a2;
                    r->a[3] = a3;

                    push_word(m, r, d3w);               /* 0x0ADC38 */
                    push_word(m, r, d2w);               /* 0x0ADC3A */
                    push_word(m, r, d1w);               /* 0x0ADC3C */
                    push_word(m, r, d0w);               /* 0x0ADC3E */
                    push_word(m, r, 0u);                /* 0x0ADC40 */
                    push_long(m, r, r->a[1]);           /* 0x0ADC44 */
                    push_long(m, r, 0x000ADC4Cu);       /* 0x0ADC46 jsr $2a70 */
                    if (Pb_002A70(m, r) < 0)
                        return -1;
                    r->a[7] += 14u;                     /* 0x0ADC4C */

                    r->d[0] = rd32(m, r->a[7] + 0u);    /* 0x0ADC50 movem.l (a7)+,d0/a0 */
                    a0 = rd32(m, r->a[7] + 4u);
                    r->a[7] += 8u;
                    a0 += 0x10u;                        /* 0x0ADC54 */
                    d0w = (uint16_t)((uint16_t)r->d[0] - 1u); /* 0x0ADC5A dbra d0,$adbd6 */
                    if (d0w == 0xFFFFu)
                        break;
                }
                r->d[0] = set_word(r->d[0], d0w);       /* 0x0ADC5E bra.w $adcba */
            } else {
                a0 += 0xB0u;                            /* 0x0ADC62 */
                d0w = 4u;                               /* 0x0ADC68 */
                for (;;) {
                    uint32_t a2;
                    r->d[0] = set_word(r->d[0], d0w);
                    r->a[0] = a0;
                    r->a[7] -= 8u;                      /* 0x0ADC6C movem.l d0/a0,-(a7) */
                    wr32(m, r->a[7] + 0u, r->d[0]);
                    wr32(m, r->a[7] + 4u, a0);

                    r->d[2] = set_word(r->d[2], rd16(m, a0 + 2u)); /* 0x0ADC70 */
                    push_long(m, r, 0x000ADC7Au);       /* 0x0ADC74 jsr $ae0e8 */
                    sub_0AE0E8(m, r);

                    d3w = (uint16_t)(rd16(m, a0 + 8u) << 3); /* 0x0ADC80..0x0ADC84 */
                    a2 = 0x000ADE28u + (uint32_t)(int32_t)(int16_t)d3w; /* 0x0ADC7A..0x0ADC86 */
                    d2w = rd16(m, a2 + 4u);             /* 0x0ADC88 */
                    d3w = 0u;                           /* 0x0ADC8C */
                    r->d[2] = set_word(r->d[2], d2w);
                    r->d[3] = set_word(r->d[3], d3w);
                    r->a[2] = a2;

                    push_word(m, r, 0u);                /* 0x0ADC90 */
                    push_word(m, r, d2w);               /* 0x0ADC92 */
                    push_word(m, r, rd16(m, a0 + 0xEu)); /* 0x0ADC94 */
                    push_word(m, r, rd16(m, a0 + 0xCu)); /* 0x0ADC98 */
                    push_word(m, r, 0u);                /* 0x0ADC9C */
                    push_long(m, r, r->a[1]);           /* 0x0ADCA0 */
                    push_long(m, r, 0x000ADCA8u);       /* 0x0ADCA2 jsr $2a70 */
                    if (Pb_002A70(m, r) < 0)
                        return -1;
                    r->a[7] += 14u;                     /* 0x0ADCA8 */

                    r->d[0] = rd32(m, r->a[7] + 0u);    /* 0x0ADCAC movem.l (a7)+,d0/a0 */
                    a0 = rd32(m, r->a[7] + 4u);
                    r->a[7] += 8u;
                    a0 += 0x10u;                        /* 0x0ADCB0 */
                    d0w = (uint16_t)((uint16_t)r->d[0] - 1u); /* 0x0ADCB6 dbra d0,$adc6c */
                    if (d0w == 0xFFFFu)
                        break;
                }
            }

            a0 = 0x0041F110u + 0x100u;                  /* 0x0ADCBA..0x0ADCC0 */
            d0w = 0x0025u;                              /* 0x0ADCC6 */
            for (;;) {
                r->d[0] = set_word(r->d[0], d0w);
                r->a[0] = a0;
                r->a[7] -= 8u;                          /* 0x0ADCCA movem.l d0/a0,-(a7) */
                wr32(m, r->a[7] + 0u, r->d[0]);
                wr32(m, r->a[7] + 4u, a0);

                if ((rd8(m, a0) & 0x80u) == 0u) {       /* 0x0ADCCE..0x0ADCD2 */
                    uint16_t delay = rd16(m, a0 + 4u);  /* 0x0ADCD6 */
                    if (delay != 0u) {
                        wr16(m, a0 + 4u, (uint16_t)(delay - 1u)); /* 0x0ADCDC, 0x0ADCE2 */
                    } else {
                        uint32_t a2;                    /* 0x0ADCDA beq.b $adce6 */
                        uint8_t step;
                        for (;;) {
                            uint32_t idx = (uint32_t)(rd8(m, a0 + 1u) & 1u); /* 0x0ADCEC..0x0ADCF2 */
                            a2 = rd32(m, 0x000ADED0u + idx * 4u); /* 0x0ADCE6..0x0ADCF6 */
                            step = rd8(m, a2 + (uint32_t)rd8(m, a0 + 9u)); /* 0x0ADCFA..0x0ADD00 */
                            if (step != 0x40u)          /* 0x0ADD04..0x0ADD08 */
                                break;
                            wr8(m, a0 + 9u, 0u);        /* 0x0ADD0A, 0x0ADD0E */
                        }
                        wr16(m, a0 + 0xCu, (uint16_t)(rd16(m, a0 + 0xCu) + (uint16_t)(int16_t)(int8_t)step)); /* 0x0ADD10..0x0ADD12 */
                        wr8(m, a0 + 9u, (uint8_t)(rd8(m, a0 + 9u) + 1u)); /* 0x0ADD16 */

                        for (;;) {
                            uint32_t idx = (uint32_t)(rd8(m, a0 + 1u) & 1u); /* 0x0ADD22..0x0ADD28 */
                            a2 = rd32(m, 0x000ADF28u + idx * 4u); /* 0x0ADD1C..0x0ADD2C */
                            step = rd8(m, a2 + (uint32_t)rd8(m, a0 + 0xBu)); /* 0x0ADD30..0x0ADD36 */
                            if (step != 0x40u)          /* 0x0ADD3A..0x0ADD3E */
                                break;
                            wr8(m, a0 + 0xBu, 0u);      /* 0x0ADD40, 0x0ADD44 */
                        }
                        d1w = (uint16_t)(int16_t)(int8_t)step; /* 0x0ADD46 */
                        {
                            uint16_t y = (uint16_t)(rd16(m, a0 + 0xEu) + d1w); /* 0x0ADD48 */
                            wr16(m, a0 + 0xEu, y);
                            wr8(m, a0 + 0xBu, (uint8_t)(rd8(m, a0 + 0xBu) + 1u)); /* 0x0ADD4C */
                            if (y >= 0x0120u)           /* 0x0ADD52..0x0ADD58 */
                                wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x80u)); /* 0x0ADD5A */
                        }
                        r->d[1] = (uint32_t)d1w;
                        r->a[2] = a2;

                        r->d[2] = set_word(r->d[2], rd16(m, a0 + 2u)); /* 0x0ADD5E */
                        push_long(m, r, 0x000ADD68u);   /* 0x0ADD62 jsr $ae0e8 */
                        sub_0AE0E8(m, r);

                        if (rd16(m, a0 + 2u) == 0x014Au && (rd8(m, a0 + 6u) & 2u) != 0u) { /* 0x0ADD68..0x0ADD76 */
                            push_word(m, r, 1u);        /* 0x0ADD78 */
                            push_word(m, r, (uint16_t)r->d[2]); /* 0x0ADD7C */
                            push_word(m, r, rd16(m, a0 + 0xEu)); /* 0x0ADD7E */
                            push_word(m, r, rd16(m, a0 + 0xCu)); /* 0x0ADD82 */
                            push_word(m, r, 0u);        /* 0x0ADD86 */
                            push_long(m, r, r->a[1]);   /* 0x0ADD8A */
                            push_long(m, r, 0x000ADD92u); /* 0x0ADD8C jsr $2a70 */
                            if (Pb_002A70(m, r) < 0)
                                return -1;
                            r->a[7] += 14u;             /* 0x0ADD92, 0x0ADD96 */
                        } else {
                            push_word(m, r, 0u);        /* 0x0ADD98 */
                            push_word(m, r, (uint16_t)r->d[2]); /* 0x0ADD9C */
                            push_word(m, r, rd16(m, a0 + 0xEu)); /* 0x0ADD9E */
                            push_word(m, r, rd16(m, a0 + 0xCu)); /* 0x0ADDA2 */
                            push_word(m, r, 0u);        /* 0x0ADDA6 */
                            push_long(m, r, r->a[1]);   /* 0x0ADDAA */
                            push_long(m, r, 0x000ADDB2u); /* 0x0ADDAC jsr $2a70 */
                            if (Pb_002A70(m, r) < 0)
                                return -1;
                            r->a[7] += 14u;             /* 0x0ADDB2 */
                        }
                    }
                }

                r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0ADDB6 movem.l (a7)+,d0/a0 */
                a0 = rd32(m, r->a[7] + 4u);
                r->a[7] += 8u;
                a0 += 0x10u;                            /* 0x0ADDBA */
                d0w = (uint16_t)((uint16_t)r->d[0] - 1u); /* 0x0ADDC0 dbra d0,$adcca */
                if (d0w == 0xFFFFu)
                    break;
            }

            a0 = 0x0041F110u;                           /* 0x0ADDC4 */
            r->a[0] = a0;
            r->d[0] = set_word(r->d[0], 0xFFFFu);
            r->d[2] = set_word(r->d[2], rd16(m, a0 + 2u)); /* 0x0ADDCA */
            push_long(m, r, 0x000ADDD4u);               /* 0x0ADDCE jsr $ae0e8 */
            sub_0AE0E8(m, r);

            if ((rd8(m, a0) & 0x04u) == 0u)             /* 0x0ADDD4..0x0ADDD8 */
                break;
            wr8(m, a0 + 7u, 0u);                        /* 0x0ADDDA */
            wr8(m, a0 + 6u, 3u);                        /* 0x0ADDDE */
            wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x40u));  /* 0x0ADDE4, 0x0ADDE8 */
        }
    }

    {
        uint32_t a2 = 0x000ADEC0u;                      /* 0x0ADDEC */
        d3w = (uint16_t)(rd8(m, a0 + 6u) << 2);         /* 0x0ADDF2..0x0ADDF8 */
        d0w = (uint16_t)(rd16(m, a2 + (uint32_t)(int32_t)(int16_t)d3w) + rd16(m, a0 + 0xCu)); /* 0x0ADDFA..0x0ADDFE */
        d1w = (uint16_t)(rd16(m, a2 + 2u + (uint32_t)(int32_t)(int16_t)d3w) + rd16(m, a0 + 0xEu)); /* 0x0ADE02..0x0ADE06 */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        r->d[3] = (uint32_t)d3w;
        r->a[2] = a2;

        push_word(m, r, 0u);                            /* 0x0ADE0A */
        push_word(m, r, (uint16_t)r->d[2]);             /* 0x0ADE0E */
        push_word(m, r, d1w);                           /* 0x0ADE10 */
        push_word(m, r, d0w);                           /* 0x0ADE12 */
        push_word(m, r, 0u);                            /* 0x0ADE14 */
        push_long(m, r, r->a[1]);                       /* 0x0ADE18 */
        push_long(m, r, 0x000ADE20u);                   /* 0x0ADE1A jsr $2a70 */
        if (Pb_002A70(m, r) < 0)
            return -1;
        r->a[7] += 14u;                                 /* 0x0ADE20 */
    }

    r->a[7] += 4u;                                      /* 0x0ADE24 rts */
    return 0;
}

int Pb_0AD526(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x0041F76Eu) != 2u) {                  /* 0x0AD526..0x0AD52E */
        r->a[7] += 4u;                                  /* 0x0AD542 rts */
        return 0;
    }

    r->a[7] -= 36u;                                     /* 0x0AD532 movem.l d0-d3/a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->a[0]);
    wr32(m, r->a[7] + 20u, r->a[1]);
    wr32(m, r->a[7] + 24u, r->a[2]);
    wr32(m, r->a[7] + 28u, r->a[3]);
    wr32(m, r->a[7] + 32u, r->a[4]);

    push_long(m, r, 0x000AD53Au);                       /* 0x0AD536 bsr.w $ad708 */
    if (sub_0AD708(m, r) < 0)
        return -1;
    push_long(m, r, 0x000AD53Eu);                       /* 0x0AD53A bsr.w $adb44 */
    if (sub_0ADB44(m, r) < 0)
        return -1;

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0AD53E movem.l (a7)+,d0-d3/a0-a4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[2] = rd32(m, r->a[7] + 24u);
    r->a[3] = rd32(m, r->a[7] + 28u);
    r->a[4] = rd32(m, r->a[7] + 32u);
    r->a[7] += 36u;
    r->a[7] += 4u;                                      /* 0x0AD542 rts */
    return 0;
}
