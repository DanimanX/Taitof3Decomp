/* ROM 0x0E9BE2: 68020 trace-exception stub — save A0, load the trace message
 * string 0x0EA1C5 and jump into the shared text-op tail 0x0E9BF6 (Bb_0E9BF6:
 * fill the text row through 0x00A7A0, clear the character map with Line-A
 * 0xA002 and queue the 0xA008 draw with the string as argument). The capture
 * stops at 0x0E9C0A, before the argument pushes, with A0 = 0x0EA1C5 and the
 * pushed A0 still at SP-4 (SP = entry SP - 4). */
#include "bb_auto.h"

int Bb_0E9BE2(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 4u;                             /* 0x0E9BE2 move.l a0,-(a7) */
    wr32(m, r->a[7], r->a[0]);
    r->a[0] = 0x000EA1C5u;                     /* 0x0E9BE4 lea.l $ea1c5(pc),a0 */
    return Bb_0E9BF6(m, r);                    /* 0x0E9BE8 bra.w $e9bf6 */
}
