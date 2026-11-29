/* ROM 0x158B64: re-arm an object's script -- store the next script PC
 * 0x158D8C into +0x1C, point +0x20 at the object's own 0x34-byte scratch
 * block, clear the +0x44 word, then tail-jump through 0x3AA6
 * (move.l $18(a4),a0 ; jmp (a0)):
 *
 *   158B64  move.l #$158D8C,$1C(a4)
 *   158B6C  lea.l $34(a4),a0
 *   158B70  move.l a0,$20(a4)
 *   158B74  clr.w $44(a4)
 *   158B78  jmp $3AA6.w
 *
 * The capture stops at the jump (F3_EXIT=3AA6 F3_INJECT_ABORT=1), so A0 is
 * still $34(a4): the target is the object's own +0x18 handler. */
#include "ea_auto.h"

int Ea_158B64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x1Cu, 0x00158D8Cu);               /* 0x158B64 */
    r->a[0] = a4 + 0x34u;                           /* 0x158B6C lea.l $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                   /* 0x158B70 */
    wr16(m, a4 + 0x44u, 0u);                        /* 0x158B74 clr.w */
    return 0;
}
