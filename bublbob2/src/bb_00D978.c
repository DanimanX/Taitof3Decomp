/* ROM 0x00D978: hide the "insert coin / push start" sign sprite: clear bit 2
 * (sprite-off) of the flags byte A4. Jump-table target of 0x00D92C (table
 * 0x00D9A0, kind 0) with A4 = A6+0x40 (the sprite record) already set.
 * The rts at 0x00D97C is also the first word of the kind table 0x00D97C. */
#include "bb_auto.h"

int Bb_00D978(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr8(m, a4, (uint8_t)(rd8(m, a4) & ~0x04u));    /* 0x00D978 bclr.b #2,(a4) */
    r->a[7] += 4u;                                 /* 0x00D97C rts */
    return 0;
}
