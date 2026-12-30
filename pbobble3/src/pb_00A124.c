/* ROM 0x00A124: format a printf-style string via 0x0049C8 into a 64-byte stack buffer, then emit (attr, char) pairs to dst via Pb_005688. */
#include "pb_auto.h"

/* partial 0x0049C8: formatted sprintf into A6+8 (supports literal text, .precision, 0-pad, width, %s, %d). */
static int sub_0049C8(const f3mem_t *m, f3regs_t *r)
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
            d0 = (d0 & 0xFFFF0000u) | d2b;          /* 0x0049F6 move.w d2, d0 */
            diff = (int8_t)(d2b - 0x20u);           /* 0x0049F8 subi.b #$20, d0 */
            d0 = (d0 & 0xFFFFFF00u) | (uint8_t)diff;
            if (diff < 0) {                         /* 0x0049FC blt.w $5048 */
                /* (no capture reaches it yet, not counted) */
                wr8(m, a3++, d2b);                  /* 0x005048 move.b d2, (a3)+ */
                break;
            }
            d0 = set_word(d0, (uint16_t)(d0 * 2u)); /* 0x004A00 add.w d0, d0 */
            off = rd16(m, 0x00004A1Au + (uint32_t)(int32_t)(int16_t)(uint16_t)d0);
            target = 0x00004A1Au + (uint32_t)(int32_t)(int16_t)off; /* 0x004A02..0x004A06 */

            if (target == 0x00004B34u) {            /* '.' */
                if ((d3 & 0x0008u) == 0u) {         /* 0x004B34..0x004B38 bset.b #3, d3 ; bne.b $4b40 */
                    d3 |= 0x0008u;
                    d5 = 0u;                        /* 0x004B3A moveq #$0, d5 */
                } else {
                    /* (no capture reaches it yet, not counted) */
                    if ((d3 & 0x8000u) == 0u) {     /* 0x004B40..0x004B44 */
                        d3 |= 0x8000u;
                        wr16(m, a6_frame - 2u, 0u); /* 0x004B48 clr.w -$2(a6) */
                    }
                }
                continue;
            } else if (target == 0x00004B50u) {     /* '0' (no capture reaches it yet, not counted) */
                d3 |= 2u;                           /* 0x004B50..0x004B52 */
                continue;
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
                    a2 += 1u;                       /* 0x004B8C addq.l #1, a2 */
                }
                d0 = set_word(d0, acc);
                if ((d3 & 0x0008u) == 0u) {         /* 0x004B90..0x004B94 */
                    d4 = set_word(d4, acc);         /* 0x004B96 move.w d0, d4 */
                } else if ((int16_t)(uint16_t)d3 >= 0) { /* 0x004B9C..0x004B9E */
                    d5 = set_word(d5, acc);         /* 0x004BA0 move.w d0, d5 */
                } else {
                    wr16(m, a6_frame - 2u, acc);    /* 0x004BA6 move.w d0, -$2(a6) */
                }
                continue;
            } else if (target == 0x00004C68u) {     /* '%s' */
                d0 = rd32(m, a4);                   /* 0x004C68 move.l (a4)+, d0 */
                a4 += 4u;
                if (d0 == 0u) {                     /* 0x004C6A beq.b $4c76 */
                    /* (no capture reaches it yet, not counted) */
                    d1 = 0u;                        /* 0x004C6C move.l d0, d1 */
                    d3 &= ~8u;                      /* 0x004C6E bclr.b #3, d3 */
                } else {
                    a0 = d0;                        /* 0x004C76 movea.l d0, a0 */
                    a1 = a0;                        /* 0x004C78 movea.l a0, a1 */
                    if ((d3 & 8u) != 0u) {          /* 0x004C7A..0x004C7E bclr.b #3, d3 ; bne.b $4c90 */
                        /* (no capture reaches it yet, not counted) */
                        uint16_t cnt = (uint16_t)d5;
                        d3 &= ~8u;
                        for (;;) {
                            uint8_t c = rd8(m, a1++); /* 0x004C90 tst.b (a1)+ */
                            if (c == 0u) break;
                            cnt = (uint16_t)(cnt - 1u);
                            if (cnt == 0xFFFFu) break;
                        }
                        d5 = set_word(d5, cnt);
                        d0 = set_word(a1 - a0, (uint16_t)((a1 - a0) - 1u));
                    } else {
                        d3 &= ~8u;
                        while (rd8(m, a1++) != 0u) { /* 0x004C80..0x004C82 */
                        }
                        a1 -= a0;                   /* 0x004C84 suba.l a0, a1 */
                        d0 = set_word(a1, (uint16_t)(a1 - 1u)); /* 0x004C86..0x004C88 */
                    }
                    d1 = 0u;                        /* 0x004C8A / 0x004C9C moveq #$0, d1 */
                }
            } else if (target == 0x00004DE2u) {     /* '%d' */
                d2 = rd32(m, a4);                   /* 0x004DE2 move.l (a4)+, d2 */
                a4 += 4u;
                if ((int32_t)d2 < 0) {              /* 0x004DE4 bpl.b $4dfa */
                    /* (no capture reaches it yet, not counted) */
                    d1 = 1u;
                    a1 = 0x00004E72u;
                    d2 = (uint32_t)(-(int32_t)d2);
                    if ((int32_t)d2 < 0) {
                        d0 = 0x0Au;
                        a0 = 0x00004E68u;
                        goto call_504e;
                    }
                } else {
                    if (d2 == 0u && (d3 & 8u) != 0u && (uint16_t)d5 == 0u) { /* 0x004DFA..0x004E04 */
                        /* (no capture reaches it yet, not counted) */
                        d0 = 0u;
                        d1 = 0u;
                        goto call_504e;
                    }
                    d1 = (d3 & 0x10u);              /* 0x004E0E..0x004E10 */
                    if (d1 != 0u) {                 /* 0x004E12 beq.b $4e1c */
                        /* (no capture reaches it yet, not counted) */
                        d1 = 1u;
                        a1 = 0x00004E73u;
                    } else {
                        d1 = (d3 & 0x20u);          /* 0x004E1C..0x004E1E */
                        if (d1 != 0u) {             /* 0x004E20 beq.b $4e28 */
                            /* (no capture reaches it yet, not counted) */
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
            } else {
                /* 0x0049C8 unhandled specifier (no capture reaches it yet, not counted) */
                return -1;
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
            if (Pb_00504E(m, r) < 0) {              /* 0x004C8C / 0x004E64 bra.w $504e */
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

int Pb_00A124(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t buf = a6_frame - 0x40u;

    wr32(m, a6_frame, r->a[6]);                     /* 0x00A124 link.w a6, #$ffc0 */
    r->a[6] = a6_frame;
    r->a[7] = buf;

    push_long(m, r, a6_frame + 0x12u);              /* 0x00A128 pea.l $12(a6) */
    push_long(m, r, rd32(m, a6_frame + 0x0Eu));     /* 0x00A12C move.l $e(a6), -(a7) */
    push_long(m, r, buf);                           /* 0x00A130 pea.l -$40(a6) */
    push_long(m, r, 0x0000A13Au);                   /* 0x00A134 jsr $49c8.l */
    if (sub_0049C8(m, r) < 0) {
        return -1;
    }

    push_word(m, r, rd16(m, a6_frame + 0x0Cu));     /* 0x00A13A move.w $c(a6), -(a7) */
    push_long(m, r, rd32(m, a6_frame + 0x08u));     /* 0x00A13E move.l $8(a6), -(a7) */
    push_long(m, r, buf);                           /* 0x00A142 pea.l -$40(a6) */
    push_long(m, r, 0x0000A14Cu);                   /* 0x00A146 jsr $5688.l */
    if (Pb_005688(m, r) < 0) {
        return -1;
    }

    /* 0x00A14C lea.l $16(a7), a7 */
    r->a[6] = rd32(m, a6_frame);                    /* 0x00A150 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x00A152 rts */
    return 0;
}
