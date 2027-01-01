/* ROM 0x092600: decrement timer at (A4) via 0x0925F4 tail while non-zero, then load velocity from table 0x00A65C, reset (A4), and advance state (A6) to 0x00092640. */
#include "pb_auto.h"

int Pb_092600(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint32_t d0 = rd32(m, a4);                      /* 0x092600 movem.l (a4), d0 */
    uint32_t d1;
    uint32_t d2;
    uint32_t d3;
    uint32_t d4;
    uint32_t a0;
    uint16_t cnt = (uint16_t)(d0 - 1u);

    d0 = set_word(d0, cnt);
    r->d[0] = d0;
    if (cnt != 0xFFFFu) {                           /* 0x092604 dbra d0, $925f4 */
        wr32(m, a4, d0);                            /* 0x0925F4 movem.l d0, (a4) */
        wr32(m, a6, 0x00092600u);                   /* 0x0925F8 move.l #$92600, (a6) */
        r->a[7] += 4u;                              /* 0x0925FE rts */
        return 0;
    }

    d2 = set_word(r->d[2], 0x0010u);                /* 0x092608 move.w #$10, d2 */
    d2 = set_word(d2, (uint16_t)(int16_t)(int8_t)d2); /* 0x09260C ext.w d2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d2)); /* 0x09260E add.w d2, d2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d2)); /* 0x092610 add.w d2, d2 */
    d3 = set_word(r->d[3], (uint16_t)d2);           /* 0x092612 move.w d2, d3 */
    d3 = set_word(d3, (uint16_t)(d3 - 0x0100u));    /* 0x092614 subi.w #$100, d3 */
    a0 = 0x0000A65Cu;                               /* 0x092618 lea.l $a65c.l, a0 */
    d3 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d3); /* 0x09261E move.l (a0, d3.w), d3 */
    d2 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d2); /* 0x092622 move.l (a0, d2.w), d2 */
    d0 = 0xFFF00000u;                               /* 0x092626 move.l #$fff00000, d0 */
    d1 = 0x00D00000u;                               /* 0x09262C move.l #$d00000, d1 */
    d4 = 0u;                                        /* 0x092632 moveq #$0, d4 */

    wr32(m, a4 + 0u, d0);                           /* 0x092634 movem.l d0-d4, (a4) */
    wr32(m, a4 + 4u, d1);
    wr32(m, a4 + 8u, d2);
    wr32(m, a4 + 12u, d3);
    wr32(m, a4 + 16u, d4);
    wr32(m, a6, 0x00092640u);                       /* 0x092638 move.l #$92640, (a6) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x09263E rts */
    return 0;
}
