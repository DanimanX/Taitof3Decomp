/* ROM 0x0E9BEC: 68020 Line-F (coprocessor) exception stub — save A0, load the
 * "Line-F" message string 0x0EA1EE and jump into the shared text-op tail
 * 0x0E9BF6 (Bb_0E9BF6: fill the text row through 0x00A7A0, clear the character
 * map with Line-A 0xA002 and queue the 0xA008 draw with the string). The
 * capture stops at 0x0E9C0A, before the argument pushes: A0 = 0x0EA1EE and the
 * pushed A0 still at SP-4 (SP = entry SP - 4). */
#include "bb_auto.h"

int Bb_0E9BEC(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 4u;                             /* 0x0E9BEC move.l a0,-(a7) */
    wr32(m, r->a[7], r->a[0]);
    r->a[0] = 0x000EA1EEu;                     /* 0x0E9BEE lea.l $ea1ee(pc),a0 */
    return Bb_0E9BF6(m, r);                    /* 0x0E9BF2 bra.w $e9bf6 */
}
