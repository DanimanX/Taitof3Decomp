/* ROM 0x0AAFF0: draw P1 label ("P1") at (8, 0) and 9-digit BCD score at
 * (0x20, 0) from 0x413488 unless game state at 0x41F772 is 0x1A. */
#include "pb_auto.h"

/* ROM 0x0A9326: resolve ASCII character D0.b in font D1.b (0..4) to sprite
 * table entry pointer A1 (or fallback 0x017E24). */
static int sub_0A9326(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d1b = (uint8_t)(r->d[1] & 0xFFu);
    uint8_t d0b = (uint8_t)(r->d[0] & 0xFFu);
    int16_t d1w;
    int16_t d0w;
    uint32_t tbl;

    if (d1b >= 5u) {                                /* 0x0A9326..0x0A932A */
        r->a[1] = 0x00017E24u;                      /* 0x0A940C */
        r->a[7] += 4u;                              /* 0x0A9412 rts */
        return 0;
    }

    d1w = (int16_t)(int8_t)d1b;                     /* 0x0A932E ext.w d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)d1w;
    tbl = rd32(m, 0x0A9414u + (uint32_t)((int32_t)d1w * 4)); /* 0x0A9330 */
    r->a[1] = tbl;

    if (d1b == 3u) {                                /* 0x0A9338..0x0A933C */
        d0b = (uint8_t)(d0b - 0x30u);               /* 0x0A933E */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b >= 0x0Au) {                         /* 0x0A9342..0x0A934A */
            r->a[1] = 0x00017E24u;                  /* 0x0A940C */
            r->a[7] += 4u;                          /* 0x0A9412 rts */
            return 0;
        }
    } else if (d0b >= 0x30u && d0b < 0x3Au) {       /* 0x0A9352..0x0A935C */
        d0b = (uint8_t)(d0b - 0x30u);               /* 0x0A935E */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b >= 0x41u && d0b < 0x5Bu) {       /* 0x0A9366..0x0A9370 */
        d0b = (uint8_t)(d0b - 0x41u + 0x0Au);       /* 0x0A9372..0x0A9376 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x2Eu) {                      /* 0x0A937E */
        d0b = 0x25u;                                /* 0x0A9384 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x2Cu) {                      /* 0x0A938A */
        d0b = 0x24u;                                /* 0x0A9390 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x26u) {                      /* 0x0A9396 */
        d0b = 0x26u;                                /* 0x0A939C */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x3Cu) {                      /* 0x0A93A8 */
        if (d1b != 0u) {                            /* 0x0A93AE..0x0A93B0 */
            d0b = 0x27u;                            /* 0x0A93A2 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        }
    } else if (d0b == 0x27u && d1b == 0u) {         /* 0x0A93B4..0x0A93BC */
        d0b = 0x27u;                                /* 0x0A93BE */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x22u) {                      /* 0x0A93C4 */
        d0b = 0x27u;                                /* 0x0A93CA */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x2Du) {                      /* 0x0A93D0 */
        d0b = 0x2Au;                                /* 0x0A93D6 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x28u) {                      /* 0x0A93DC */
        d0b = 0x28u;                                /* 0x0A93E2 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else if (d0b == 0x29u) {                      /* 0x0A93E8 */
        d0b = 0x29u;                                /* 0x0A93EE */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else {
        r->a[1] = 0x00017E24u;                      /* 0x0A940C */
        r->a[7] += 4u;                              /* 0x0A9412 rts */
        return 0;
    }

    d0w = (int16_t)(int8_t)d0b;                     /* 0x0A9404 ext.w d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0w;
    r->a[1] = rd32(m, tbl + (uint32_t)((int32_t)d0w * 4)); /* 0x0A9406 */
    r->a[7] += 4u;                                  /* 0x0A9412 rts */
    return 0;
}

/* ROM 0x0A9BF8: draw null-terminated ASCII string at A1 using small font 0
 * (palette/attr 0x126) at (D1.w, D2.w), advancing D1 by 8. */
static int sub_0A9BF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    r->d[0] &= 0xFFFF0000u;                         /* 0x0A9BF8 clr.w d0 */

    for (;;) {
        uint8_t ch;
        uint8_t d3b;

        push_long(m, r, r->a[1]);                   /* 0x0A9BFA movem.l a1,-(a7) */
        r->a[7] -= 12u;                             /* 0x0A9BFE movem.l d0-d2,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);

        ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu)); /* 0x0A9C02 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                             /* 0x0A9C06 beq.b $a9c5e */
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A9C5E movem.l (a7)+,d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            r->a[1] = rd32(m, r->a[7]);             /* 0x0A9C62 movem.l (a7)+,a1 */
            r->a[7] = sp + 4u;                      /* 0x0A9C66 rts */
            return 0;
        }

        if (ch == 0x20u) {                          /* 0x0A9C08..0x0A9C0C */
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A9C0E movem.l (a7)+,d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
        } else {
            r->d[1] &= 0xFFFFFF00u;                 /* 0x0A9C14 move.b #$0,d1 */
            push_long(m, r, r->d[0]);               /* 0x0A9C18 movem.l d0,-(a7) */
            push_long(m, r, 0x0A9C20u);             /* 0x0A9C1C bsr.w $a9326 */
            sub_0A9326(m, r);
            r->d[0] = rd32(m, r->a[7]);             /* 0x0A9C20 movem.l (a7)+,d0 */
            r->a[7] += 4u;
            d3b = (uint8_t)(r->d[0] & 0xFFu);       /* 0x0A9C24 move.b d0,d3 */
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;

            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A9C26 movem.l (a7)+,d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;

            if (d3b == 0x29u) {                     /* 0x0A9C2A..0x0A9C2E */
                r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) - 4u)); /* 0x0A9C30 */
            }

            push_word(m, r, 0x0000u);               /* 0x0A9C34 */
            push_word(m, r, 0x0126u);               /* 0x0A9C38 */
            push_word(m, r, (uint16_t)(r->d[2] & 0xFFFFu)); /* 0x0A9C3C */
            push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu)); /* 0x0A9C3E */
            push_word(m, r, 0x0000u);               /* 0x0A9C40 */
            push_long(m, r, r->a[1]);               /* 0x0A9C44 */
            push_long(m, r, 0x0A9C4Cu);             /* 0x0A9C46 jsr $2a70 */
            Pb_002A70(m, r);
            r->a[7] += 14u;                         /* 0x0A9C4C lea $e(a7),a7 */
        }

        r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) + 8u)); /* 0x0A9C50 */
        r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 1u)); /* 0x0A9C54 */
        r->a[1] = rd32(m, r->a[7]);                 /* 0x0A9C58 movem.l (a7)+,a1 */
        r->a[7] += 4u;
    }
}

