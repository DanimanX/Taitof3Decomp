/* ROM 0x164414: setter thunk -- store the constant 2 into the word at
 * A5+0x1C10 (0x409C10), the camera/scroll step of the A5+0x1C10 driver chain.
 *
 *   164414  move.w #$2,$1C10(a5)
 *   16441A  rts
 *
 * Same shape as the verified sibling thunks 0x164404/0x16440C/0x16441C (..-4)
 * that live next to it; the value 2 is this row's entry. It is never the target
 * of a static jsr/bsr/jmp: its address appears once in the ROM, as data at
 * 0x164876 in the command block 0x16479x..0x1648xx that also lists those
 * siblings, and the follower code (0x1642xx, 0x16444C) only ever installs
 * 0x164350/0x16438A/0x1643C4/0x1643D0, so gameplay never runs this row. No
 * input is read: the only effect is the one 16-bit write, and every register
 * comes back unchanged. */
#include "ea_auto.h"

int Ea_164414(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x1C10u, 2u);                     /* 0x164414 move.w #$2,$1C10(a5) */

    r->a[7] += 4u;                                 /* the rts pops the caller's PC */
    return 0;
}
