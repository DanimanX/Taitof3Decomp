/* ROM 0x0D10C0: the mirror of 0x0D1070. Move the track cursor A5+0x1BAC by
 * D0 along the nibble bitmap at A5+0x1BB8 and return, in D0, the signed
 * distance to the nearest marker change: the clamp at the top keeps
 * cursor+step under the limit at A5+0x1BD0, and when the two markers differ
 * the routine walks back in 4-bit cells until the marker changes, then
 * converts that cell index back to a 16.16 position. The result is also
 * stored at A5+0x1BB0. */
#include "ea_auto.h"

/* 4-bit field at bit offset off (MSB-first, 68020 memory numbering) of the
 * byte string at base -- the nibble-map read the ROM does with bfextu. */
static uint32_t bfext(const f3mem_t *m, uint32_t base, uint32_t off,
                      unsigned width)
{
    uint32_t v = 0u;

    for (unsigned i = 0; i < width; ++i) {
        uint32_t bit = off + i;
        v = (v << 1) |
            (uint32_t)((rd8(m, base + (bit >> 3)) >> (7u - (bit & 7u))) & 1u);
    }
    return v;
}

int Ea_0D10C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1, d2, d3, d4;
    uint32_t a0;

    /* 0x0D10C0 move.l $1bd0(a5),d2 ; 0x0D10C4 clr.w d2 */
    d2 = set_word(rd32(m, a5 + 0x1BD0u), 0u);
    d1 = rd32(m, a5 + 0x1BACu) + d0;               /* 0x0D10C6..0x0D10CA */
    d1 -= d2;                                       /* 0x0D10CC sub.l d2,d1 */
    if ((int32_t)d1 < 0)                            /* 0x0D10CE bpl $d10D2 */
        d0 -= d1;                                   /* 0x0D10D0 sub.l d1,d0 */

    a0 = rd32(m, a5 + 0x1BB8u);                     /* 0x0D10D2 */

    /* 0x0D10D6..0x0D10EE: marker cell of the cursor and of cursor+step, the
     * high word of the 16.16 position being the cell index in bits */
    d2 = rd32(m, a5 + 0x1BACu);
    d3 = d2;
    d2 = set_word(d2, 0u);                          /* 0x0D10DC clr.w d2 */
    d2 = (d2 << 16) | (d2 >> 16);                   /* 0x0D10DE swap d2 */
    d2 <<= 2;                                       /* 0x0D10E0 lsl.l #2,d2 */
    d4 = bfext(m, a0, d2, 4u);                      /* 0x0D10E2 bfextu */
    d3 += d0;                                       /* 0x0D10E6 add.l d0,d3 */
    d3 = set_word(d3, 0u);                          /* 0x0D10E8 clr.w d3 */
    d3 = (d3 << 16) | (d3 >> 16);                   /* 0x0D10EA swap d3 */
    d3 <<= 2;                                       /* 0x0D10EC lsl.l #2,d3 */
    d3 = bfext(m, a0, d3, 4u);                      /* 0x0D10EE bfextu */

    /* 0x0D10F2 cmp.w d4,d3 ; 0x0D10F4 beq $d110C */
    if ((uint16_t)d4 != (uint16_t)d3) {
        /* 0x0D10F6..0x0D10FE: step back one cell at a time while the marker
         * is still the one of the starting cell */
        do {
            d2 -= 4u;                               /* 0x0D10F6 subq.l #4,d2 */
            d3 = bfext(m, a0, d2, 4u);              /* 0x0D10F8 */
        } while ((uint16_t)d4 == (uint16_t)d3);     /* 0x0D10FC beq $d10F6 */

        d2 += 4u;                                   /* 0x0D1100 addq.l #4,d2 */
        d2 >>= 2;                                   /* 0x0D1102 lsr.l #2,d2 */
        d2 = (d2 << 16) | (d2 >> 16);               /* 0x0D1104 swap d2 */
        d2 -= rd32(m, a5 + 0x1BACu);                /* 0x0D1106 */
        d0 = d2;                                    /* 0x0D110A move.l d2,d0 */
    }

    wr32(m, a5 + 0x1BB0u, d0);                      /* 0x0D110C */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x0D1110 rts */
    return 0;
}
