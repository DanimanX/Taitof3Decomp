/* ROM 0x16A6A2: player-script thunk that installs pose/animation descriptor
 * 0x36D8A as the current actor's script pointer at A4+0xF2 (the field the
 * script runner at 0x16A19C reloads with `movea.l $F2(A4),A0`).
 *
 *   16A6A2  move.l  #$36D8A,$F2(A4)
 *   16A6AA  rts
 *
 * A4 is the only input; no register is modified, only the long at A4+0xF2. */
#include "ea_auto.h"

int Ea_16A6A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x00F2u, 0x00036D8Au);            /* 0x16A6A2 */
    r->a[7] += 4u;                                 /* 0x16A6AA rts */
    return 0;
}
