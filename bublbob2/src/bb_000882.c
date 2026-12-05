/* ROM 0x000882: head of the boot/attract task's per-frame loop: discard the
 * two long arguments it was entered with, re-initialise the six default
 * high-score entries through 0x00B5498 and push yield code 1 for Line-A
 * 0xA010 (handler 0x0E9716).
 * PREFIX ONLY: $A010 hands the frame to the scheduler, so the capture stops at
 * the trap PC (0x00088E); the yield itself is not part of this translation. */
#include "bb_auto.h"

int Bb_000882(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 8u;                              /* 0x000882 addq.l #$8,a7 */

    push_long(m, r, 0x0000088Au);               /* 0x000884 jsr $b5498.l */
    if (Bb_0B5498(m, r) < 0)
        return -1;

    push_word(m, r, 1u);                        /* 0x00088A move.w #$1,-(a7) */
    /* 0x00088E dc.w $a010 -> 0x0E9716: yield; capture exit. */
    return 0;
}
