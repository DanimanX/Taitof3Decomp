/* ROM 0x1366E8: queue the four strips (top/bottom/left/right) of one
 * rectangular sprite. The layout index (A5-0x6104) & 7 selects a screen
 * record (pointer table 0x136354) and a rectangle offset pair (0x134F86);
 * the four edges are clamped, scaled by A5+0x36DA and split into strips of at
 * most 16 units, each strip appended to one of the four queues
 * A5+0x1CF8/A5+0x1D10 .. A5+0x1CFE/A5+0x1D1C. */
#include "ea_auto.h"

static int16_t w(uint32_t v) { return (int16_t)(uint16_t)v; }

/* 0x13680A: push one 18-byte strip record onto the queue at A5+ptr_off if the
 * counter at A5+cnt_off is non-zero. Record, low to high: fn.l, then the
 * width word and the pad zero (the horizontal strips push the pad first, the
 * vertical ones the width first), then the two coordinates, (A1) and two
 * zero words. */
static void ea_queue(const f3mem_t *m, uint32_t a5, uint32_t cnt_off, uint32_t ptr_off,
                     uint32_t fn, uint16_t sel, uint16_t f1, uint16_t f2, uint16_t width,
                     int vertical, uint32_t *pa2)
{
    uint16_t n = rd16(m, a5 + cnt_off);
    uint32_t a2;

    if (n == 0u)                                  /* tst.w / beq */
        return;
    a2 = rd32(m, a5 + ptr_off);                    /* movea.l (A5+off),a2 */
    a2 -= 2u; wr16(m, a2, 0u);
    a2 -= 2u; wr16(m, a2, 0u);
    a2 -= 2u; wr16(m, a2, sel);                    /* move.w (a1),-(a2) */
    a2 -= 2u; wr16(m, a2, f1);
    a2 -= 2u; wr16(m, a2, f2);
    if (vertical) {                                /* 13689E: clr.w then d5 */
        a2 -= 2u; wr16(m, a2, 0u);
        a2 -= 2u; wr16(m, a2, width);
    } else {                                       /* 13683E: d5 then clr.w */
        a2 -= 2u; wr16(m, a2, width);
        a2 -= 2u; wr16(m, a2, 0u);
    }
    a2 -= 4u; wr32(m, a2, fn);                     /* move.l #fn,-(a2) */
    wr16(m, a5 + cnt_off, (uint16_t)(n - 1u));     /* subq.w #1 */
    wr32(m, a5 + ptr_off, a2);                     /* move.l a2,(A5+off) */
    *pa2 = a2;
}

