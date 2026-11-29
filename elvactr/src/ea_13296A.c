/* ROM 0x13296A: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x13296A: mode-0 handler of the 4-entry dispatch table at 0x13295A.
 * It hands the block-copy loop in 0x132902 its destination strides and
 * returns -- no memory is read, none is written, and no branch depends on
 * anything:
 *
 *   13296A  move.w #$4, D2          ; column step: +4 bytes
 *   13296E  move.w #$100, D3        ; row step:   +0x100 bytes
 *   132972  rts
 *
 * Caller (0x132902, "link a6 / movem.l d0-d7/a0-a2", ends rts at 0x132958):
 *   a0 = l[8(a6)]  source,  a1 = l[0xC(a6)]  destination base
 *   d6 = w[0x12(a6)]  type word (reaches the xor mask d5 via 132932 bfins)
 *   d5 = l[0x14(a6)]  mode long, low word cleared at 132922
 *   d0 = w[(a0)+]-1 rows, d1 = w[(a0)+]-1 columns
 *   132922  clr.w d5 ; 132924 bfextu d5{0:2},d4   ; mode = top two bits of d5
 *   132928  lea.l 0x13295A(PC),a2 ; 13292C a2 = (a2,d4.w*4) ; 132930 jsr (a2)
 *   table dumped from elvactr/work/maincpu.bin at 0x13295A (4 longs):
 *     0013296A 00132974 00132982 00132992
 *   after the rts, 13293E..13294E store d6^=d5 at (a1,d7.w), d7 += D2 per
 *   column (132946) and a2 += D3 per row (13294C) -- so D2/D3 are the only
 *   thing this handler produces (handlers 1..3 also adjust A1).
 *
 * The move.w writes keep the HIGH word of both registers, which the capture
 * pins with three pre values: D2/D3 = AAAA0011/BBBB0033, 12340022/56780044,
 * 0DDD0055/0EEE0066 -> post AAAA0004/BBBB0100, 12340004/56780100,
 * 0DDD0004/0EEE0100. */
#include "ea_auto.h"

int Ea_13296A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    (void)m;

    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0004u;      /* 0x13296A move.w #$4,D2   */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0100u;      /* 0x13296E move.w #$100,D3 */

    r->a[7] = sp + 4u;                                /* 0x132972 rts */
    return 0;
}
