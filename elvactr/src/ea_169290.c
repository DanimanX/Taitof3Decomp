/* ROM 0x169290: object state re-arm — stores $FFFF in the A4+0x56 word (anim /
 * state flag) and, only when the A4+0xCE word is non-zero, also sets the
 * A4+0x96 state/timer word to $12.  No registers are touched; the rts pops
 * the return address.
 *
 *   169290  move.w #$FFFF,$56(A4)
 *   169296  tst.w  $CE(A4)
 *   16929A  beq.b  1692A2
 *   16929C  move.w #$12,$96(A4)
 *   1692A2  rts
 *
 * Sibling state handlers that seed the same fields (0x169240 sets $CE=0x60,
 * 0x169272 computes $96 from $CE) show the family convention: A4 is the
 * object record, so both stores are word-sized into a signed-offset field. */
#include "ea_auto.h"

int Ea_169290(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x56u, 0xFFFFu);              /* 169290 move.w #$ffff,$56(a4) */

    if (rd16(m, a4 + 0xCEu) != 0)              /* 169296 tst.w $ce(a4) ; 16929A beq */
        wr16(m, a4 + 0x96u, 0x0012u);          /* 16929C move.w #$12,$96(a4) */

    r->a[7] += 4u;                             /* 1692A2 rts pops the caller's PC */
    return 0;
}
