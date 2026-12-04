/* ROM 0x0CA9E2: "turn into a spike"-style transition: flip the sprite bits
 * (A6+1 bit 7 set, bit 2 of A6 toggled), count the timer A6+0x62 down; when it
 * expires place the object at (0xA8,0x40) with the previous positions too,
 * reload the timer with 0x60, bump the sub-state A6+0x66, clear bit 2 of A6,
 * install 0x0CA380 as both update pointers (A6+0x26/A6+0x2A) and zero the
 * angle A6+0x2E. */
#include "bb_auto.h"

int Bb_0CA9E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t t;

    wr8(m, a6 + 0x1u, (uint8_t)(rd8(m, a6 + 0x1u) | 0x80u));  /* 0x0CA9E2 bset #7 */
    wr8(m, a6, (uint8_t)(rd8(m, a6) ^ 0x04u));                 /* 0x0CA9E8 bchg #2 */
    t = (uint16_t)(rd16(m, a6 + 0x62u) - 1u);                  /* 0x0CA9EC subq.w */
    wr16(m, a6 + 0x62u, t);
    if ((t & 0x8000u) == 0u) {                                 /* 0x0CA9F0 bpl */
        r->a[7] += 4u;                                         /* 0x0CAA2C rts */
        return 0;
    }
    wr16(m, a6 + 0x06u, 0x00A8u);               /* 0x0CA9F2 */
    wr16(m, a6 + 0x1Au, 0x00A8u);               /* 0x0CA9F8 */
    wr16(m, a6 + 0x0Au, 0x0040u);               /* 0x0CA9FE */
    wr16(m, a6 + 0x1Eu, 0x0040u);               /* 0x0CAA04 */
    wr16(m, a6 + 0x62u, 0x0060u);               /* 0x0CAA0A */
    wr8(m, a6 + 0x66u, (uint8_t)(rd8(m, a6 + 0x66u) + 1u)); /* 0x0CAA10 addq.b */
    wr8(m, a6, (uint8_t)(rd8(m, a6) & (uint8_t)~0x04u)); /* 0x0CAA14 bclr #2 */
    wr32(m, a6 + 0x26u, 0x000CA380u);           /* 0x0CAA18 */
    wr32(m, a6 + 0x2Au, 0x000CA380u);           /* 0x0CAA20 */
    wr16(m, a6 + 0x2Eu, 0u);                    /* 0x0CAA28 clr.w */
    r->a[7] += 4u;                              /* 0x0CAA2C rts */
    return 0;
}
