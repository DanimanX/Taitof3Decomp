/* ROM 0x0B6830: draw the two-digit rank (D3, -1 = none: blank) and the
 * value digits D4 of a name-entry line into the 4 sprite records from A0+2
 * (10 bytes apart: glyph long from the tables 0x0B571C/0x0B5720 by rank and
 * 0x0B57D4/0x0B57D8 by D4, +1 from rank 18 on), coloured by the blink phase
 * A5+0x6E08+D6 through 0x0B682A. */
#include "bb_auto.h"

int Bb_0B6830(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1;
    uint16_t d5 = 0u;                          /* 0x0B6830 clr.w d5 */
    uint8_t c;

    if ((uint16_t)r->d[3] & 0x8000u) {         /* 0x0B6832 tst.w d3 ; bpl */
        r->d[3] &= 0xFFFF0000u;                /* 0x0B6836 clr.w d3 */
        r->d[4] &= 0xFFFF0000u;                /* 0x0B6838 clr.w d4 */
        d5 = 2u;                               /* 0x0B683A */
    }
    d5 = (uint16_t)((d5 & 0xFF00u) | (uint8_t)(d5 + rd8(m, r->a[5] + 0x6E08u + (uint32_t)(int32_t)(int16_t)r->d[6]))); /* 0x0B683E add.b */
    d5 &= 3u;                                  /* 0x0B6844 andi.w #3 */
    c = rd8(m, 0x000B682Au + d5);              /* 0x0B6848 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | c;
    a1 = r->a[0] + 2u;                         /* 0x0B684C-0x0B684E */
    r->d[0] = rd32(m, 0x000B571Cu + (uint32_t)(int32_t)(int16_t)r->d[3] * 8u); /* 0x0B6852 */
    wr32(m, a1, r->d[0]); wr8(m, a1 + 9u, c); a1 += 0x0Au; /* 0x0B6858-0x0B685E */
    r->d[0] = rd32(m, 0x000B5720u + (uint32_t)(int32_t)(int16_t)r->d[3] * 8u); /* 0x0B6862 */
    wr32(m, a1, r->d[0]); wr8(m, a1 + 9u, c); a1 += 0x0Au; /* 0x0B6868-0x0B686E */
    if ((int16_t)(uint16_t)r->d[3] >= 0x12)    /* 0x0B6872 cmpi.w #$12,d3 ; blt */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[4] + 1u); /* 0x0B6878 */
    r->d[0] = rd32(m, 0x000B57D4u + (uint32_t)(int32_t)(int16_t)r->d[4] * 8u); /* 0x0B687A */
    wr32(m, a1, r->d[0]); wr8(m, a1 + 9u, c); a1 += 0x0Au; /* 0x0B6880-0x0B6886 */
    r->d[0] = rd32(m, 0x000B57D8u + (uint32_t)(int32_t)(int16_t)r->d[4] * 8u); /* 0x0B688A */
    wr32(m, a1, r->d[0]); wr8(m, a1 + 9u, c);  /* 0x0B6890-0x0B6892 */
    r->a[1] = a1;
    r->a[7] += 4u;                             /* 0x0B6896 rts */
    return 0;
}
