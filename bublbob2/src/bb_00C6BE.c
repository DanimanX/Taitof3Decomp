/* ROM 0x00C6BE: continuation of the round-intro handler 0x00C6A0 right after
 * the Line-A $A011 message call: drop its 8 bytes of arguments and set the
 * "round banner already shown" byte A5+0x201. The code then falls into
 * 0x00C6C6 (tst.w A5+0x19A) which belongs to the surrounding routine.
 * Capture: injected call, exit PC 0x00C6C6 (the next instruction), so the
 * fragment ends with a7 = entry SP + 8 and does not rts. */
#include "bb_auto.h"

int Bb_00C6BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 8u;                             /* 0x00C6BE addq.l #8,a7 */
    wr8(m, a5 + 0x201u, 1u);                   /* 0x00C6C0 move.b #$1,$201(a5) */
    /* 0x00C6C6: end of the captured fragment (tst.w $19a(a5) is the caller's) */
    return 0;
}
