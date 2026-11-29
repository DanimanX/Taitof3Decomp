/* ROM 0x0BF470: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0BF470: bare rts -- slot 3 of the 8-long dispatch table at 0xBF424
 * (`jmp ([$bf424,pc,d0.w*4])` at 0x0BF41C inside the per-frame dispatcher
 * 0x0BF416, itself `bsr.w`-called from 0x0BE2BC in 0x0BE28A).  The whole
 * routine is the two bytes 4E 75 (functions.tsv: FUN_000bf470 size 2):
 *
 *   0BF416  jsr    $C5778          ; D0 = clamp(word 0x401EFC = A5-$6104)
 *   0BF41C  jmp    ([$bf424,pc,d0.w*4])
 *   0BF424  .long 0BF446, 0BF444, 0BF444, 0BF470, 0BF444, 0BF444, 0BF444, 0BF444
 *                   slot0  slot1  slot2  slot3 <- this address
 *   0BF444  4E75   rts            <- shared no-op for slots 1,2,4,5,6,7
 *   0BF446  tst.w $1bce(a5)...    <- slot 0, the only handler with a body
 *   0BF470  4E75   rts            <- slot 3
 *
 * Slot 3 is an ordinary, game-selectable stage mode: 0x0A3E60 writes the word
 * at 0x401EFC (A5-$6104) from the 7-entry table at 0x0A3E78 = {0,2,1,3,4,5,6}
 * as its counter (A5-$6102) runs 0..6, and 0x0BF444's recipe confirms the
 * dispatcher runs those indices naturally from gameplay.
 *
 * Nothing is read, written or computed: the only effect is the rts popping the
 * caller's return address (the dispatcher's own return site 0x0BE2C0).  The
 * natural capture in work/recipes/0BF470.env shows exactly that: SP +4, every
 * general register unchanged, zero differing bytes in Work RAM, gfx, sprite
 * and sound DPRAM. */
#include "ea_auto.h"

int Ea_0BF470(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                 /* 0x0BF470 rts pops the caller's PC */
    return 0;
}
