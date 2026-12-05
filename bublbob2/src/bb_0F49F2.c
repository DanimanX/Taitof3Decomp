/* ROM 0x0F49F2: enter the "round clear" sub-mode: set A5-0x7343 = 2, run the
 * 0x0F4580 setup, clear the long A5-0x72B0 and push yield code 1 for Line-A
 * 0xA010.
 * PREFIX ONLY: the capture exits at the $A010 trap (0x0F4A04). */
#include "bb_auto.h"

int Bb_0F49F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 - 0x7343u, 2u);                    /* 0x0F49F2 move.b #$2,-$7343(a5) */
    push_long(m, r, 0x0F49FCu);                  /* 0x0F49F8 jsr $f4580(pc) */
    if (Bb_0F4580(m, r) < 0)
        return -1;
    wr32(m, a5 - 0x72B0u, 0u);                   /* 0x0F49FC clr.l -$72b0(a5) */
    push_word(m, r, 1u);                         /* 0x0F4A00 move.w #$1,-(a7) */
    /* 0x0F4A04 dc.w $a010 -> 0x0E9716: yield; capture exit. */
    return 0;
}
