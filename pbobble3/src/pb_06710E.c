/* ROM 0x06710E: vsprintf-style formatter (buf, fmt, va_list_ptr) supporting flags, width, precision, %d/%i/%u/%x/%X/%o/%b/%c/%s/%p/%P/%n/%B/%D. */
#include "pb_auto.h"

int Pb_06710E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;
    uint32_t save_sp;
    uint32_t a0 = r->a[0], a1 = r->a[1], a2, a3, a4;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3], d4 = r->d[4], d5 = r->d[5];
    uint16_t cnt;

    push_long(m, r, r->a[6]);                       /* 0x06710E link.w a6, #$ffde */
    a6 = r->a[7];
    r->a[6] = a6;
    r->a[7] = a6 - 0x22u;

    save_sp = r->a[7] - 28u;                        /* 0x067112 movem.l d2-d5/a2-a4, -(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->d[3]);
    wr32(m, save_sp + 8u, r->d[4]);
    wr32(m, save_sp + 12u, r->d[5]);
    wr32(m, save_sp + 16u, r->a[2]);
    wr32(m, save_sp + 20u, r->a[3]);
    wr32(m, save_sp + 24u, r->a[4]);

    a2 = rd32(m, a6 + 0x0Cu);                       /* 0x067116 movea.l $c(a6), a2 */
    a3 = rd32(m, a6 + 0x08u);                       /* 0x06711A movea.l $8(a6), a3 */
    a4 = rd32(m, a6 + 0x10u);                       /* 0x06711E movea.l $10(a6), a4 */

    for (;;) {
        d0 = 0x25u;                                 /* 0x067122 moveq #$25, d0 ('%') */
        for (;;) {
            uint8_t ch = rd8(m, a2);
            if (ch == (uint8_t)d0) {                /* 0x067124..0x067126 cmp.b (a2), d0 ; beq.b $67130 */
                break;
            }
            a2 += 1u;                               /* 0x067128 move.b (a2)+, (a3)+ */
            wr8(m, a3, ch);
            a3 += 1u;
            if (ch == 0u) {                         /* 0x06712A bne.b $67124 */
                a3 -= 1u;                           /* 0x06712C subq.l #$1, a3 */
                goto done;                          /* 0x06712E bra.b $67152 */
            }
        }

        a2 += 1u;                                   /* 0x067130 addq.l #$1, a2 */
        d3 = 0u;                                    /* 0x067132 moveq #$0, d3 */
        d4 = 0u;                                    /* 0x067134 moveq #$0, d4 */

    parse_spec:
        d2 = 0u;                                    /* 0x067136 moveq #$0, d2 */
        {
            uint8_t ch = rd8(m, a2++);              /* 0x067138 move.b (a2)+, d2 */
            d2 = ch;
            if (ch == 0u) {                         /* 0x06713A beq.b $67150 */
                wr8(m, a3, 0u);                     /* 0x067150 clr.b (a3) */
                break;
            }
        }
        d0 = set_word(d0, (uint16_t)d2);            /* 0x06713C move.w d2, d0 */
        {
            uint8_t lo = (uint8_t)d0;
            uint8_t diff = (uint8_t)(lo - 0x20u);   /* 0x06713E subi.b #$20, d0 */
            int n_flag = (diff & 0x80u) != 0u;
            int v_flag = (((lo ^ 0x20u) & (lo ^ diff) & 0x80u) != 0u);
            d0 = (d0 & 0xFFFFFF00u) | diff;
            if (n_flag != v_flag) {                 /* 0x067142 blt.w $6778e */
                wr8(m, a3++, (uint8_t)d2);          /* 0x06778E move.b d2, (a3)+ */
                continue;                           /* 0x067790 bra.w $67122 */
            }
        }
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 * 2u)); /* 0x067146 add.w d0, d0 */
        {
            int16_t jdisp = (int16_t)rd16(m, 0x00067160u + (uint32_t)(int32_t)(int16_t)d0); /* 0x067148 move.w $67160(pc, d0.w), d0 */
            uint32_t target = (uint32_t)((int32_t)0x00067160 + (int32_t)jdisp);
            d0 = set_word(d0, (uint16_t)jdisp);

            switch (target) {
            case 0x00067220u: /* ' ' */
                d0 = 0x20u;
                d3 = set_word(d3, (uint16_t)(d3 | 0x20u));
                goto parse_spec;
            case 0x00067228u: /* '#' */
                d0 = 0x40u;
                d3 = set_word(d3, (uint16_t)(d3 | 0x40u));
                goto parse_spec;
            case 0x00067230u: /* '*' */
                d0 = 0x08u;
                if ((d3 & d0) == 0u) {
                    d4 = rd32(m, a4); a4 += 4u;     /* 0x067236 move.l (a4)+, d4 */
                    d4 = (uint32_t)(int32_t)(int16_t)d4; /* 0x067238 ext.l d4 */
                    if ((int32_t)d4 < 0) {          /* 0x06723A bpl.w $67136 */
                        d4 = 0u - d4; /* 0x06723E neg.l d4 */
                        d0 = 4u;                    /* 0x067240 moveq #$4, d0 */
                        d3 = set_word(d3, (uint16_t)(d3 ^ d0)); /* 0x067242 eor.w d0, d3 */
                    }
                    goto parse_spec;
                }
                if ((int16_t)d3 >= 0) {             /* 0x067248..0x06724A tst.w d3 ; bmi.b $6725a */
                    d5 = rd32(m, a4); a4 += 4u;     /* 0x06724C move.l (a4)+, d5 */
                    d5 = (uint32_t)(int32_t)(int16_t)d5; /* 0x06724E ext.l d5 */
                    if ((int32_t)d5 < 0) {          /* 0x067250 bpl.w $67136 */
                        d5 = 0u;                    /* 0x067254 moveq #$0, d5 */
                    }
                    goto parse_spec;
                }
                d0 = rd32(m, a4); a4 += 4u;         /* 0x06725A move.l (a4)+, d0 */
                d0 = (uint32_t)(int32_t)(int16_t)d0; /* 0x06725C ext.l d0 */
                if ((int32_t)d0 < 0) {              /* 0x06725E bpl.b $67262 */
                    d0 = 0u;                        /* 0x067260 moveq #$0, d0 */
                }
                wr16(m, a6 - 2u, (uint16_t)d0);     /* 0x067262 move.w d0, -$2(a6) */
                goto parse_spec;
            case 0x0006726Au: /* '+' */
                d0 = 0x10u;
                d3 = set_word(d3, (uint16_t)(d3 | 0x10u));
                goto parse_spec;
            case 0x00067272u: /* '-' */
                d0 = 0x04u;
                d3 = set_word(d3, (uint16_t)(d3 | 0x04u));
                goto parse_spec;
            case 0x0006727Au: /* '.' */
                if ((d3 & 0x0008u) == 0u) {         /* 0x06727A..0x06727E bset.b #$3, d3 ; bne.b $67286 */
                    d3 = (d3 & 0xFFFFFF00u) | (uint8_t)(d3 | 0x08u);
                    d5 = 0u;                        /* 0x067280 moveq #$0, d5 */
                    goto parse_spec;
                }
                if ((d3 & 0x8000u) == 0u) {         /* 0x067286..0x06728A bset.b #$f, d3 ; bne.w $67136 */
                    d3 |= 0x8000u;                  /* bset #15, d3 */
                    wr16(m, a6 - 2u, 0u);           /* 0x06728E clr.w -$2(a6) */
                } else {
                    d3 |= 0x8000u;
                }
                goto parse_spec;
            case 0x00067296u: /* '0' */
                d0 = 0x02u;
                d3 = set_word(d3, (uint16_t)(d3 | 0x02u));
                goto parse_spec;
            case 0x0006729Eu: /* 'h' */
                d3 = (d3 & 0xFFFFFF00u) | (uint8_t)(d3 | 0x80u); /* 0x06729E bset.b #$7, d3 */
                goto parse_spec;
            case 0x000672A6u: /* 'l' */
            case 0x000672AAu: /* 'L' */
                goto parse_spec;
            case 0x000672AEu: /* '1'..'9' */
                d0 = set_word(d0, (uint16_t)d2);    /* 0x0672AE move.w d2, d0 */
                d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 - 0x30u); /* 0x0672B0 subi.b #$30, d0 */
                for (;;) {
                    uint8_t ch = rd8(m, a2);        /* 0x0672B4 move.b (a2), d2 */
                    uint8_t diff;
                    int nf, vf;
                    d2 = (d2 & 0xFFFFFF00u) | ch;
                    if (ch == 0u) {                 /* 0x0672B6 beq.w $67150 */
                        wr8(m, a3, 0u);
                        goto finish_loop;
                    }
                    diff = (uint8_t)(ch - 0x30u);   /* 0x0672BA subi.b #$30, d2 */
                    nf = (diff & 0x80u) != 0u;
                    vf = (((ch ^ 0x30u) & (ch ^ diff) & 0x80u) != 0u);
                    d2 = (d2 & 0xFFFFFF00u) | diff;
                    if (nf != vf || (int16_t)(uint16_t)d2 > 9) { /* 0x0672BE..0x0672C4 */
                        break;
                    }
                    d0 = set_word(d0, (uint16_t)(d0 * 2u)); /* 0x0672C6 add.w d0, d0 */
                    d1 = set_word(d1, (uint16_t)d0);        /* 0x0672C8 move.w d0, d1 */
                    d0 = set_word(d0, (uint16_t)(d0 * 4u)); /* 0x0672CA..0x0672CC */
                    d0 = set_word(d0, (uint16_t)(d0 + d1)); /* 0x0672CE add.w d1, d0 */
                    d0 = set_word(d0, (uint16_t)(d0 + d2)); /* 0x0672D0 add.w d2, d0 */
                    a2 += 1u;                               /* 0x0672D2 addq.l #$1, a2 */
                }
                d1 = 0x08u;                                 /* 0x0672D6 moveq #$8, d1 */
                d1 = set_word(d1, (uint16_t)(d1 & d3));     /* 0x0672D8 and.w d3, d1 */
                if (d1 == 0u) {                             /* 0x0672DA bne.b $672e2 */
                    d4 = set_word(d4, (uint16_t)d0);        /* 0x0672DC move.w d0, d4 */
                    goto parse_spec;
                }
                if ((int16_t)d3 >= 0) {                     /* 0x0672E2..0x0672E4 tst.w d3 ; bmi.b $672ec */
                    d5 = set_word(d5, (uint16_t)d0);        /* 0x0672E6 move.w d0, d5 */
                } else {
                    wr16(m, a6 - 2u, (uint16_t)d0);         /* 0x0672EC move.w d0, -$2(a6) */
                }
                goto parse_spec;

            case 0x000672F4u: /* 'b' */
                if ((int8_t)(uint8_t)d3 < 0) {              /* 0x0672F4..0x0672F6 tst.b d3 ; bpl.b $67300 */
                    d1 = rd32(m, a4); a4 += 4u;
                    d2 = (uint16_t)d1;
                } else {
                    d2 = rd32(m, a4); a4 += 4u;
                }
                if (d2 == 0u && ((uint16_t)d3 & 0x08u) != 0u && (uint16_t)d5 == 0u) { /* 0x067302..0x06730C */
                    d1 = 0x08u & d3;
                    d0 = 0u;
                    d1 = 0u;
                    break;
                }
                d1 = 0x08u & d3;
                a1 = d2;                                    /* 0x067316 movea.l d2, a1 */
                a0 = a6 - 2u;                               /* 0x067318 lea.l -$2(a6), a0 */
                d0 = a0;                                    /* 0x06731C move.l a0, d0 */
                do {                                        /* 0x06731E..0x06732C */
                    uint8_t bit = (uint8_t)((d2 & 1u) + 0x30u);
                    d1 = (d1 & 0xFFFFFF00u) | bit;
                    a0 -= 1u;
                    wr8(m, a0, bit);
                    d2 >>= 1;
                } while (d2 != 0u);
                d0 -= a0;                                   /* 0x06732E sub.l a0, d0 */
                d1 = 0x40u & d3;                            /* 0x067330..0x067332 */
                if (d1 != 0u && a1 != 0u) {                 /* 0x067334..0x06733A */
                    a0 -= 1u;
                    wr8(m, a0, 0x30u);                      /* 0x06733E move.b #$30, -(a0) */
                    d0 = set_word(d0, (uint16_t)(d0 + 1u)); /* 0x067342 addq.w #$1, d0 */
                    d1 = 0u;                                /* 0x067344 moveq #$0, d1 */
                }
                break;

            case 0x0006734Au: /* 'o' */
                if ((int8_t)(uint8_t)d3 < 0) {
                    d1 = rd32(m, a4); a4 += 4u;
                    d2 = (uint16_t)d1;
                } else {
                    d2 = rd32(m, a4); a4 += 4u;
                }
                if (d2 == 0u && ((uint16_t)d3 & 0x08u) != 0u && (uint16_t)d5 == 0u) {
                    d0 = 0u;
                    d1 = 0u;
                    break;
                }
                a1 = d2;                                    /* 0x06736C movea.l d2, a1 */
                a0 = a6 - 2u;                               /* 0x06736E lea.l -$2(a6), a0 */
                d0 = a0;                                    /* 0x067372 move.l a0, d0 */
                do {                                        /* 0x067374..0x067382 */
                    uint8_t dig = (uint8_t)((d2 & 7u) + 0x30u);
                    d1 = (d1 & 0xFFFFFF00u) | dig;
                    a0 -= 1u;
                    wr8(m, a0, dig);
                    d2 >>= 3;
                } while (d2 != 0u);
                d0 -= a0;                                   /* 0x067384 sub.l a0, d0 */
                d1 = 0x40u & d3;
                if (d1 != 0u && a1 != 0u) {
                    a0 -= 1u;
                    wr8(m, a0, 0x30u);
                    d0 = set_word(d0, (uint16_t)(d0 + 1u));
                    d1 = 0u;
                }
                break;

            case 0x000673A0u: /* 'c' */
                a4 += 4u;                                   /* 0x0673A0 addq.l #$4, a4 */
                a0 = a4 - 1u;                               /* 0x0673A2 lea.l -$1(a4), a0 */
                d0 = 1u;                                    /* 0x0673A6 moveq #$1, d0 */
                d1 = 0u;                                    /* 0x0673A8 moveq #$0, d1 */
                break;

            case 0x000673AEu: /* 's' */
                d0 = rd32(m, a4); a4 += 4u;                 /* 0x0673AE move.l (a4)+, d0 */
                if (d0 == 0u) {                             /* 0x0673B0 bne.b $673bc */
                    d1 = d0;                                /* 0x0673B2 move.l d0, d1 */
                    d3 &= ~0x08u;                           /* 0x0673B4 bclr.b #$3, d3 */
                    break;
                }
                a0 = d0;                                    /* 0x0673BC movea.l d0, a0 */
                a1 = a0;                                    /* 0x0673BE movea.l a0, a1 */
                if ((d3 & 0x08u) == 0u) {                   /* 0x0673C0..0x0673C4 bclr.b #$3, d3 ; bne.b $673d6 */
                    while (rd8(m, a1++) != 0u) {            /* 0x0673C6..0x0673C8 */
                    }
                    a1 -= a0;                               /* 0x0673CA suba.l a0, a1 */
                    d0 = a1;                                /* 0x0673CC move.l a1, d0 */
                    d0 = set_word(d0, (uint16_t)(d0 - 1u)); /* 0x0673CE subq.w #$1, d0 */
                    d1 = 0u;                                /* 0x0673D0 moveq #$0, d1 */
                } else {
                    d3 &= ~0x08u;
                    for (;;) {                              /* 0x0673D6..0x0673D8 tst.b (a1)+ ; dbeq d5, $673d6 */
                        uint8_t b = rd8(m, a1++);
                        if (b == 0u) {
                            break;
                        }
                        cnt = (uint16_t)(d5 - 1u);
                        d5 = set_word(d5, cnt);
                        if (cnt == 0xFFFFu) {
                            break;
                        }
                    }
                    a1 -= a0;                               /* 0x0673DC suba.l a0, a1 */
                    d0 = a1;                                /* 0x0673DE move.l a1, d0 */
                    d0 = set_word(d0, (uint16_t)(d0 - 1u)); /* 0x0673E0 subq.w #$1, d0 */
                    d1 = 0u;                                /* 0x0673E2 moveq #$0, d1 */
                }
                break;

            case 0x000673E8u: /* 'x' */
            case 0x0006744Cu: /* 'X' */
            {
                uint32_t digits_addr = (target == 0x000673E8u) ? 0x0006743Au : 0x0006749Eu;
                uint32_t prefix_addr = (target == 0x000673E8u) ? 0x0006744Au : 0x000674AEu;
                if ((int8_t)(uint8_t)d3 < 0) {
                    d1 = rd32(m, a4); a4 += 4u;
                    d2 = (uint16_t)d1;
                } else {
                    d2 = rd32(m, a4); a4 += 4u;
                }
                if (d2 == 0u && ((uint16_t)d3 & 0x08u) != 0u && (uint16_t)d5 == 0u) {
                    d0 = 0u;
                    d1 = 0u;
                    break;
                }
                a1 = d2;
                a0 = a6 - 2u;
                d0 = a0;
                do {
                    uint16_t nib = (uint16_t)(d2 & 0x0Fu);
                    uint8_t ch = rd8(m, digits_addr + nib);
                    d1 = (d1 & 0xFFFF0000u) | ch;
                    a0 -= 1u;
                    wr8(m, a0, ch);
                    d2 >>= 4;
                } while (d2 != 0u);
                d0 -= a0;
                d1 = 0x40u & d3;
                if (d1 != 0u && a1 != 0u) {
                    d1 = 2u;
                    a1 = prefix_addr;
                }
                break;
            }

            case 0x000674B0u: /* 'p' */
            case 0x000674E0u: /* 'P' */
            {
                uint32_t digits_addr = (target == 0x000674B0u) ? 0x0006743Au : 0x0006749Eu;
                uint32_t prefix_addr = (target == 0x000674B0u) ? 0x0006744Au : 0x000674AEu;
                a0 = a6 - 2u;
                a1 = digits_addr;
                d2 = rd32(m, a4); a4 += 4u;
                d0 = 7u;
                do {
                    uint16_t nib = (uint16_t)(d2 & 0x0Fu);
                    uint8_t ch = rd8(m, a1 + nib);
                    d1 = (d1 & 0xFFFF0000u) | ch;
                    a0 -= 1u;
                    wr8(m, a0, ch);
                    d2 >>= 4;
                    cnt = (uint16_t)(d0 - 1u);
                    d0 = set_word(d0, cnt);
                } while (cnt != 0xFFFFu);
                d0 = 8u;
                d1 = 0x40u & d3;
                if (d1 != 0u) {
                    d1 = 2u;
                    a1 = prefix_addr;
                }
                break;
            }

            case 0x00067510u: /* 'n' */
                /* 0x067510 (no capture reaches it yet, not counted) */
                d0 = a3 - rd32(m, a6 + 0x08u);
                a0 = rd32(m, a4); a4 += 4u;
                if ((int8_t)(uint8_t)d3 < 0) {
                    wr16(m, a0, (uint16_t)d0);
                } else {
                    wr32(m, a0, d0);
                }
                break;

            case 0x00067528u: /* 'd', 'i' */
                d2 = rd32(m, a4); a4 += 4u;         /* 0x067528 move.l (a4)+, d2 */
                if ((int32_t)d2 < 0) {              /* 0x06752A bpl.b $67540 */
                    d1 = 1u;                        /* 0x06752C moveq #$1, d1 */
                    a1 = 0x000675B8u;               /* 0x06752E lea.l $675b8(pc), a1 */
                    d2 = 0u - d2;                   /* 0x067532 neg.l d2 */
                    if ((int32_t)d2 < 0) {          /* 0x067534 bpl.b $6756e */
                        d0 = 0x0Au;                 /* 0x067536 moveq #$a, d0 */
                        /* DATA 0x0675AE-0x0675BB: ASCII "2147483648-+ \0" read by 0x067538, 0x06752E, 0x06755C, 0x06756A, 0x0676D4 */
                        a0 = 0x000675AEu;           /* 0x067538 lea.l $675ae(pc), a0 */
                        break;                      /* 0x06753C bra.w $67794 */
                    }
                } else {
                    if (d2 == 0u && ((uint16_t)d3 & 0x08u) != 0u && (uint16_t)d5 == 0u) {
                        d0 = 0u;
                        d1 = 0u;
                        break;
                    }
                    d1 = 0x10u & d3;                /* 0x067554 moveq #$10, d1 ; and.w d3, d1 */
                    if (d1 != 0u) {
                        d1 = 1u;
                        a1 = 0x000675B9u;
                    } else {
                        d1 = 0x20u & d3;            /* 0x067562 moveq #$20, d1 ; and.w d3, d1 */
                        if (d1 != 0u) {
                            d1 = 2u;
                            a1 = 0x000675BAu;
                        }
                    }
                }
                a0 = a6 - 2u;                       /* 0x06756E lea.l -$2(a6), a0 */
                push_long(m, r, a0);                /* 0x067572 move.l a0, -(a7) */
                d1 = (d1 >> 16) | (d1 << 16);       /* 0x067574 swap d1 */
                while ((int32_t)d2 > 9) {           /* 0x067598..0x06759C */
                    uint32_t hi = d2 >> 16;
                    uint16_t q_hi = (uint16_t)(hi / 10u);
                    uint16_t rem_hi = (uint16_t)(hi % 10u);
                    uint32_t lo_val = ((uint32_t)rem_hi << 16) | (d2 & 0xFFFFu);
                    uint16_t q_lo = (uint16_t)(lo_val / 10u);
                    uint16_t rem_lo = (uint16_t)(lo_val % 10u);
                    uint8_t dig = (uint8_t)(rem_lo + 0x30u);
                    d1 = (d1 & 0xFFFF0000u) | q_hi;
                    a0 -= 1u;
                    wr8(m, a0, dig);
                    d2 = ((uint32_t)q_hi << 16) | q_lo;
                }
                d2 = (d2 & 0xFFFFFF00u) | (uint8_t)(d2 + 0x30u); /* 0x06759E addi.b #$30, d2 */
                a0 -= 1u;
                wr8(m, a0, (uint8_t)d2);            /* 0x0675A2 move.b d2, -(a0) */
                d1 = (d1 >> 16) | (d1 << 16);       /* 0x0675A4 swap d1 */
                d0 = rd32(m, r->a[7]); r->a[7] += 4u; /* 0x0675A6 move.l (a7)+, d0 */
                d0 -= a0;                           /* 0x0675A8 sub.l a0, d0 */
                break;

            case 0x000675BCu: /* 'u' */
                if ((int8_t)(uint8_t)d3 < 0) {      /* 0x0675BC..0x0675BE tst.b d3 ; bpl.b $675c8 */
                    d1 = rd32(m, a4); a4 += 4u;     /* 0x0675C0 move.l (a4)+, d1 */
                    d2 = (uint16_t)d1;              /* 0x0675C2..0x0675C6 moveq #$0, d2 ; move.w d1, d2 ; bra.b $675ca */
                } else {
                    d2 = rd32(m, a4); a4 += 4u;     /* 0x0675C8 move.l (a4)+, d2 */
                }
                if (d2 == 0u && ((uint16_t)d3 & 0x08u) != 0u && (uint16_t)d5 == 0u) { /* 0x0675CA..0x0675D4 bne.b $675de ; moveq #$8, d1 ; and.w d3, d1 ; beq.b $675de ; tst.w d5 ; bne.b $675de */
                    d0 = 0u;                        /* 0x0675D6 moveq #$0, d0 */
                    d1 = 0u;                        /* 0x0675D8 move.l d0, d1 */
                    break;                          /* 0x0675DA bra.w $67794 */
                }
                a0 = a6 - 2u;                       /* 0x0675DE lea.l -$2(a6), a0 */
                push_long(m, r, a0);                /* 0x0675E2 move.l a0, -(a7) */
                while (d2 > 9u) {                   /* 0x0675E4 bra.b $67610 ; 0x067610..0x067614 moveq #$9, d0 ; cmp.l d2, d0 ; bcs.b $675e6 */
                    uint16_t lsb = (uint16_t)(d2 & 1u); /* 0x0675E6..0x0675E8 moveq #$1, d1 ; and.w d2, d1 */
                    uint32_t half = d2 >> 1;        /* 0x0675EA lsr.l #$1, d2 */
                    uint32_t hi = half >> 16;       /* 0x0675EC..0x0675F0 move.l d2, d0 ; clr.w d0 ; swap d0 */
                    uint16_t q_hi = (uint16_t)(hi / 5u); /* 0x0675F2 divu.w #$5, d0 */
                    uint16_t rem_hi = (uint16_t)(hi % 5u);
                    uint32_t lo_val = ((uint32_t)rem_hi << 16) | (half & 0xFFFFu); /* 0x0675F8 move.w d2, d0 */
                    uint16_t q_lo = (uint16_t)(lo_val / 5u);
                    uint16_t rem_lo = (uint16_t)(lo_val % 5u); /* 0x0675FA..0x0675FE divu.w #$5, d0 ; swap d0 */
                    uint16_t dig = (uint16_t)(rem_lo * 2u + lsb + 0x30u); /* 0x067600..0x067604 add.w d0, d0 ; add.w d1, d0 ; addi.b #$30, d0 */
                    a1 = ((uint32_t)rem_hi << 16) | q_hi; /* 0x0675F6 movea.l d0, a1 */
                    a0 -= 1u;
                    wr8(m, a0, (uint8_t)dig);       /* 0x067608 move.b d0, -(a0) */
                    d2 = ((uint32_t)q_hi << 16) | q_lo; /* 0x06760A..0x06760E move.w a1, d0 ; swap d0 ; move.l d0, d2 */
                }
                d2 = (d2 & 0xFFFFFF00u) | (uint8_t)(d2 + 0x30u); /* 0x067616 addi.b #$30, d2 */
                a0 -= 1u;
                wr8(m, a0, (uint8_t)d2);            /* 0x06761A move.b d2, -(a0) */
                d0 = rd32(m, r->a[7]); r->a[7] += 4u; /* 0x06761C move.l (a7)+, d0 */
                d0 -= a0;                           /* 0x06761E sub.l a0, d0 */
                d1 = 0u;                            /* 0x067620 moveq #$0, d1 */
                break;                              /* 0x067622 bra.w $67794 */

            case 0x00067626u: /* 'B' */
            {
                int skip_hi = 0;
                d0 = rd32(m, a4); a4 += 4u;         /* 0x067626 move.l (a4)+, d0 */
                if (d0 == 0u) {                     /* 0x067628 beq.b $6763c */
                    d0 = 0u; d1 = 0u;
                    break;
                }
                a1 = d0;                            /* 0x06762A movea.l d0, a1 */
                if ((d3 & 0x8000u) == 0u) {         /* 0x06762C..0x067630 bclr.b #$f, d3 ; bne.b $67636 */
                    d2 = 8u;                        /* 0x067632 moveq #$8, d2 */
                } else {
                    d3 &= ~0x8000u;
                    d2 = set_word(d2, rd16(m, a6 - 2u)); /* 0x067636 move.w -$2(a6), d2 */
                    if ((uint16_t)d2 == 0u) {       /* 0x06763A bne.b $67644 */
                        d0 = 0u; d1 = 0u;
                        break;
                    }
                }
                d2 = set_word(d2, (uint16_t)(d2 - 1u)); /* 0x067644 subq.w #$1, d2 */
                {
                    int odd_start = (((uint16_t)d2 & 1u) != 0u); /* 0x067646..0x067648 asr.w #1, d2 ; bcs.b $67654 */
                    d2 = set_word(d2, (uint16_t)((int16_t)d2 >> 1));
                    if (!odd_start) {
                        uint8_t b = rd8(m, a1++);   /* 0x06764A move.b (a1)+, d1 */
                        d1 = (d1 & 0xFFFFFF00u) | (b & 0x0Fu); /* 0x06764C andi.b #$f, d1 */
                        if ((uint8_t)d1 != 0u) {    /* 0x067650 beq.b $67658 */
                            goto bcd_found;
                        }
                        cnt = (uint16_t)(d2 - 1u);  /* 0x067658 dbra d2, $67654 */
                        d2 = set_word(d2, cnt);
                        if (cnt == 0xFFFFu) {
                            goto bcd_all_zero;
                        }
                    }
                    for (;;) {
                        uint8_t b = rd8(m, a1++);   /* 0x067654 move.b (a1)+, d1 */
                        d1 = (d1 & 0xFFFFFF00u) | b;
                        if (b != 0u) {              /* 0x067656 bne.b $6767a */
                            break;
                        }
                        cnt = (uint16_t)(d2 - 1u);  /* 0x067658 dbra d2, $67654 */
                        d2 = set_word(d2, cnt);
                        if (cnt == 0xFFFFu) {
                            goto bcd_all_zero;
                        }
                    }
                bcd_found:
                    a1 -= 1u;                       /* 0x06767A subq.l #$1, a1 */
                    a0 = a6 - 0x22u;                /* 0x06767C lea.l -$22(a6), a0 */
                    d0 = a0;                        /* 0x067680 move.l a0, d0 */
                    skip_hi = ((((uint8_t)d1) >> 4) == 0u); /* 0x067682..0x067684 lsr.b #4, d1 ; beq.b $67690 */
                    for (;;) {
                        if (!skip_hi) {
                            uint8_t hi = (uint8_t)((rd8(m, a1) >> 4) + 0x30u); /* 0x067686..0x06768E */
                            wr8(m, a0++, hi);
                        }
                        skip_hi = 0;
                        {
                            uint8_t lo = (uint8_t)((rd8(m, a1++) & 0x0Fu) + 0x30u); /* 0x067690..0x06769A */
                            d1 = (d1 & 0xFFFFFF00u) | lo;
                            wr8(m, a0++, lo);
                        }
                        cnt = (uint16_t)(d2 - 1u);  /* 0x06769C dbra d2, $67686 */
                        d2 = set_word(d2, cnt);
                        if (cnt == 0xFFFFu) {
                            break;
                        }
                    }
                    {
                        uint32_t tmp = d0;          /* 0x0676A0 exg.l d0, a0 */
                        d0 = a0;
                        a0 = tmp;
                    }
                    d0 -= a0;                       /* 0x0676A2 sub.l a0, d0 */
                    d1 = 0u;                        /* 0x0676A4 moveq #$0, d1 */
                    break;
                bcd_all_zero:
                    if (((uint16_t)d3 & 0x08u) != 0u && (uint16_t)d5 == 0u) {
                        d0 = 0u; d1 = 0u;
                    } else {
                        d0 = 1u;
                        a0 = 0x0006749Eu;           /* '0' */
                        d1 = 0u;
                    }
                }
                break;
            }

            case 0x000676AAu: /* 'D' */
                a0 = a6 - 0x12u;                    /* 0x0676AA lea.l -$12(a6), a0 */
                if ((d3 & 0x08u) == 0u) {           /* 0x0676AE..0x0676B2 bclr.b #$3, d3 ; bne.b $676b8 */
                    d5 = 6u;                        /* 0x0676B4 moveq #$6, d5 */
                    d0 = 0x0Fu;                     /* 0x0676BE moveq #$f, d0 */
                } else {
                    d3 &= ~0x08u;
                    if ((d3 & 0x8000u) == 0u) {     /* 0x0676B8..0x0676BC bclr.b #$f, d3 ; bne.b $676c2 */
                        d0 = 0x0Fu;                 /* 0x0676BE moveq #$f, d0 */
                    } else {
                        d3 &= ~0x8000u;
                        d0 = set_word(d0, rd16(m, a6 - 2u)); /* 0x0676C2 move.w -$2(a6), d0 */
                        if ((int16_t)d0 > 0x1C) {   /* 0x0676C6..0x0676CA */
                            d0 = 0x1Cu;             /* 0x0676CC moveq #$1c, d0 */
                        }
                    }
                }
                d2 = rd32(m, a4);                   /* 0x0676CE move.l (a4), d2 */
                if ((int32_t)d2 < 0) {              /* 0x0676D0 bpl.b $676ee */
                    d1 = 1u;                        /* 0x0676D2 moveq #$1, d1 */
                    a1 = 0x000675B8u;               /* 0x0676D4 lea.l $675b8(pc), a1 */
                    d2 = 0u - d2;                   /* 0x0676D8 neg.l d2 */
                    if ((int32_t)d2 < 0 && (uint16_t)d0 == 0u) { /* 0x0676DA..0x0676DE */
                        a1 = 0x000675B8u;           /* 0x0676E0 lea.l $675b8(pc), a1 */
                        d1 = 9u;                    /* 0x0676E4 moveq #$9, d1 */
                        do {                        /* 0x0676E6..0x0676E8 */
                            a1 -= 1u;
                            a0 -= 1u;
                            wr8(m, a0, rd8(m, a1));
                            cnt = (uint16_t)(d1 - 1u);
                            d1 = set_word(d1, cnt);
                        } while (cnt != 0xFFFFu);
                        goto dec_frac;              /* 0x0676EC bra.b $6773c */
                    }
                } else {
                    d1 = 0x10u & d3;
                    if (d1 != 0u) {
                        d1 = 1u;
                        a1 = 0x000675B9u;
                    } else {
                        d1 = 0x20u & d3;
                        if (d1 != 0u) {
                            d1 = 2u;
                            a1 = 0x000675BAu;
                        }
                    }
                }
                d2 >>= ((uint16_t)d0 & 0x3Fu);      /* 0x067708 lsr.l d0, d2 */
                d1 = (d1 >> 16) | (d1 << 16);       /* 0x06770A swap d1 */
                while ((int32_t)d2 > 9) {           /* 0x06772E..0x067732 */
                    uint32_t hi = d2 >> 16;
                    uint16_t q_hi = (uint16_t)(hi / 10u);
                    uint16_t rem_hi = (uint16_t)(hi % 10u);
                    uint32_t lo_val = ((uint32_t)rem_hi << 16) | (d2 & 0xFFFFu);
                    uint16_t q_lo = (uint16_t)(lo_val / 10u);
                    uint16_t rem_lo = (uint16_t)(lo_val % 10u);
                    uint8_t dig = (uint8_t)(rem_lo + 0x30u);
                    d1 = (d1 & 0xFFFF0000u) | q_hi;
                    a0 -= 1u;
                    wr8(m, a0, dig);
                    d2 = ((uint32_t)q_hi << 16) | q_lo;
                }
                d2 = (d2 & 0xFFFFFF00u) | (uint8_t)(d2 + 0x30u);
                a0 -= 1u;
                wr8(m, a0, (uint8_t)d2);
                d1 = (d1 >> 16) | (d1 << 16);

            dec_frac:
                push_long(m, r, a0);                /* 0x06773C move.l a0, -(a7) */
                a0 = a6 - 0x12u;                    /* 0x06773E lea.l -$12(a6), a0 */
                wr8(m, a0++, 0x2Eu);                /* 0x067742 move.b #$2e, (a0)+ */
                d0 = (uint32_t)(int32_t)(int16_t)(0x1Cu - rd16(m, a6 - 2u)); /* 0x067746..0x067748 */
                d2 = rd32(m, a4); a4 += 4u;         /* 0x06774C move.l (a4)+, d2 */
                if ((int32_t)d2 < 0) {              /* 0x06774E bpl.b $67752 */
                    d2 = 0u - d2;                   /* 0x067750 neg.l d2 */
                }
                d2 <<= ((uint16_t)d0 & 0x3Fu);      /* 0x067752 asl.l d0, d2 */
                for (;;) {                          /* 0x06776E..0x067774 */
                    d2 &= 0x0FFFFFFFu;
                    if (d2 == 0u) {
                        break;
                    }
                    cnt = (uint16_t)(d5 - 1u);
                    d5 = set_word(d5, cnt);
                    if (cnt == 0xFFFFu) {
                        break;
                    }
                    d2 *= 10u;                      /* 0x067756..0x06775E */
                    {
                        uint32_t r4 = (d2 << 4) | (d2 >> 28); /* 0x067762 rol.l #$4, d0 */
                        uint8_t dig = (uint8_t)((r4 & 0x0Fu) + 0x30u);
                        d0 = set_word(d0, (uint16_t)(r4 & 0x0Fu));
                        wr8(m, a0++, dig);
                    }
                }
                d5 = set_word(d5, (uint16_t)(d5 - 1u)); /* 0x067778 subq.w #$1, d5 */
                if ((int16_t)d5 >= 0) {             /* 0x06777A bmi.b $67784 */
                    d0 = 0x30u;                     /* 0x06777C moveq #$30, d0 */
                    do {                            /* 0x06777E..0x067780 */
                        wr8(m, a0++, (uint8_t)d0);
                        cnt = (uint16_t)(d5 - 1u);
                        d5 = set_word(d5, cnt);
                    } while (cnt != 0xFFFFu);
                }
                d0 = a0;                            /* 0x067784 move.l a0, d0 */
                a0 = rd32(m, r->a[7]); r->a[7] += 4u; /* 0x067786 movea.l (a7)+, a0 */
                d0 -= a0;                           /* 0x067788 sub.l a0, d0 */
                break;

            default:                                /* 0x06778E */
                wr8(m, a3++, (uint8_t)d2);
                goto next_outer;
            }
        }

        /* 0x067794 common output formatting */
        d3 = set_word(d3, (uint16_t)(d3 & 0x800Eu)); /* 0x067794 andi.w #$800e, d3 */
        if ((int16_t)d3 < 0) {                      /* 0x067798 bpl.b $677aa */
            d3 &= ~0x8000u;                         /* 0x06779A bclr.b #$f, d3 */
            d2 = set_word(d2, (uint16_t)d0);        /* 0x06779E move.w d0, d2 */
            d2 = set_word(d2, (uint16_t)(d2 - rd16(m, a6 - 2u))); /* 0x0677A0 sub.w -$2(a6), d2 */
            if ((int16_t)d2 > 0) {                  /* 0x0677A4 ble.b $677aa */
                d0 = set_word(d0, (uint16_t)(d0 - d2)); /* 0x0677A6 sub.w d2, d0 */
                a0 += (uint32_t)(int32_t)(int16_t)d2; /* 0x0677A8 adda.w d2, a0 */
            }
        }
        {
            int16_t j2 = (int16_t)rd16(m, 0x000677B2u + (uint32_t)(int32_t)(int16_t)d3); /* 0x0677AA */
            uint32_t t2 = (uint32_t)((int32_t)0x000677B2 + (int32_t)j2);
            d3 = set_word(d3, (uint16_t)j2);

            if (t2 == 0x000677C2u) {                /* precision right-aligned */
                if ((int16_t)d5 > (int16_t)d0) {    /* 0x0677C2..0x0677C4 cmp.w d0, d5 ; ble.b $677fc */
                    d4 = set_word(d4, (uint16_t)(d4 - d5));
                    d4 = set_word(d4, (uint16_t)(d4 - d1));
                    d2 = 0x20u;
                    d4 = set_word(d4, (uint16_t)(d4 - 1u));
                    if ((int16_t)d4 >= 0) {
                        do {
                            wr8(m, a3++, (uint8_t)d2);
                            cnt = (uint16_t)(d4 - 1u);
                            d4 = set_word(d4, cnt);
                        } while (cnt != 0xFFFFu);
                    }
                    d1 = set_word(d1, (uint16_t)(d1 - 1u));
                    if ((int16_t)d1 >= 0) {
                        do {
                            wr8(m, a3++, rd8(m, a1++));
                            cnt = (uint16_t)(d1 - 1u);
                            d1 = set_word(d1, cnt);
                        } while (cnt != 0xFFFFu);
                    }
                    d5 = set_word(d5, (uint16_t)(d5 - d0));
                    d2 = 0x30u;
                    d5 = set_word(d5, (uint16_t)(d5 - 1u));
                    if ((int16_t)d5 >= 0) {
                        do {
                            wr8(m, a3++, (uint8_t)d2);
                            cnt = (uint16_t)(d5 - 1u);
                            d5 = set_word(d5, cnt);
                        } while (cnt != 0xFFFFu);
                    }
                    d0 = set_word(d0, (uint16_t)(d0 - 1u));
                    if ((int16_t)d0 >= 0) {
                        do {
                            wr8(m, a3++, rd8(m, a0++));
                            cnt = (uint16_t)(d0 - 1u);
                            d0 = set_word(d0, cnt);
                        } while (cnt != 0xFFFFu);
                    }
                    continue;
                }
                t2 = 0x000677FCu;
            }
            if (t2 == 0x000677FCu) {                /* normal right-aligned */
                d4 = set_word(d4, (uint16_t)(d4 - d0));
                d4 = set_word(d4, (uint16_t)(d4 - d1));
                d2 = 0x20u;
                d4 = set_word(d4, (uint16_t)(d4 - 1u));
                if ((int16_t)d4 >= 0) {
                    do {
                        wr8(m, a3++, (uint8_t)d2);
                        cnt = (uint16_t)(d4 - 1u);
                        d4 = set_word(d4, cnt);
                    } while (cnt != 0xFFFFu);
                }
                d1 = set_word(d1, (uint16_t)(d1 - 1u));
                if ((int16_t)d1 >= 0) {
                    do {
                        wr8(m, a3++, rd8(m, a1++));
                        cnt = (uint16_t)(d1 - 1u);
                        d1 = set_word(d1, cnt);
                    } while (cnt != 0xFFFFu);
                }
                d0 = set_word(d0, (uint16_t)(d0 - 1u));
                if ((int16_t)d0 >= 0) {
                    do {
                        wr8(m, a3++, rd8(m, a0++));
                        cnt = (uint16_t)(d0 - 1u);
                        d0 = set_word(d0, cnt);
                    } while (cnt != 0xFFFFu);
                }
            } else if (t2 == 0x00067824u) {         /* '0' zero-padded */
                d4 = set_word(d4, (uint16_t)(d4 - d0));
                d4 = set_word(d4, (uint16_t)(d4 - d1));
                d1 = set_word(d1, (uint16_t)(d1 - 1u));
                if ((int16_t)d1 >= 0) {
                    do {
                        wr8(m, a3++, rd8(m, a1++));
                        cnt = (uint16_t)(d1 - 1u);
                        d1 = set_word(d1, cnt);
                    } while (cnt != 0xFFFFu);
                }
                d2 = 0x30u;
                d4 = set_word(d4, (uint16_t)(d4 - 1u));
                if ((int16_t)d4 >= 0) {
                    do {
                        wr8(m, a3++, (uint8_t)d2);
                        cnt = (uint16_t)(d4 - 1u);
                        d4 = set_word(d4, cnt);
                    } while (cnt != 0xFFFFu);
                }
                d0 = set_word(d0, (uint16_t)(d0 - 1u));
                if ((int16_t)d0 >= 0) {
                    do {
                        wr8(m, a3++, rd8(m, a0++));
                        cnt = (uint16_t)(d0 - 1u);
                        d0 = set_word(d0, cnt);
                    } while (cnt != 0xFFFFu);
                }
            } else {                                /* 0x0006784C / 0x00067886 left-aligned */
                if (t2 == 0x0006784Cu && (int16_t)d5 > (int16_t)d0) {
                    d4 = set_word(d4, (uint16_t)(d4 - d5));
                    d4 = set_word(d4, (uint16_t)(d4 - d1));
                    d1 = set_word(d1, (uint16_t)(d1 - 1u));
                    if ((int16_t)d1 >= 0) {
                        do {
                            wr8(m, a3++, rd8(m, a1++));
                            cnt = (uint16_t)(d1 - 1u);
                            d1 = set_word(d1, cnt);
                        } while (cnt != 0xFFFFu);
                    }
                    d5 = set_word(d5, (uint16_t)(d5 - d0));
                    d2 = 0x30u;
                    d5 = set_word(d5, (uint16_t)(d5 - 1u));
                    if ((int16_t)d5 >= 0) {
                        do {
                            wr8(m, a3++, (uint8_t)d2);
                            cnt = (uint16_t)(d5 - 1u);
                            d5 = set_word(d5, cnt);
                        } while (cnt != 0xFFFFu);
                    }
                    d0 = set_word(d0, (uint16_t)(d0 - 1u));
                    if ((int16_t)d0 >= 0) {
                        do {
                            wr8(m, a3++, rd8(m, a0++));
                            cnt = (uint16_t)(d0 - 1u);
                            d0 = set_word(d0, cnt);
                        } while (cnt != 0xFFFFu);
                    }
                    d2 = 0x20u;
                    d4 = set_word(d4, (uint16_t)(d4 - 1u));
                    if ((int16_t)d4 >= 0) {
                        do {
                            wr8(m, a3++, (uint8_t)d2);
                            cnt = (uint16_t)(d4 - 1u);
                            d4 = set_word(d4, cnt);
                        } while (cnt != 0xFFFFu);
                    }
                } else {
                    d4 = set_word(d4, (uint16_t)(d4 - d0));
                    d4 = set_word(d4, (uint16_t)(d4 - d1));
                    d1 = set_word(d1, (uint16_t)(d1 - 1u));
                    if ((int16_t)d1 >= 0) {
                        do {
                            wr8(m, a3++, rd8(m, a1++));
                            cnt = (uint16_t)(d1 - 1u);
                            d1 = set_word(d1, cnt);
                        } while (cnt != 0xFFFFu);
                    }
                    d0 = set_word(d0, (uint16_t)(d0 - 1u));
                    if ((int16_t)d0 >= 0) {
                        do {
                            wr8(m, a3++, rd8(m, a0++));
                            cnt = (uint16_t)(d0 - 1u);
                            d0 = set_word(d0, cnt);
                        } while (cnt != 0xFFFFu);
                    }
                    d2 = 0x20u;
                    d4 = set_word(d4, (uint16_t)(d4 - 1u));
                    if ((int16_t)d4 >= 0) {
                        do {
                            wr8(m, a3++, (uint8_t)d2);
                            cnt = (uint16_t)(d4 - 1u);
                            d4 = set_word(d4, cnt);
                        } while (cnt != 0xFFFFu);
                    }
                }
            }
        }
    next_outer:;
    }

finish_loop:
done:
    d0 = a3 - rd32(m, a6 + 0x08u);                  /* 0x067152..0x067154 move.l a3, d0 ; sub.l $8(a6), d0 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;

    r->d[2] = rd32(m, save_sp + 0u);                /* 0x067158 movem.l (a7)+, d2-d5/a2-a4 */
    r->d[3] = rd32(m, save_sp + 4u);
    r->d[4] = rd32(m, save_sp + 8u);
    r->d[5] = rd32(m, save_sp + 12u);
    r->a[2] = rd32(m, save_sp + 16u);
    r->a[3] = rd32(m, save_sp + 20u);
    r->a[4] = rd32(m, save_sp + 24u);
    r->a[7] = save_sp + 28u;

    r->a[7] = a6;                                   /* 0x06715C unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x06715E rts */
    return 0;
}
