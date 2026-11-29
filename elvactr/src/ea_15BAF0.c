/* ROM 0x15BAF0: set the object's animation counters (60 frames, phases 0) and
 * copy the two globals at A5+$1BC4/$1BC6 into $DE(a4)/$E0(a4):
 *
 *   15BAF0  move.w #$3c,$56(a4)
 *   15BAF6  move.w #$0,$52(a4)
 *   15BAFC  move.w #$0,$54(a4)
 *   15BB02  move.w $1bc4(a5),$de(a4)
 *   15BB08  move.w $1bc6(a5),$e0(a4)
 *   15BB0E  rts */
#include "ea_auto.h"

int Ea_15BAF0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    wr16(m, a4 + 0x56u, 0x003Cu);                    /* 0x15BAF0 */
    wr16(m, a4 + 0x52u, 0u);                         /* 0x15BAF6 */
    wr16(m, a4 + 0x54u, 0u);                         /* 0x15BAFC */
    wr16(m, a4 + 0xDEu, rd16(m, a5 + 0x1BC4u));      /* 0x15BB02 */
    wr16(m, a4 + 0xE0u, rd16(m, a5 + 0x1BC6u));      /* 0x15BB08 */

    r->a[7] = sp + 4u;                               /* 0x15BB0E rts */
    return 0;
}
