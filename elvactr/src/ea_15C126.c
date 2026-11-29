/* ROM 0x15C126: arm an object's script -- store the next script PC 0x15C1D2
 * into +0x1C, point +0x20 at the object's own 0x34-byte scratch block and
 * clear the +0x44 word, then branch into the shared state body at 0x15C166:
 *
 *   15C126  move.l #$15C1D2,$1C(a4)
 *   15C12E  lea.l $34(a4),a0
 *   15C132  move.l a0,$20(a4)
 *   15C136  clr.w $44(a4)
 *   15C13A  bra.b $15C166
 *
 * The capture stops at the branch (F3_EXIT=15C166 F3_INJECT_ABORT=1): the body
 * from 0x15C166 on is shared code (it re-clears +0x44, sets +0x5E/+0x4E/
 * +0x56/+0x52/+0x54 and tail-jumps 0x3A4A), not part of this routine. */
#include "ea_auto.h"

int Ea_15C126(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x1Cu, 0x0015C1D2u);               /* 0x15C126 */
    r->a[0] = a4 + 0x34u;                           /* 0x15C12E lea.l $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                   /* 0x15C132 */
    wr16(m, a4 + 0x44u, 0u);                        /* 0x15C136 clr.w $44(a4) */
    return 0;
}
