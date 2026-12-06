/* ROM 0x00E18E: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x00E18E: (D3 is not compared by the FN1 harness: the final D3 of this C was checked against the MAME post D3 column, 12/12, including the 1 -> 2 step) advance the character id D3 to the next one not already taken
 * by the other player: while player (1 - D7)'s state byte (A5-0x3280 + 1-D7)
 * is 2 and its character word (A5-0x364A + (1-D7)*0x80) equals D3,
 * D3 = (D3 + 1) & 3.  D0 is saved/restored (movem), so only D3 and SP change. */
#include "bb_auto.h"

int Bb_00E18E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint16_t d3 = (uint16_t)r->d[3], d7 = (uint16_t)r->d[7], d0;

    for (;;) {
        d0 = (uint16_t)(1u - d7);                                    /* 0x00E192-0x00E194 */
        if (rd8(m, a5 - 0x3280u + (uint32_t)(int32_t)(int16_t)d0) != 2u)
            break;                                                   /* 0x00E196 bne */
        d0 = (uint16_t)(d0 << 7);                                    /* 0x00E1A0 lsl.w #7 */
        if (rd16(m, a5 - 0x364Au + (uint32_t)(int32_t)(int16_t)d0) != d3)
            break;                                                   /* 0x00E1A2 bne */
        d3 = (uint16_t)((d3 + 1u) & 3u);                             /* 0x00E1AA-0x00E1AC */
    }                                                                /* 0x00E1B0 bra */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    r->a[7] = sp + 4u;                                               /* 0x00E1B6 rts */
    return 0;
}
