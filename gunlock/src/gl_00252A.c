/* ROM 0x00252A: Draw one 2x2-tile ASCII glyph ('0'-'9', 'A'-'Z', '.', '?', '_')
 * from D1.b (preserving D1[31:8] as tile attribute) at tilemap cursor A0,
 * advancing A0 by 0x100. Other characters clear the 2x2 tile area. */
#include "gl_auto.h"

int Gl_00252A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t ch = (uint8_t)r->d[1];
    uint16_t idx;
    uint32_t tbl;

    push_word(m, r, (uint16_t)r->d[2]);        /* 0x00252A move.w d2,-(a7) */
    r->d[2] &= 0xFFFF0000u;                     /* 0x00252C clr.w d2 */

    if (ch >= 0x30u && ch <= 0x39u) {           /* 0x00252E..0x002538 '0'..'9' */
        ch = (uint8_t)(ch - 0x30u);             /* 0x0025AA subi.b #$30,d1 */
    } else if (ch >= 0x41u && ch <= 0x5Au) {    /* 0x00253A..0x002544 'A'..'Z' */
        ch = (uint8_t)(ch - 0x37u);             /* 0x00256E subi.b #$37,d1 */
    } else if (ch == 0x2Eu) {                   /* 0x002546..0x00254A '.' (no capture reaches it yet) */
        ch = 0x24u;                             /* 0x0025B0 move.b #$24,d1 */
    } else if (ch == 0x5Fu) {                   /* 0x00254C..0x002550 '_' (no capture reaches it yet) */
        ch = 0x26u;                             /* 0x0025BC move.b #$26,d1 */
    } else if (ch == 0x3Fu) {                   /* 0x002552..0x002556 '?' */
        ch = 0x25u;                             /* 0x0025B6 move.b #$25,d1 */
    } else {                                    /* 0x002558..0x00256C (no capture reaches it yet) */
        wr16(m, a0, 0u);                        /* 0x002558 clr.w (a0) */
        wr16(m, a0 + 0x80u, 0u);                /* 0x00255A clr.w $80(a0) */
        wr16(m, a0 - 2u, 0u);                   /* 0x00255E clr.w -$2(a0) */
        wr16(m, a0 + 0x7Eu, 0u);                /* 0x002562 clr.w $7e(a0) */
        r->a[0] = a0 + 0x100u;                  /* 0x002566 lea $100(a0),a0 */
        r->d[2] = set_word(r->d[2], rd16(m, r->a[7])); /* 0x00256A move.w (a7)+,d2 */
        r->a[7] += 2u;
        r->a[7] += 4u;                          /* 0x00256C rts */
        return 0;
    }

    r->d[1] = (r->d[1] & 0xFFFFFF00u) | ch;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | ch;     /* 0x002572 move.b d1,d2 */
    idx = (uint16_t)(r->d[2] & 0xFFFFu);
    tbl = 0x0025C2u + (uint32_t)idx * 4u;

    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, tbl + 0u); /* 0x002574 move.b $25c2(pc,d2.w*4),d1 */
    wr16(m, a0 - 2u, (uint16_t)r->d[1]);        /* 0x00257C move.w d1,-$2(a0) */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, tbl + 1u); /* 0x002580 move.b $25c3(pc,d2.w*4),d1 */
    wr16(m, a0, (uint16_t)r->d[1]);             /* 0x002588 move.w d1,(a0) */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, tbl + 2u); /* 0x00258A move.b $25c4(pc,d2.w*4),d1 */
    wr16(m, a0 + 0x7Eu, (uint16_t)r->d[1]);     /* 0x002592 move.w d1,$7e(a0) */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, tbl + 3u); /* 0x002596 move.b $25c5(pc,d2.w*4),d1 */
    wr16(m, a0 + 0x80u, (uint16_t)r->d[1]);     /* 0x00259E move.w d1,$80(a0) */
    r->a[0] = a0 + 0x100u;                      /* 0x0025A2 lea $100(a0),a0 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7])); /* 0x0025A6 move.w (a7)+,d2 */
    r->a[7] += 2u;
    r->a[7] += 4u;                              /* 0x0025A8 rts */
    return 0;
}
