/* ROM 0x01C016: drift half of D0 to the right (+x): D0 >>= 1 and add it to the
 * x position +0x6 of the object A6 (jump table 0x01BFC2 of the airborne state
 * 0x01BEFA); the block then rejoins the loop check 0x01C032. */
#include "bb_auto.h"

int Bb_01C016(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 1);      /* 0x01C016 asr.l #1,d0 */
    wr32(m, r->a[6] + 6u, rd32(m, r->a[6] + 6u) + r->d[0]); /* 0x01C018 add.l d0,$6(a6) */
    return 0;                                         /* 0x01C01C bra.w 0x01C032 */
}
