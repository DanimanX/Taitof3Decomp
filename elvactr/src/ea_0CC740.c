/* ROM 0x0CC740: append the scrolling-wall "shutter" sprite records to the two
 * per-frame sprite rings once the camera window (A5+0x1BC4/0x1BC6) is on
 * screen. Four rows 0x10 apart, two mirrored records each, glyph 0x3E5E6 on
 * the A5+0x1D00 ring; then the two vertical edges from the screen anchors at
 * A5+0x1C4E/0x1C50, glyph 0x3E58E on A5+0x1D00 and glyph 0x3E5BA on the
 * A5+0x1D1C ring. Each record is 18 bytes (8 words + a long glyph), pushed
 * downward, and the ring's word budget at A5+0x1CF0 / A5+0x1CFE is spent one
 * per record. No calls: only A0 and the low words of D0-D4 change. */
#include "ea_auto.h"

/* 0xCC77A-style block: 8 words and a long pushed down from A0. */
static uint32_t cc740_rec(const f3mem_t *m, uint32_t a0, uint16_t sel,
                          uint16_t a, uint16_t b, uint32_t glyph)
{
    a0 -= 2u; wr16(m, a0, 0u);             /* clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, sel);            /* clr.w -(a0) / move.w #1,-(a0) */
    a0 -= 2u; wr16(m, a0, 0x00BEu);        /* move.w #$be,-(a0) */
    a0 -= 2u; wr16(m, a0, a);              /* move.w dX,-(a0) */
    a0 -= 2u; wr16(m, a0, b);              /* move.w dY,-(a0) */
    a0 -= 2u; wr16(m, a0, 0u);             /* clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0u);             /* clr.w -(a0) */
    a0 -= 4u; wr32(m, a0, glyph);          /* move.l #glyph,-(a0) */
    return a0;
}

/* One "if (wg) { emit; budget--; ring_ptr = A0; }" guard. */
#define CC740_PUT(cnt, ptr, sel, x, y, glyph)                     \
    do {                                                          \
        if (rd16(m, a5 + (cnt)) != 0u) {                          \
            a0 = cc740_rec(m, rd32(m, a5 + (ptr)), (sel),          \
                           (uint16_t)(x), (uint16_t)(y), (glyph));\
            wr16(m, a5 + (cnt),                                   \
                 (uint16_t)(rd16(m, a5 + (cnt)) - 1u));           \
            wr32(m, a5 + (ptr), a0);                              \
        }                                                         \
    } while (0)

int Ea_0CC740(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint16_t d0 = (uint16_t)r->d[0], d1 = (uint16_t)r->d[1];
    uint16_t d2 = (uint16_t)r->d[2], d3 = (uint16_t)r->d[3];
    uint16_t d4 = (uint16_t)r->d[4];

    /* 0CC740: off screen, nothing to add */
    if ((int16_t)rd16(m, a5 + 0x1BC4u) <= 0x0210)      /* cmpi.w #$210 ; ble */
        goto done;
    if ((int16_t)rd16(m, a5 + 0x1BC6u) >= 0x00E8)      /* cmpi.w #$e8 ; bge */
        goto done;

    /* 0CC754 */
    d0 = (uint16_t)(0x00D0u - rd16(m, a5 + 0x1BC6u));
    d1 = (uint16_t)(0x0210u - rd16(m, a5 + 0x1BC4u));
    d2 = (uint16_t)(0x0310u - rd16(m, a5 + 0x1BC4u));
    d3 = 2u;                                           /* moveq #2,d3 */

    /* 0CC76E: three rows upward, D3 counting 2,1,0 then -1 */
    for (;;) {
        if ((int16_t)d0 <= -0x10)                      /* cmpi.w #$fff0 ; ble */
            goto anchors;
        CC740_PUT(0x1CF0u, 0x1D00u, 0u, d0, d1, 0x0003E5E6u);
        CC740_PUT(0x1CF0u, 0x1D00u, 1u, d0, d2, 0x0003E5E6u);
        d0 = (uint16_t)(d0 - 0x10u);                   /* 0CC7C6 subi.w #$10,d0 */
        d3 = (uint16_t)(d3 - 1u);                      /* 0CC7CA dbra d3 */
        if (d3 != 0xFFFFu)
            continue;
        break;
    }

anchors:
    /* 0CC7CE: the two screen anchors, mirrored about the centre */
    d0 = (uint16_t)(rd16(m, a5 + 0x1C4Eu) >> 2);       /* lsr.w #2 */
    d0 = (uint16_t)(d0 + 8u);
    d1 = d0;
    d0 = (uint16_t)-d0;                                /* neg.w d0 */
    d1 = (uint16_t)(d1 + 0x00A0u);                     /* addi.w #$a0,d1 */
    d2 = (uint16_t)(rd16(m, a5 + 0x1C50u) >> 2);
    d2 = (uint16_t)(d2 + 8u);
    d3 = d2;
    d2 = (uint16_t)-d2;
    d3 = (uint16_t)(d3 + 0x00A0u);
    d4 = (uint16_t)(0x00C8u - rd16(m, a5 + 0x1BC6u));
    if ((int16_t)d4 <= -0x10)                          /* 0CC7F6 ble */
        goto done;

    CC740_PUT(0x1CF0u, 0x1D00u, 0u, d4, d0, 0x0003E58Eu);   /* 0CC7FE */
    CC740_PUT(0x1CF0u, 0x1D00u, 1u, d4, d1, 0x0003E58Eu);   /* 0CC826 */
    d0 = (uint16_t)(d0 + 8u);                          /* 0CC850 */
    d1 = (uint16_t)(d1 - 8u);                          /* 0CC852 */
    CC740_PUT(0x1CFEu, 0x1D1Cu, 0u, d4, d0, 0x0003E5BAu);   /* 0CC854 */
    CC740_PUT(0x1CFEu, 0x1D1Cu, 1u, d4, d1, 0x0003E5BAu);   /* 0CC87C */
    d4 = (uint16_t)(d4 - 0x10u);                       /* 0CC8A6 */
    if ((int16_t)d4 <= -0x10)                          /* 0CC8AA ble */
        goto done;
    CC740_PUT(0x1CF0u, 0x1D00u, 0u, d4, d2, 0x0003E58Eu);   /* 0CC8B2 */
    CC740_PUT(0x1CF0u, 0x1D00u, 1u, d4, d3, 0x0003E58Eu);   /* 0CC8DA */
    d2 = (uint16_t)(d2 + 8u);                          /* 0CC904 */
    d3 = (uint16_t)(d3 - 8u);                          /* 0CC906 */
    CC740_PUT(0x1CFEu, 0x1D1Cu, 0u, d4, d2, 0x0003E5BAu);   /* 0CC908 */
    CC740_PUT(0x1CFEu, 0x1D1Cu, 1u, d4, d3, 0x0003E5BAu);   /* 0CC930 */

done:
    /* 0CC95A rts: the low words of D0-D4 and A0 are whatever the last block
     * left; D5-D7, A1-A6 and SP are untouched. */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
    r->a[0] = a0;
    r->a[7] += 4u;                                     /* the rts pops the PC */
    return 0;
}