/* Draw one BCD digit in D3.b at (D0.w, D1.w) if non-zero or leading-zero
 * suppression cleared (0x41F7CA != 0), then advance D0.w by 8. */
static void draw_bcd_digit(const f3mem_t *m, f3regs_t *r, uint8_t d3b, uint32_t ret_sub, uint32_t ret_draw)
{
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
    if (d3b != 0u || rd8(m, 0x41F7CAu) != 0u) {
        int16_t d3w;
        uint8_t ch;
        wr8(m, 0x41F7CAu, 1u);
        r->a[7] -= 8u;                              /* movem.l d0-d1,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        d3w = (int16_t)(int8_t)d3b;                 /* ext.w d3 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)d3w;
        ch = rd8(m, 0x0AA634u + (uint32_t)(int32_t)d3w); /* move.b $0AA634(pc,d3.w),d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        r->d[1] &= 0xFFFFFF00u;                     /* move.b #$0,d1 */
        push_long(m, r, ret_sub);                   /* bsr.w $a9326 */
        sub_0A9326(m, r);
        r->d[0] = rd32(m, r->a[7] + 0u);            /* movem.l (a7)+,d0-d1 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        r->a[7] -= 16u;                             /* movem.l d0-d2/a0,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);
        wr32(m, r->a[7] + 12u, r->a[0]);
        push_word(m, r, 0x0000u);
        push_word(m, r, 0x0126u);
        push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu));
        push_word(m, r, (uint16_t)(r->d[0] & 0xFFFFu));
        push_word(m, r, 0x0000u);
        push_long(m, r, r->a[1]);
        push_long(m, r, ret_draw);                  /* jsr $2a70 */
        Pb_002A70(m, r);
        r->a[7] += 14u;                             /* lea $e(a7),a7 */
        r->d[0] = rd32(m, r->a[7] + 0u);            /* movem.l (a7)+,d0-d2/a0 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->a[0] = rd32(m, r->a[7] + 12u);
        r->a[7] += 16u;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 8u));
}

/* partial 0x0AB2D2: draw 8-digit BCD score at A2 with leading-zero suppression. */
static int sub_0AB2D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint8_t b;

    wr8(m, 0x41F7CAu, 0u);                          /* 0x0AB2D2 clr.b $41f7ca */

    b = rd8(m, a2 + 0u);                            /* 0x0AB2D8 */
    draw_bcd_digit(m, r, (uint8_t)(b >> 4), 0x0AB2FAu, 0x0AB31Au);
    b = rd8(m, a2 + 0u);                            /* 0x0AB326 */
    draw_bcd_digit(m, r, (uint8_t)(b & 0x0Fu), 0x0AB352u, 0x0AB372u);

    b = rd8(m, a2 + 1u);                            /* 0x0AB37E */
    draw_bcd_digit(m, r, (uint8_t)(b >> 4), 0x0AB3AAu, 0x0AB3CAu);
    b = rd8(m, a2 + 1u);                            /* 0x0AB3D6 */
    draw_bcd_digit(m, r, (uint8_t)(b & 0x0Fu), 0x0AB404u, 0x0AB424u);

    b = rd8(m, a2 + 2u);                            /* 0x0AB430 */
    draw_bcd_digit(m, r, (uint8_t)(b >> 4), 0x0AB45Cu, 0x0AB47Cu);
    b = rd8(m, a2 + 2u);                            /* 0x0AB488 */
    draw_bcd_digit(m, r, (uint8_t)(b & 0x0Fu), 0x0AB4B6u, 0x0AB4D6u);

    b = rd8(m, a2 + 3u);                            /* 0x0AB4E2 */
    draw_bcd_digit(m, r, (uint8_t)(b >> 4), 0x0AB50Eu, 0x0AB52Eu);
    b = rd8(m, a2 + 3u);                            /* 0x0AB53A */
    draw_bcd_digit(m, r, (uint8_t)(b & 0x0Fu), 0x0AB568u, 0x0AB588u);

    r->a[7] += 4u;                                  /* 0x0AB594 rts */
    return 0;
}

/* ROM 0x0AB596: draw final trailing '0' digit at (D0.w, D1.w) and advance D0 by 8. */
static int sub_0AB596(const f3mem_t *m, f3regs_t *r)
{
    uint8_t ch;
    r->d[3] &= 0xFFFF0000u;                         /* 0x0AB596 clr.w d3 */
    r->a[7] -= 8u;                                  /* 0x0AB598 movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    ch = rd8(m, 0x0AA634u);                         /* 0x0AB59E */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
    r->d[1] &= 0xFFFFFF00u;                         /* 0x0AB5A4 */
    push_long(m, r, 0x0AB5ACu);                     /* 0x0AB5A8 bsr.w $a9326 */
    sub_0A9326(m, r);
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AB5AC movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->a[7] -= 16u;                                 /* 0x0AB5B0 movem.l d0-d2/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    push_word(m, r, 0x0000u);                       /* 0x0AB5B4 */
    push_word(m, r, 0x0126u);                       /* 0x0AB5B8 */
    push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu)); /* 0x0AB5BC */
    push_word(m, r, (uint16_t)(r->d[0] & 0xFFFFu)); /* 0x0AB5BE */
    push_word(m, r, 0x0000u);                       /* 0x0AB5C0 */
    push_long(m, r, r->a[1]);                       /* 0x0AB5C4 */
    push_long(m, r, 0x0AB5CCu);                     /* 0x0AB5C6 jsr $2a70 */
    Pb_002A70(m, r);
    r->a[7] += 14u;                                 /* 0x0AB5CC lea $e(a7),a7 */
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AB5D0 movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 8u)); /* 0x0AB5D4 */
    r->a[7] += 4u;                                  /* 0x0AB5D8 rts */
    return 0;
}

