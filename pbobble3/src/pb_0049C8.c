/* ROM 0x0049C8: formatted sprintf(dst, fmt, va_args) supporting %d/%i/%u/%x/%X/%o/%b/%p/%P/%s/%c/%n/%B/%D and flags/width/precision, delegating formatting epilogue to Pb_00504E. */
#include "pb_auto.h"

static uint32_t rotl32(uint32_t v, uint32_t n)
{
    n &= 31u;
    return (n == 0u) ? v : ((v << n) | (v >> (32u - n)));
}

int Pb_0049C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 0x22u - 28u;
    uint32_t a2, a3, a4;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2, d3, d4, d5 = r->d[5];
    uint32_t a0 = r->a[0], a1 = r->a[1];

    wr32(m, a6_frame, r->a[6]);                     /* 0x0049C8 link.w a6, #$ffde */
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                              /* 0x0049CC movem.l d2-d5/a2-a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->d[3]);
    wr32(m, save_sp + 8u, r->d[4]);
    wr32(m, save_sp + 12u, r->d[5]);
    wr32(m, save_sp + 16u, r->a[2]);
    wr32(m, save_sp + 20u, r->a[3]);
    wr32(m, save_sp + 24u, r->a[4]);

    a2 = rd32(m, a6_frame + 0x0Cu);                 /* 0x0049D0 movea.l $c(a6), a2 */
    a3 = rd32(m, a6_frame + 0x08u);                 /* 0x0049D4 movea.l $8(a6), a3 */
    a4 = rd32(m, a6_frame + 0x10u);                 /* 0x0049D8 movea.l $10(a6), a4 */

    for (;;) {
        uint8_t ch;
        d0 = 0x25u;                                 /* 0x0049DC moveq #$25, d0 */
        for (;;) {
            ch = rd8(m, a2);                        /* 0x0049DE..0x0049E4 */
            if (ch == 0x25u) {
                break;
            }
            a2 += 1u;
            wr8(m, a3++, ch);
            if (ch == 0u) {                         /* 0x0049E4 bne.b $49de */
                a3 -= 1u;                           /* 0x0049E6 subq.l #$1, a3 */
                goto done;                          /* 0x0049E8 bra.b $4a0c */
            }
        }

        a2 += 1u;                                   /* 0x0049EA addq.l #$1, a2 */
        d3 = 0u;                                    /* 0x0049EC moveq #$0, d3 */
        d4 = 0u;                                    /* 0x0049EE moveq #$0, d4 */

        for (;;) {
            uint8_t d2b;
            int8_t diff;
            uint16_t off;
            uint32_t target;

            d2 = 0u;                                /* 0x0049F0 moveq #$0, d2 */
            d2b = rd8(m, a2++);                     /* 0x0049F2 move.b (a2)+, d2 */
            d2 = d2b;
            if (d2b == 0u) {                        /* 0x0049F4 beq.b $4a0a */
                wr8(m, a3, 0u);                     /* 0x004A0A clr.b (a3) */
                goto done;
            }
            d0 = set_word(d0, d2b);                 /* 0x0049F6 move.w d2, d0 */
            diff = (int8_t)(d2b - 0x20u);           /* 0x0049F8 subi.b #$20, d0 */
            d0 = (d0 & 0xFFFFFF00u) | (uint8_t)diff;
            if ((int8_t)d2b < 0x20) {               /* 0x0049FC blt.w $5048 */
                wr8(m, a3++, d2b);                  /* 0x005048 move.b d2, (a3)+ */
                break;                              /* 0x00504A bra.w $49dc */
            }
            d0 = set_word(d0, (uint16_t)(d0 * 2u)); /* 0x004A00 add.w d0, d0 */
            /* DATA 0x004A1A-0x004AD9: 96-entry PC-relative signed word jump table for ASCII 0x20..0x7F */
            off = rd16(m, 0x00004A1Au + (uint32_t)(int32_t)(int16_t)(uint16_t)d0);
            target = 0x00004A1Au + (uint32_t)(int32_t)(int16_t)off; /* 0x004A02..0x004A06 */

            if (target == 0x00004ADAu) {            /* ' ' */
                d0 = 0x20u;                         /* 0x004ADA..0x004ADE */
                d3 = set_word(d3, (uint16_t)d3 | 0x20u);
                continue;
            } else if (target == 0x00004AE2u) {     /* '#' */
                d0 = 0x40u;                         /* 0x004AE2..0x004AE6 */
                d3 = set_word(d3, (uint16_t)d3 | 0x40u);
                continue;
            } else if (target == 0x00004AEAu) {     /* '*' */
                d0 = d3 & 8u;                       /* 0x004AEA..0x004AEE */
                if (d0 == 0u) {
                    d4 = (uint32_t)(int32_t)(int16_t)(uint16_t)rd32(m, a4); /* 0x004AF0..0x004AF2 */
                    a4 += 4u;
                    if ((int32_t)d4 < 0) {          /* 0x004AF4 bpl.w $49f0 */
                        d4 = 0u - d4;               /* 0x004AF8 neg.l d4 */
                        d0 = 4u;                    /* 0x004AFA..0x004AFC */
                        d3 = set_word(d3, (uint16_t)d3 ^ 4u);
                    }
                } else if ((int16_t)(uint16_t)d3 >= 0) { /* 0x004B02..0x004B04 */
                    d5 = (uint32_t)(int32_t)(int16_t)(uint16_t)rd32(m, a4); /* 0x004B06..0x004B08 */
                    a4 += 4u;
                    if ((int32_t)d5 < 0) {          /* 0x004B0A bpl.w $49f0 */
                        d5 = 0u;                    /* 0x004B0E moveq #$0, d5 */
                    }
                } else {
                    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)rd32(m, a4); /* 0x004B14..0x004B16 */
                    a4 += 4u;
                    if ((int32_t)d0 < 0) {          /* 0x004B18 bpl.b $4b1c */
                        d0 = 0u;                    /* 0x004B1A moveq #$0, d0 */
                    }
                    wr16(m, a6_frame - 2u, (uint16_t)d0); /* 0x004B1C move.w d0, -$2(a6) */
                }
                continue;
            } else if (target == 0x00004B24u) {     /* '+' */
                d0 = 0x10u;                         /* 0x004B24..0x004B28 */
                d3 = set_word(d3, (uint16_t)d3 | 0x10u);
                continue;
            } else if (target == 0x00004B2Cu) {     /* '-' */
                d0 = 4u;                            /* 0x004B2C..0x004B30 */
                d3 = set_word(d3, (uint16_t)d3 | 4u);
                continue;
            } else if (target == 0x00004B34u) {     /* '.' */
                if ((d3 & 0x0008u) == 0u) {         /* 0x004B34..0x004B38 */
                    d3 |= 0x0008u;
                    d5 = 0u;                        /* 0x004B3A moveq #$0, d5 */
                } else if ((d3 & 0x8000u) == 0u) {  /* 0x004B40..0x004B44 */
                    d3 |= 0x8000u;
                    wr16(m, a6_frame - 2u, 0u);     /* 0x004B48 clr.w -$2(a6) */
                }
                continue;
            } else if (target == 0x00004B50u) {     /* '0' */
                d0 = 2u;                            /* 0x004B50..0x004B54 */
                d3 = set_word(d3, (uint16_t)d3 | 2u);
                continue;
            } else if (target == 0x00004B58u) {     /* 'h' */
                d3 |= 0x80u;                        /* 0x004B58..0x004B5C */
                continue;
            } else if (target == 0x00004B60u || target == 0x00004B64u) { /* 'l' / 'L' */
                continue;                           /* 0x004B60 / 0x004B64 bra.w $49f0 */
            } else if (target == 0x00004B68u) {     /* '1'..'9' */
                uint16_t acc = (uint16_t)(d2b - 0x30u); /* 0x004B68..0x004B6A */
                for (;;) {
                    uint8_t nd = rd8(m, a2);        /* 0x004B6E move.b (a2), d2 */
                    int8_t d;
                    d2 = (d2 & 0xFFFFFF00u) | nd;
                    if (nd == 0u) {                 /* 0x004B70 beq.w $4a0a */
                        wr8(m, a3, 0u);
                        goto done;
                    }
                    d = (int8_t)(nd - 0x30u);       /* 0x004B74 subi.b #$30, d2 */
                    d2 = (d2 & 0xFFFFFF00u) | (uint8_t)d;
                    if (d < 0 || (int16_t)(uint16_t)d2 > 9) { /* 0x004B78..0x004B7E */
                        break;
                    }
                    acc = (uint16_t)(acc * 10u + (uint16_t)d2); /* 0x004B80..0x004B8A */
                    a2 += 1u;                       /* 0x004B8C addq.l #$1, a2 */
                }
                d0 = set_word(d0, acc);
                d1 = d3 & 8u;
                if (d1 == 0u) {                     /* 0x004B90..0x004B94 */
                    d4 = set_word(d4, acc);         /* 0x004B96 move.w d0, d4 */
                } else if ((int16_t)(uint16_t)d3 >= 0) { /* 0x004B9C..0x004B9E */
                    d5 = set_word(d5, acc);         /* 0x004BA0 move.w d0, d5 */
                } else {
                    wr16(m, a6_frame - 2u, acc);    /* 0x004BA6 move.w d0, -$2(a6) */
                }
                continue;
            } else if (target == 0x00004BAEu) {     /* '%b' */
                if ((int8_t)d3 < 0) {               /* 0x004BAE..0x004BB0 */
                    d1 = rd32(m, a4);               /* 0x004BB2 */
                    a4 += 4u;
                    d2 = (uint16_t)d1;              /* 0x004BB4..0x004BB6 */
                } else {
                    d2 = rd32(m, a4);               /* 0x004BBA */
                    a4 += 4u;
                }
                if (d2 == 0u && (d3 & 8u) != 0u && (uint16_t)d5 == 0u) { /* 0x004BBC..0x004BC6 */
                    d0 = 0u;
                    d1 = 0u;
                    goto call_504e;
                }
                a1 = d2;                            /* 0x004BD0 */
                a0 = a6_frame - 2u;                 /* 0x004BD2 */
                d0 = a0;                            /* 0x004BD6 */
                do {
                    d1 = (d1 & 0xFFFFFF00u) | (uint8_t)((d2 & 1u) + 0x30u); /* 0x004BD8..0x004BDE */
                    wr8(m, --a0, (uint8_t)d1);      /* 0x004BE2 */
                    d2 >>= 1;                       /* 0x004BE4 */
                } while (d2 != 0u);                 /* 0x004BE6 */
                d0 = d0 - a0;                       /* 0x004BE8 */
                d1 = d3 & 0x40u;                    /* 0x004BEA..0x004BEC */
                if (d1 != 0u && a1 != 0u) {         /* 0x004BEE..0x004BF4 */
                    wr8(m, --a0, 0x30u);            /* 0x004BF8 */
                    d0 = set_word(d0, (uint16_t)d0 + 1u); /* 0x004BFC */
                    d1 = 0u;                        /* 0x004BFE */
                } else if (d1 != 0u) {
                    d1 = a1;                        /* 0x004BF2 move.l a1, d1 */
                }
            } else if (target == 0x00004C04u) {     /* '%o' */
                if ((int8_t)d3 < 0) {               /* 0x004C04..0x004C06 */
                    d1 = rd32(m, a4);
                    a4 += 4u;
                    d2 = (uint16_t)d1;
                } else {
                    d2 = rd32(m, a4);
                    a4 += 4u;
                }
                if (d2 == 0u && (d3 & 8u) != 0u && (uint16_t)d5 == 0u) {
                    d0 = 0u;
                    d1 = 0u;
                    goto call_504e;
                }
                a1 = d2;                            /* 0x004C26 */
                a0 = a6_frame - 2u;                 /* 0x004C28 */
                d0 = a0;                            /* 0x004C2C */
                do {
                    d1 = (d1 & 0xFFFFFF00u) | (uint8_t)((d2 & 7u) + 0x30u); /* 0x004C2E..0x004C34 */
                    wr8(m, --a0, (uint8_t)d1);      /* 0x004C38 */
                    d2 >>= 3;                       /* 0x004C3A */
                } while (d2 != 0u);                 /* 0x004C3C */
                d0 = d0 - a0;                       /* 0x004C3E */
                d1 = d3 & 0x40u;                    /* 0x004C40..0x004C42 */
                if (d1 != 0u && a1 != 0u) {         /* 0x004C44..0x004C4A */
                    wr8(m, --a0, 0x30u);            /* 0x004C4E */
                    d0 = set_word(d0, (uint16_t)d0 + 1u); /* 0x004C52 */
                    d1 = 0u;                        /* 0x004C54 */
                } else if (d1 != 0u) {
                    d1 = a1;
                }
            } else if (target == 0x00004C5Au) {     /* '%c' */
                a4 += 4u;                           /* 0x004C5A addq.l #$4, a4 */
                a0 = a4 - 1u;                       /* 0x004C5C lea.l -$1(a4), a0 */
                d0 = 1u;                            /* 0x004C60 moveq #$1, d0 */
                d1 = 0u;                            /* 0x004C62 moveq #$0, d1 */
            } else if (target == 0x00004C68u) {     /* '%s' */
                d0 = rd32(m, a4);                   /* 0x004C68 move.l (a4)+, d0 */
                a4 += 4u;
                if (d0 == 0u) {                     /* 0x004C6A beq.b $4c76 */
                    d1 = d0;                        /* 0x004C6C move.l d0, d1 */
                    d3 &= ~8u;                      /* 0x004C6E bclr.b #$3, d3 */
                } else {
                    a0 = d0;                        /* 0x004C76 movea.l d0, a0 */
                    a1 = a0;                        /* 0x004C78 movea.l a0, a1 */
                    if ((d3 & 8u) != 0u) {          /* 0x004C7A..0x004C7E bclr.b #$3, d3 ; bne.b $4c90 */
                        uint16_t cnt = (uint16_t)d5;
                        d3 &= ~8u;
                        for (;;) {
                            uint8_t c = rd8(m, a1++); /* 0x004C90 tst.b (a1)+ */
                            if (c == 0u) break;
                            cnt = (uint16_t)(cnt - 1u);
                            if (cnt == 0xFFFFu) break;
                        }
                        d5 = set_word(d5, cnt);
                        a1 -= a0;                   /* 0x004C96 suba.l a0, a1 */
                        d0 = set_word(a1, (uint16_t)(a1 - 1u)); /* 0x004C98..0x004C9A */
                    } else {
                        d3 &= ~8u;
                        while (rd8(m, a1++) != 0u) { /* 0x004C80..0x004C82 */
                        }
                        a1 -= a0;                   /* 0x004C84 suba.l a0, a1 */
                        d0 = set_word(a1, (uint16_t)(a1 - 1u)); /* 0x004C86..0x004C88 */
                    }
                    d1 = 0u;                        /* 0x004C8A / 0x004C9C moveq #$0, d1 */
                }
            } else if (target == 0x00004CA2u || target == 0x00004D06u) { /* '%x' / '%X' */
                uint32_t tbl = (target == 0x00004CA2u) ? 0x00004CF4u : 0x00004D58u;
                uint32_t pfx = (target == 0x00004CA2u) ? 0x00004D04u : 0x00004D68u;
                if ((int8_t)d3 < 0) {
                    d1 = rd32(m, a4);
                    a4 += 4u;
                    d2 = (uint16_t)d1;
                } else {
                    d2 = rd32(m, a4);
                    a4 += 4u;
                }
                if (d2 == 0u && (d3 & 8u) != 0u && (uint16_t)d5 == 0u) {
                    d0 = 0u;
                    d1 = 0u;
                    goto call_504e;
                }
                a1 = d2;
                a0 = a6_frame - 2u;
                d0 = a0;
                do {
                    d1 = set_word(d1, (uint16_t)(d2 & 0xFu));
                    wr8(m, --a0, rd8(m, tbl + (uint16_t)d1));
                    d2 >>= 4;
                } while (d2 != 0u);
                d0 = d0 - a0;
                d1 = d3 & 0x40u;
                if (d1 != 0u && a1 != 0u) {
                    d1 = 2u;
                    a1 = pfx;
                } else if (d1 != 0u) {
                    d1 = a1;
                }
            } else if (target == 0x00004D6Au || target == 0x00004D9Au) { /* '%p' / '%P' */
                uint32_t tbl = (target == 0x00004D6Au) ? 0x00004CF4u : 0x00004D58u;
                uint32_t pfx = (target == 0x00004D6Au) ? 0x00004D04u : 0x00004D68u;
                uint16_t cnt = 7u;
                a0 = a6_frame - 2u;
                a1 = tbl;
                d2 = rd32(m, a4);
                a4 += 4u;
                for (;;) {
                    d1 = set_word(d1, (uint16_t)(d2 & 0xFu));
                    wr8(m, --a0, rd8(m, a1 + (uint16_t)d1));
                    d2 >>= 4;
                    cnt = (uint16_t)(cnt - 1u);
                    if (cnt == 0xFFFFu) break;
                }
                d0 = 8u;
                d1 = d3 & 0x40u;
                if (d1 != 0u) {
                    d1 = 2u;
                    a1 = pfx;
                }
            } else if (target == 0x00004DCAu) {     /* '%n' */
                d0 = a3 - rd32(m, a6_frame + 0x08u); /* 0x004DCA..0x004DCC */
                a0 = rd32(m, a4);                   /* 0x004DD0 */
                a4 += 4u;
                if ((int8_t)d3 < 0) {               /* 0x004DD2..0x004DD4 */
                    wr16(m, a0, (uint16_t)d0);      /* 0x004DD6 */
                } else {
                    wr32(m, a0, d0);                /* 0x004DDC */
                }
            } else if (target == 0x00004DE2u) {     /* '%d' / '%i' */
                d2 = rd32(m, a4);                   /* 0x004DE2 move.l (a4)+, d2 */
                a4 += 4u;
                if ((int32_t)d2 < 0) {              /* 0x004DE4 bpl.b $4dfa */
                    d1 = 1u;
                    a1 = 0x00004E72u;
                    d2 = 0u - d2;                   /* 0x004DEC neg.l d2 */
                    if ((int32_t)d2 < 0) {          /* 0x004DEE bpl.b $4e28 */
                        d0 = 0x0Au;
                        a0 = 0x00004E68u;
                        goto call_504e;
                    }
                } else {
                    if (d2 == 0u && (d3 & 8u) != 0u && (uint16_t)d5 == 0u) { /* 0x004DFA..0x004E04 */
                        d0 = 0u;
                        d1 = 0u;
                        goto call_504e;
                    }
                    d1 = (d3 & 0x10u);              /* 0x004E0E..0x004E10 */
                    if (d1 != 0u) {                 /* 0x004E12 beq.b $4e1c */
                        d1 = 1u;
                        a1 = 0x00004E73u;
                    } else {
                        d1 = (d3 & 0x20u);          /* 0x004E1C..0x004E1E */
                        if (d1 != 0u) {             /* 0x004E20 beq.b $4e28 */
                            d1 = 2u;
                            a1 = 0x00004E74u;
                        }
                    }
                }
                a0 = a6_frame - 2u;                 /* 0x004E28 lea.l -$2(a6), a0 */
                wr32(m, save_sp - 4u, a0);          /* 0x004E2C move.l a0, -(a7) */
                d1 = (d1 >> 16) | (d1 << 16);       /* 0x004E2E swap d1 */
                while ((int32_t)d2 > 9) {           /* 0x004E52..0x004E56 */
                    uint32_t hi_div = (d2 >> 16) / 10u;
                    uint16_t hi_rem = (uint16_t)((d2 >> 16) % 10u);
                    uint32_t lo_val = ((uint32_t)hi_rem << 16) | (d2 & 0xFFFFu);
                    uint16_t lo_q = (uint16_t)(lo_val / 10u);
                    uint16_t lo_rem = (uint16_t)(lo_val % 10u);
                    d1 = set_word(d1, (uint16_t)hi_div); /* 0x004E3C */
                    wr8(m, --a0, (uint8_t)(lo_rem + 0x30u)); /* 0x004E46..0x004E4A */
                    d2 = ((uint32_t)(uint16_t)hi_div << 16) | lo_q; /* 0x004E4C..0x004E50 */
                }
                wr8(m, --a0, (uint8_t)((uint8_t)d2 + 0x30u)); /* 0x004E58..0x004E5C */
                d1 = (d1 >> 16) | (d1 << 16);       /* 0x004E5E swap d1 */
                d0 = rd32(m, save_sp - 4u);         /* 0x004E60 move.l (a7)+, d0 */
                d0 = d0 - a0;                       /* 0x004E62 sub.l a0, d0 */
            } else if (target == 0x00004E76u) {     /* '%u' */
                if ((int8_t)d3 < 0) {               /* 0x004E76..0x004E78 */
                    d1 = rd32(m, a4);
                    a4 += 4u;
                    d2 = (uint16_t)d1;
                } else {
                    d2 = rd32(m, a4);
                    a4 += 4u;
                }
                if (d2 == 0u && (d3 & 8u) != 0u && (uint16_t)d5 == 0u) {
                    d0 = 0u;
                    d1 = 0u;
                    goto call_504e;
                }
                a0 = a6_frame - 2u;                 /* 0x004E98 */
                wr32(m, save_sp - 4u, a0);          /* 0x004E9C */
                while (d2 > 9u) {                   /* 0x004ECA..0x004ECE */
                    uint32_t lsb = d2 & 1u;
                    uint32_t hi_div, hi_rem, lo_val, lo_q, lo_rem;
                    d1 = set_word(d1, (uint16_t)lsb); /* 0x004EA0..0x004EA2 */
                    d2 >>= 1;                       /* 0x004EA4 */
                    hi_div = (d2 >> 16) / 5u;       /* 0x004EA6..0x004EAC */
                    hi_rem = (d2 >> 16) % 5u;
                    a1 = (hi_rem << 16) | (uint16_t)hi_div; /* 0x004EB0 */
                    lo_val = (hi_rem << 16) | (d2 & 0xFFFFu);
                    lo_q = lo_val / 5u;             /* 0x004EB2..0x004EB4 */
                    lo_rem = lo_val % 5u;           /* 0x004EB8 */
                    wr8(m, --a0, (uint8_t)(lo_rem * 2u + lsb + 0x30u)); /* 0x004EBA..0x004EC2 */
                    d2 = ((uint32_t)(uint16_t)hi_div << 16) | (uint16_t)lo_q; /* 0x004EC4..0x004EC8 */
                }
                wr8(m, --a0, (uint8_t)((uint8_t)d2 + 0x30u)); /* 0x004ED0..0x004ED4 */
                d0 = rd32(m, save_sp - 4u) - a0;    /* 0x004ED6..0x004ED8 */
                d1 = 0u;                            /* 0x004EDA */
            } else if (target == 0x00004EE0u) {     /* '%B' (BCD) */
                d0 = rd32(m, a4);                   /* 0x004EE0 */
                a4 += 4u;
                if (d0 == 0u) {                     /* 0x004EE2 */
                    d0 = 0u;
                    d1 = 0u;
                    goto call_504e;
                }
                a1 = d0;                            /* 0x004EE4 */
                if ((d3 & 0x8000u) == 0u) {         /* 0x004EE6..0x004EEA */
                    d2 = 8u;                        /* 0x004EEC */
                } else {
                    d3 &= ~0x8000u;
                    d2 = set_word(d2, rd16(m, a6_frame - 2u)); /* 0x004EF0 */
                    if ((uint16_t)d2 == 0u) {       /* 0x004EF4 */
                        d0 = 0u;
                        d1 = 0u;
                        goto call_504e;
                    }
                }
                {
                    uint16_t cnt = (uint16_t)((uint16_t)d2 - 1u); /* 0x004EFE */
                    uint16_t odd = cnt & 1u;
                    cnt = (uint16_t)((int16_t)cnt >> 1); /* 0x004F00 asr.w #$1, d2 */
                    d2 = set_word(d2, cnt);
                    for (;;) {
                        uint8_t b;
                        if (odd) {
                            odd = 0u;
                            b = rd8(m, a1++);       /* 0x004F0E */
                            d1 = (d1 & 0xFFFFFF00u) | b;
                            if (b != 0u) goto bcd_nonzero;
                        } else {
                            b = rd8(m, a1++) & 0x0Fu; /* 0x004F04..0x004F06 */
                            d1 = (d1 & 0xFFFFFF00u) | b;
                            if (b != 0u) goto bcd_nonzero;
                        }
                        cnt = (uint16_t)(cnt - 1u); /* 0x004F12 dbra d2, $4f0e */
                        d2 = set_word(d2, cnt);
                        if (cnt == 0xFFFFu) break;
                        odd = 1u;
                    }
                    if ((d3 & 8u) != 0u && (uint16_t)d5 == 0u) { /* 0x004F16..0x004F1E */
                        d0 = 0u;
                        d1 = 0u;
                        goto call_504e;
                    }
                    d0 = 1u;                        /* 0x004F28 */
                    a0 = 0x00004D58u;               /* 0x004F2A */
                    d1 = 0u;                        /* 0x004F2E */
                    goto call_504e;
                bcd_nonzero:
                    a1 -= 1u;                       /* 0x004F34 */
                    a0 = a6_frame - 0x22u;          /* 0x004F36 */
                    d0 = a0;                        /* 0x004F3A */
                    if (((uint8_t)d1 >> 4) == 0u) { /* 0x004F3C..0x004F3E */
                        goto bcd_low;
                    }
                    for (;;) {
                        wr8(m, a0++, (uint8_t)((rd8(m, a1) >> 4) + 0x30u)); /* 0x004F40..0x004F48 */
                    bcd_low:
                        wr8(m, a0++, (uint8_t)((rd8(m, a1++) & 0x0Fu) + 0x30u)); /* 0x004F4A..0x004F54 */
                        cnt = (uint16_t)(cnt - 1u); /* 0x004F56 dbra d2, $4f40 */
                        d2 = set_word(d2, cnt);
                        if (cnt == 0xFFFFu) break;
                    }
                    {
                        uint32_t tmp = d0;          /* 0x004F5A exg.l d0, a0 */
                        d0 = a0 - tmp;              /* 0x004F5C sub.l a0, d0 */
                        a0 = tmp;
                        d1 = 0u;                    /* 0x004F5E */
                    }
                }
            } else if (target == 0x00004F64u) {     /* '%D' (fixed-point) */
                uint16_t shift;
                int skip_int = 0;
                a0 = a6_frame - 0x12u;              /* 0x004F64 */
                if ((d3 & 8u) == 0u) {              /* 0x004F68..0x004F6C */
                    d3 &= ~8u;
                    d5 = 6u;                        /* 0x004F6E */
                    d0 = 0x0Fu;                     /* 0x004F78 */
                } else {
                    d3 &= ~8u;
                    if ((d3 & 0x8000u) == 0u) {     /* 0x004F72..0x004F76 */
                        d0 = 0x0Fu;                 /* 0x004F78 */
                    } else {
                        d3 &= ~0x8000u;
                        d0 = set_word(d0, rd16(m, a6_frame - 2u)); /* 0x004F7C */
                        if ((int16_t)(uint16_t)d0 > 0x1C) { /* 0x004F80..0x004F84 */
                            d0 = 0x1Cu;             /* 0x004F86 */
                        }
                    }
                }
                d2 = rd32(m, a4);                   /* 0x004F88 move.l (a4), d2 */
                if ((int32_t)d2 < 0) {              /* 0x004F8A */
                    d1 = 1u;                        /* 0x004F8C */
                    a1 = 0x00004E72u;               /* 0x004F8E */
                    d2 = 0u - d2;                   /* 0x004F92 */
                    if ((int32_t)d2 < 0 && (uint16_t)d0 == 0u) { /* 0x004F94..0x004F98 */
                        uint32_t src = 0x00004E72u; /* 0x004F9A */
                        uint16_t k = 9u;            /* 0x004F9E */
                        do {
                            wr8(m, --a0, rd8(m, --src)); /* 0x004FA0 */
                            k = (uint16_t)(k - 1u);
                        } while (k != 0xFFFFu);
                        a1 = src;
                        d1 = 0x0000FFFFu;
                        skip_int = 1;               /* 0x004FA6 bra.b $4ff6 */
                    }
                } else {
                    d1 = d3 & 0x10u;                /* 0x004FA8..0x004FAA */
                    if (d1 != 0u) {
                        d1 = 1u;
                        a1 = 0x00004E73u;
                    } else {
                        d1 = d3 & 0x20u;            /* 0x004FB6..0x004FB8 */
                        if (d1 != 0u) {
                            d1 = 2u;
                            a1 = 0x00004E74u;
                        }
                    }
                }
                if (!skip_int) {
                    shift = (uint16_t)d0 & 0x3Fu;   /* 0x004FC2 lsr.l d0, d2 */
                    d2 = (shift >= 32u) ? 0u : (d2 >> shift);
                    d1 = (d1 >> 16) | (d1 << 16);   /* 0x004FC4 swap d1 */
                    while ((int32_t)d2 > 9) {       /* 0x004FE8..0x004FEC */
                        uint32_t hi_div = (d2 >> 16) / 10u;
                        uint16_t hi_rem = (uint16_t)((d2 >> 16) % 10u);
                        uint32_t lo_val = ((uint32_t)hi_rem << 16) | (d2 & 0xFFFFu);
                        uint16_t lo_q = (uint16_t)(lo_val / 10u);
                        uint16_t lo_rem = (uint16_t)(lo_val % 10u);
                        d1 = set_word(d1, (uint16_t)hi_div);
                        wr8(m, --a0, (uint8_t)(lo_rem + 0x30u));
                        d2 = ((uint32_t)(uint16_t)hi_div << 16) | lo_q;
                    }
                    wr8(m, --a0, (uint8_t)((uint8_t)d2 + 0x30u)); /* 0x004FEE..0x004FF2 */
                    d1 = (d1 >> 16) | (d1 << 16);   /* 0x004FF4 swap d1 */
                }
                wr32(m, save_sp - 4u, a0);          /* 0x004FF6 move.l a0, -(a7) */
                a0 = a6_frame - 0x12u;              /* 0x004FF8 */
                wr8(m, a0++, 0x2Eu);                /* 0x004FFC */
                d0 = 0x1Cu;                         /* 0x005000 */
                d0 = set_word(d0, (uint16_t)(0x1Cu - rd16(m, a6_frame - 2u))); /* 0x005002 */
                d2 = rd32(m, a4);                   /* 0x005006 */
                a4 += 4u;
                if ((int32_t)d2 < 0) {              /* 0x005008 */
                    d2 = 0u - d2;                   /* 0x00500A */
                }
                shift = (uint16_t)d0 & 0x3Fu;       /* 0x00500C asl.l d0, d2 */
                d2 = (shift >= 32u) ? 0u : (d2 << shift);
                d2 &= 0x0FFFFFFFu;                  /* 0x005028 */
                {
                    uint16_t d5w = (uint16_t)d5;
                    for (;;) {
                        if (d2 == 0u) break;        /* 0x00502E dbeq d5, $5010 */
                        d5w = (uint16_t)(d5w - 1u);
                        if (d5w == 0xFFFFu) break;
                        d2 = d2 * 10u;              /* 0x005010..0x005018 */
                        d0 = rotl32(d2, 4u);        /* 0x00501A..0x00501C */
                        d0 = set_word(d0, (uint16_t)((d0 & 0xFu) + 0x30u)); /* 0x00501E..0x005022 */
                        wr8(m, a0++, (uint8_t)d0);  /* 0x005026 */
                        d2 &= 0x0FFFFFFFu;          /* 0x005028 */
                    }
                    d5w = (uint16_t)(d5w - 1u);     /* 0x005032 subq.w #$1, d5 */
                    if ((int16_t)d5w >= 0) {        /* 0x005034 bmi.b $503e */
                        d0 = 0x30u;                 /* 0x005036 */
                        do {
                            wr8(m, a0++, 0x30u);    /* 0x005038 */
                            d5w = (uint16_t)(d5w - 1u); /* 0x00503A */
                        } while (d5w != 0xFFFFu);
                    }
                    d5 = set_word(d5, d5w);
                }
                d0 = a0;                            /* 0x00503E */
                a0 = rd32(m, save_sp - 4u);         /* 0x005040 */
                d0 = d0 - a0;                       /* 0x005042 */
            } else {                                /* 0x005048 move.b d2, (a3)+ ; bra.w $49dc */
                wr8(m, a3++, d2b);
                break;
            }

        call_504e:
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->d[3] = d3;
            r->d[4] = d4;
            r->d[5] = d5;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[3] = a3;
            if (Pb_00504E(m, r) < 0) {              /* 0x00504E */
                return -1;
            }
            d0 = r->d[0];
            d1 = r->d[1];
            d2 = r->d[2];
            d3 = r->d[3];
            d4 = r->d[4];
            d5 = r->d[5];
            a0 = r->a[0];
            a1 = r->a[1];
            a3 = r->a[3];
            break;
        }
    }

done:
    r->d[0] = a3 - rd32(m, a6_frame + 0x08u);       /* 0x004A0C..0x004A0E move.l a3, d0 ; sub.l $8(a6), d0 */
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[2] = rd32(m, save_sp + 0u);                /* 0x004A12 movem.l (a7)+, d2-d5/a2-a4 */
    r->d[3] = rd32(m, save_sp + 4u);
    r->d[4] = rd32(m, save_sp + 8u);
    r->d[5] = rd32(m, save_sp + 12u);
    r->a[2] = rd32(m, save_sp + 16u);
    r->a[3] = rd32(m, save_sp + 20u);
    r->a[4] = rd32(m, save_sp + 24u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x004A16 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x004A18 rts */
    return 0;
}
