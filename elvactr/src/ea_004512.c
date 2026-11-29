/* ROM 0x004512: sample the tile-map row/box at (A4+0x46 + D1, A4+0x4A - 1 +
 * D0) via 0x0BD8A4 and return the 15-bit distance between the box's two edge
 * words. Saves/restores D2-D3 across the call. */
#include "ea_auto.h"

int Ea_004512(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];

    r->a[7] -= 8u;                                 /* 0x004512 movem.l d2-d3,-(a7) */
    wr32(m, r->a[7], d2);
    wr32(m, r->a[7] + 4u, d3);

    d2 = set_word(d2, (uint16_t)d0);               /* 0x004516 move.w d0,d2 */
    d3 = set_word(d3, (uint16_t)d1);               /* 0x004518 move.w d1,d3 */
    d0 = set_word(d0, rd16(m, a4 + 0x0046u));      /* 0x00451A move.w $46(a4),d0 */
    d1 = set_word(d1, rd16(m, a4 + 0x004Au));      /* 0x00451E move.w $4a(a4),d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u)); /* 0x004522 subq.w #$1,d1 */

    {                                              /* 0x004524 exg.l d1,d0 */
        uint32_t t = d0;
        d0 = d1;
        d1 = t;
    }

    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d2)); /* 0x004526 add.w d2,d1 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d3)); /* 0x004528 add.w d3,d0 */
    r->d[0] = d0;
    r->d[1] = d1;

    push_long(m, r, 0x004530u);                    /* 0x00452A jsr $bd8a4 */
    Ea_0BD8A4(m, r);

    d0 = r->d[0];                                  /* 0x004530 move.w $2(a0),d0 */
    d0 = set_word(d0, rd16(m, r->a[0] + 2u));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, r->a[0]))); /* 0x004534 */
    d0 = set_word(d0, (uint16_t)d0 & 0x7FFFu);     /* 0x004536 andi.w #$7fff,d0 */
    r->d[0] = d0;

    r->d[2] = rd32(m, r->a[7]);                    /* 0x00453A movem.l (a7)+,d2-d3 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->a[7] += 4u;                                 /* 0x00453E rts */
    return 0;
}
