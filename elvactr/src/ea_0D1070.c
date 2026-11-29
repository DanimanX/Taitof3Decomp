/* ROM 0x0D1070: move the track cursor A5+0x1BAC forward by D0 along the
 * nibble bitmap at A5+0x1BB8 (one 4-bit cell per high word of the 16.16
 * position) and leave in D0 the distance back to the nearest marker change.
 *
 * The clamp at the top keeps cursor+step under the limit at A5+0x1BD2; when
 * the marker of the current cell and the one of the cell reached differ, the
 * routine walks forward in 4-bit steps to where the marker changes, converts
 * that cell index back to a 16.16 position and returns the delta. The result
 * is always stored at A5+0x1BB0. */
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

int Ea_0D1070(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1, d2, d3, d4;
    uint32_t a0;

    /* 0x0D1070 move.l $1bd2(a5),d2 ; 0x0D1074 clr.w d2 */
    d2 = set_word(rd32(m, a5 + 0x1BD2u), 0u);
    d1 = rd32(m, a5 + 0x1BACu) + d0;               /* 0x0D1076..0x0D107A */
    d2 -= d1;                                       /* 0x0D107C sub.l d1,d2 */
    if ((int32_t)d2 < 0)                            /* 0x0D107E bpl $d1082 */
        d0 += d2;                                   /* 0x0D1080 add.l d2,d0 */

    a0 = rd32(m, a5 + 0x1BB8u);                     /* 0x0D1082 */

    /* 0x0D1086..0x0D109E: marker cell of the cursor and of cursor+step.
     * The high word of a 16.16 position is the nibble index, used as a bit
     * offset into the bitmap. */
    d3 = rd32(m, a5 + 0x1BACu);
    d2 = d3;
    d2 = set_word(d2, 0u);                          /* 0x0D108C clr.w d2 */
    d2 = (d2 << 16) | (d2 >> 16);                   /* 0x0D108E swap d2 */
    d2 <<= 2;                                       /* 0x0D1090 lsl.l #2,d2 */
    d4 = bfext(m, a0, d2, 4u);                      /* 0x0D1092 bfextu */
    d3 += d0;                                       /* 0x0D1096 add.l d0,d3 */
    d3 = set_word(d3, 0u);                          /* 0x0D1098 clr.w d3 */
    d3 = (d3 << 16) | (d3 >> 16);                   /* 0x0D109A swap d3 */
    d3 <<= 2;                                       /* 0x0D109C lsl.l #2,d3 */
    d3 = bfext(m, a0, d3, 4u);                      /* 0x0D109E bfextu */

    /* 0x0D10A2 cmp.w d4,d3 ; 0x0D10A4 beq $d10ba */
    if ((uint16_t)d4 != (uint16_t)d3) {
        /* 0x0D10A6..0x0D10AE: step one cell at a time while the marker is
         * still the one of the starting cell */
        do {
            d2 += 4u;                               /* 0x0D10A6 addq.l #4,d2 */
            d3 = bfext(m, a0, d2, 4u);              /* 0x0D10A8 */
        } while ((uint16_t)d4 == (uint16_t)d3);     /* 0x0D10AC beq $d10A6 */

        d2 >>= 2;                                   /* 0x0D10B0 lsr.l #2,d2 */
        d2 = (d2 << 16) | (d2 >> 16);               /* 0x0D10B2 swap d2 */
        d2 -= rd32(m, a5 + 0x1BACu);                /* 0x0D10B4 */
        d0 = d2;                                    /* 0x0D10B8 move.l d2,d0 */
    }

    wr32(m, a5 + 0x1BB0u, d0);                      /* 0x0D10BA */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x0D10BE rts */
    return 0;
}
