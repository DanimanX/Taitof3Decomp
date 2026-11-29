/* ROM 0x15647A: rebuild the four corner points of the hit quad on the task at
 * A4.  A4+0x44 points at a ROM descriptor (the spawner at 0x156424 stores
 * 0x1564FC there); that descriptor's +4 field points at a size word pair
 * {w,h} (0x4B4BE = {2,1}).  The task's own world position (words at A4+0x0C /
 * A4+0x10) is shifted by the sprite half size ((h+1)<<3, (w+1)<<4) and each
 * of the descriptor's four packed (x,y) long pairs at +8/+0x0C/+0x10/+0x14
 * gets those shifts added to both of its 16-bit halves (add.w / swap /
 * add.w / swap, so no carry crosses from the low half into the high half).
 * The results land at A4+0x24/0x2C/0x34/0x3C.
 *
 *   15647A  A0 = (A4+0x44)                       ; descriptor pointer
 *   15647E  D0 = (A4+0x0C).w                     ; world X, low word only
 *   156482  D2 = (A4+0x10).w                     ; world Y
 *   156486  A1 = ([A4+0x44], 4).l                ; rd32(rd32(A4+0x44)+4)
 *   15648E  D3 = (A1+2).w ; +1 ; <<3 ; D0 -= D3
 *   156498  D3 = (A1+0).w ; +1 ; <<4 ; D2 -= D3
 *   1564A0  A4+0x24 = (A0+8).l    + (D0w, D0w)
 *   1564B0  A4+0x2C = (A0+0x0C).l + (D2w, D2w)
 *   1564C0  A4+0x34 = (A0+0x10).l + (D0w, D0w)
 *   1564D0  A4+0x3C = (A0+0x14).l + (D2w, D2w)
 *   1564E0  rts
 *
 * No stack use, no branches; A4 is untouched, A7 gains 4 from the rts. */
#include "ea_auto.h"

static uint16_t word_of(uint32_t v)
{
    return (uint16_t)v;
}

/* add.w inc,D1 ; swap D1 ; add.w inc,D1 ; swap D1 -- each 16-bit half is
 * incremented on its own, so no carry crosses from the low half into the
 * high half. */
static uint32_t ea_15647A_add_halves(uint32_t v, uint16_t inc)
{
    uint16_t lo = (uint16_t)((uint16_t)v + inc);
    uint16_t hi = (uint16_t)((uint16_t)(v >> 16) + inc);

    return ((uint32_t)hi << 16) | (uint32_t)lo;
}

int Ea_15647A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0, a1, d0, d1, d2, d3;

    a0 = rd32(m, a4 + 0x0044u);                                  /* 0x15647A */

    d0 = set_word(r->d[0], rd16(m, a4 + 0x000Cu));               /* 0x15647E */
    d2 = set_word(r->d[2], rd16(m, a4 + 0x0010u));               /* 0x156482 */

    a1 = rd32(m, a0 + 4u);                                       /* 0x156486 */

    /* 0x15648E..0x156496: D0 -= ((word at A1+2) + 1) << 3 */
    d3 = set_word(r->d[3], rd16(m, a1 + 2u));
    d3 = set_word(d3, (uint16_t)(word_of(d3) + 1u));
    d3 = set_word(d3, (uint16_t)(word_of(d3) << 3));
    d0 = set_word(d0, (uint16_t)(word_of(d0) - word_of(d3)));

    /* 0x156498..0x15649E: D2 -= ((word at A1) + 1) << 4 */
    d3 = set_word(d3, rd16(m, a1 + 0u));
    d3 = set_word(d3, (uint16_t)(word_of(d3) + 1u));
    d3 = set_word(d3, (uint16_t)(word_of(d3) << 4));
    d2 = set_word(d2, (uint16_t)(word_of(d2) - word_of(d3)));

    /* 0x1564A0..0x1564AC */
    d1 = ea_15647A_add_halves(rd32(m, a0 + 0x0008u), word_of(d0));
    wr32(m, a4 + 0x0024u, d1);

    /* 0x1564B0..0x1564BC */
    d1 = ea_15647A_add_halves(rd32(m, a0 + 0x000Cu), word_of(d2));
    wr32(m, a4 + 0x002Cu, d1);

    /* 0x1564C0..0x1564CC */
    d1 = ea_15647A_add_halves(rd32(m, a0 + 0x0010u), word_of(d0));
    wr32(m, a4 + 0x0034u, d1);

    /* 0x1564D0..0x1564DC */
    d1 = ea_15647A_add_halves(rd32(m, a0 + 0x0014u), word_of(d2));
    wr32(m, a4 + 0x003Cu, d1);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = r->a[7] + 4u;                                      /* 0x1564E0 rts */
    return 0;
}