int Ea_1366E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5];
    uint32_t a0, a2 = r->a[2];
    uint32_t idx, rec;
    uint16_t top, bot, left, right, wide, high, sel;
    int32_t scale;

    /* 0x1366E8: a 12-byte local frame (top, bot, left, right, wide, high) */
    idx = rd16(m, a5 - 0x6104u) & 7u;              /* 0x1366EC */
    rec = rd32(m, 0x136354u + idx * 4u);           /* 0x1366F4 movea.l (tbl,PC,D0*4) */
    d1 = set_word(d1, rd16(m, rec + 6u));          /* 0x1366FC */
    d2 = set_word(d2, rd16(m, rec + 8u));          /* 0x136700 */

    a0 = 0x134F86u + idx * 8u;                     /* 0x136704 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a0 + 4u)));  /* 0x13670C */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - rd16(m, a0 + 6u)));  /* 0x136710 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 0xEu));              /* 0x136714 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 4));                /* 0x136718 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 4));                /* 0x13671A */
    d3 = set_word(d3, (uint16_t)d1);               /* 0x13671C */
    d4 = set_word(d4, (uint16_t)d2);               /* 0x13671E */
    d0 = set_word(d0, rd16(m, a5 + 0x36DAu));      /* 0x136720 scene scale */
    scale = w(d0);

    /* 0x136724: top edge */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 0x408u));
    if (w(d1) < 0)                                 /* 0x136728 bge */
        d1 = set_word(d1, 0u);
    if (w(d1) > (int16_t)0x5B0)                    /* 0x136730 cmpi/ble */
        d1 = set_word(d1, 0x5B0u);
    d1 = (uint32_t)(scale * w(d1));                /* 0x13673C muls.w */
    d1 = (uint32_t)(((int32_t)d1) >> 7);           /* 0x13673E asr.l #7 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 0x130u));
    d1 = set_word(d1, (uint16_t)(w(d1) >> 4));     /* 0x136744 asr.w #4 */
    top = (uint16_t)d1;                            /* 0x136746 move.w d1,(a7) */

    /* 0x136746: bottom edge (clamped to <= 0) */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 0x9A8u));
    if (w(d3) > 0)                                 /* 0x13674C ble: only <= 0 survives */
        d3 = set_word(d3, 0u);
    if (w(d3) < (int16_t)0xFA50)                   /* 0x136754 cmpi/bge */
        d3 = set_word(d3, 0xFA50u);
    d3 = (uint32_t)(scale * w(d3));
    d3 = (uint32_t)(((int32_t)d3) >> 7);
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 0xC80u));
    d3 = set_word(d3, (uint16_t)(w(d3) >> 4));
    bot = (uint16_t)d3;                            /* 0x13676A move.w d3,$2(a7) */

    /* 0x13676E: left edge */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 0x45Cu));
    if (w(d2) < 0)                                 /* 0x136772 bge */
        d2 = set_word(d2, 0u);
    if (w(d2) > (int16_t)0x458)                    /* 0x13677A cmpi/ble */
        d2 = set_word(d2, 0x458u);
    d2 = (uint32_t)(scale * w(d2));
    d2 = (uint32_t)(((int32_t)d2) >> 7);
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 0x230u));
    d2 = set_word(d2, (uint16_t)(w(d2) >> 4));
    left = (uint16_t)d2;                           /* 0x136790 move.w d2,$4(a7) */

    /* 0x136794: right edge (clamped to <= 0) */
    d4 = set_word(d4, (uint16_t)((uint16_t)d4 - 0x8A4u));
    if (w(d4) > 0)                                 /* 0x136798 ble: only <= 0 survives */
        d4 = set_word(d4, 0u);
    if (w(d4) < (int16_t)0xFBA8)                   /* 0x1367A0 cmpi/bge */
        d4 = set_word(d4, 0xFBA8u);
    d4 = (uint32_t)(scale * w(d4));
    d4 = (uint32_t)(((int32_t)d4) >> 7);
    d4 = set_word(d4, (uint16_t)((uint16_t)d4 + 0xAD0u));
    d4 = set_word(d4, (uint16_t)(w(d4) >> 4));
    right = (uint16_t)d4;                          /* 0x1367B6 move.w d4,$6(a7) */

    wide = (uint16_t)(bot - top + 1u);             /* 0x1367BA..0x1367C2 $8(a7) */
    high = (uint16_t)(right - left + 1u);          /* 0x1367C6..0x1367D0 $a(a7) */

    a0 = 0x1368EAu;                                /* 0x1367D4 strip widths */
    sel = rd16(m, 0x13690Cu + idx * 2u);           /* 0x1367D8/0x1367E4 */

    /* 0x1367E8: the two horizontal strips (top and bottom edges) */
    d0 = set_word(d0, top);
    d1 = set_word(d1, left);
    d2 = set_word(d2, right);
    d3 = set_word(d3, wide);
    for (;;) {                                     /* 0x1367F6 */
        d4 = 0x10u;                                /* moveq #$10,d4 */
        if ((uint16_t)d3 < (uint16_t)d4)           /* 0x1367F8 cmp/bcc */
            d4 = set_word(d4, (uint16_t)d3);
        d5 = set_word(d5, rd16(m, a0 + (uint16_t)d4 * 2u));   /* 0x136800 */
        ea_queue(m, a5, 0x1CF8u, 0x1D10u, 0x1368CAu, sel,
                 (uint16_t)d1, (uint16_t)d0, (uint16_t)d5, 0, &a2);   /* 0x136804 */
        ea_queue(m, a5, 0x1CFAu, 0x1D14u, 0x1368D2u, sel,
                 (uint16_t)d2, (uint16_t)d0, (uint16_t)d5, 0, &a2);   /* 0x13682A */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d4));  /* 0x136850 */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 - (uint16_t)d4));  /* 0x136852 */
        if (w(d3) <= 0)                            /* 0x136854 bgt */
            break;
    }

    /* 0x136856: the two vertical strips (left and right edges) */
    d0 = set_word(d0, top);
    d1 = set_word(d1, bot);
    d2 = set_word(d2, left);
    d3 = set_word(d3, high);
    for (;;) {                                     /* 0x136864 */
        d4 = 0x10u;                                /* moveq #$10,d4 */
        if ((uint16_t)d3 < (uint16_t)d4)
            d4 = set_word(d4, (uint16_t)d3);
        d5 = set_word(d5, rd16(m, a0 + (uint16_t)d4 * 2u));   /* 0x13686E */
        ea_queue(m, a5, 0x1CFCu, 0x1D18u, 0x1368DAu, sel,
                 (uint16_t)d2, (uint16_t)d0, (uint16_t)d5, 1, &a2);   /* 0x136872 */
        ea_queue(m, a5, 0x1CFEu, 0x1D1Cu, 0x1368E2u, sel,
                 (uint16_t)d2, (uint16_t)d1, (uint16_t)d5, 1, &a2);   /* 0x136898 */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d4));  /* 0x1368BE */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 - (uint16_t)d4));  /* 0x1368C0 */
        if (w(d3) <= 0)                            /* 0x1368C2 bgt */
            break;
    }

    /* A2 is only clobbered when a queue was appended */
    r->a[2] = a2;
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->d[4] = d4; r->d[5] = d5;
    r->a[0] = a0; r->a[1] = 0x13690Cu + idx * 2u;
    r->a[7] = sp + 4u;                             /* 0x1368C8 rts */
    return 0;
}