int Pb_0AAFF0(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x41F772u) == 0x001Au) {            /* 0x0AAFF0 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                              /* 0x0AB026 rts */
        return 0;
    }

    r->d[1] = set_word(r->d[1], 8u);                /* 0x0AAFFC move.w #$8,d1 */
    r->d[2] = set_word(r->d[2], 0u);                /* 0x0AB000 move.w #$0,d2 */
    r->a[1] = 0x000AB028u;                          /* 0x0AB004 lea $ab028,a1 */
    push_long(m, r, 0x0AB00Eu);                     /* 0x0AB00A bsr.w $a9bf8 */
    sub_0A9BF8(m, r);

    r->d[0] = set_word(r->d[0], 0x20u);             /* 0x0AB00E move.w #$20,d0 */
    r->d[1] = set_word(r->d[1], 0u);                /* 0x0AB012 move.w #$0,d1 */
    r->a[2] = 0x00413410u + 0x78u;                  /* 0x0AB016..0x0AB01C */

    /* 0x0AB2CA: */
    push_long(m, r, 0x0AB2CEu);                     /* 0x0AB2CA bsr.w $ab2d2 */
    sub_0AB2D2(m, r);
    return sub_0AB596(m, r);                        /* 0x0AB2CE bra.w $ab596 */
}
