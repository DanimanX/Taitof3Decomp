/* ROM 0x005DBC: stackless epilogue of the bit-banged serial-EEPROM routine.
 * The body at 0x005D66 opens with `movem.l d2/a6,-(a7)`, runs the transaction
 * through 0x005DC4 and returns with `jmp (a6)` where A6 was loaded with
 * 0x5DBC (`lea 0x5DBC(PC),A6`). So on entry [SP] = saved D2, [SP+4] = saved
 * A6 and [SP+8] = the caller's return address: this stub puts A0 (the
 * transaction result, set by `movea.l d0,a0` at 0x005DA8) in D0, restores
 * D2/A6 and rts-es to the caller.
 *
 *   005DBC  move.l a0,d0
 *   005DBE  movem.l (a7)+,d2/a6      (mask 0x4004: D2 at [SP], A6 at [SP+4])
 *   005DC2  rts                      ([SP+8], SP ends at entry SP + 12)
 *
 * No memory is written; only D0, D2, A6 and SP change. */
#include "ea_auto.h"

int Ea_005DBC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->d[0] = r->a[0];                         /* 0x005DBC move.l a0,d0 */
    r->d[2] = rd32(m, sp + 0u);                /* 0x005DBE movem.l (a7)+,d2 */
    r->a[6] = rd32(m, sp + 4u);                /*          ... ,a6 */
    r->a[7] = sp + 12u;                        /* 0x005DC2 rts pops the caller's PC */
    return 0;
}
