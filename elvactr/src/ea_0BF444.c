/* ROM 0x0BF444: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0BF444: a bare `rts` — the two bytes 4E 75. Not a routine with a body:
 * it is the shared no-op handler for six of the eight slots of the long table
 * at ROM 0x0BF424, reached by the dispatcher 0x0BF416 (already translated as
 * Ea_0BF416):
 *
 *   0BF416  4EB9 000C5778   jsr    $C5778.l    ; D0 = clamp(word 0x401EFC, 0, 9)
 *   0BF41C  4EFB 0521 0006  jmp    ([$bf424,pc,d0.w*4])
 *   0BF422  4E71            nop
 *   0BF424  .long 0BF446, 0BF444, 0BF444, 0BF470, 0BF444, 0BF444, 0BF444, 0BF444
 *                   slot 0  slots 1,2   slot 3  slots 4..7  -> this address
 *   0BF444  4E75            rts
 *   0BF446  tst.w -$5556(A5) ...  slot 0, the only handler with a body (42 bytes)
 *   0BF470  4E75            rts    slot 3
 *
 * The table index is the game's own stage word at 0x401EFC (A5-0x6104), which
 * 0x0A3E60 only ever writes 0..6 from the word table at 0x0A3E78
 * {0,2,1,3,4,5,6}, so slots 1,2,4,5,6 — this address — are real, selectable
 * game states, not garbage.  The capture below holds that word at 2 with a
 * per-frame poke, so the entry is the REAL dispatcher `jmp` from the per-frame
 * caller 0x0BE28A (`bsr.w $bf416` at 0x0BE2BC), not an injected call: in all
 * 20 pairs the long at the entry SP is 0x0BE2C0, the instruction after that
 * bsr.
 *
 * The entire effect is popping the return address.  20 pairs, P_play5000:
 * A7 = entry SP + 4 (0x41A22C -> 0x41A230 in every pair), all 15 general
 * registers byte-identical, and 0 differing bytes pre->post in Work RAM
 * (128 KiB), gfx (128 KiB), sprite (64 KiB) and sound DPRAM (2 KiB). */
#include "ea_auto.h"

int Ea_0BF444(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;      /* 0x0BF444 rts: pop the caller's return address */
    return 0;
}
