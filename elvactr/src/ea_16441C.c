/* ROM 0x16441C: seed the camera/scroll step word at A5+0x1C10 (0x409C10)
 * with 1. One of the small setter thunks 0x164404..0x16443A that install a
 * constant into that word (this one is referenced only as data, at 0x164896
 * and 0x1648B6 in the command table at 0x16479x..0x1648xx, so gameplay never
 * jumps here):
 *
 *   16441C  move.w  #$1, $1c10(a5)
 *   164422  rts
 *
 * It reads no register and sets no condition codes: the whole effect is the
 * single 16-bit store. */
#include "ea_auto.h"

int Ea_16441C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    wr16(m, r->a[5] + 0x1C10u, 1u);                /* 0x16441C move.w #$1,$1c10(a5) */

    r->a[7] = sp + 4u;                              /* 0x164422 rts pops the return PC */
    return 0;
}
