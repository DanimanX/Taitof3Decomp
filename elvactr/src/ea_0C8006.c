/* ROM 0x0C8006: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0C8006: a bare `rts` -- a disabled/patched-out call slot in the
 * per-frame subsystem tick chain.
 *
 * The whole routine is the instruction at 0x0C8006 (bytes 4E 75; functions.tsv
 * gives FUN_000c8006 size 2):
 *
 *   0C8006  rts
 *
 * Context (dumped from elvactr/work/maincpu.bin):
 *   0C7FFE  51c8 fff0   dbra D0,0C7FF0   (end of the 0x584-stride fill loop)
 *   0C8002  4e75        rts
 *   0C8004  4e75        rts
 *   0C8006  4e75        rts             <- this routine
 *   0C8008  202d 1c3e   move.l 0x1C3E(A5),D0
 *           ...         (a real queue/fill update that uses 0x624630 and
 *                        `beq.b 0C8004` as its early exit; nothing references
 *                        it and it is not in elvactr/work/functions.tsv)
 * The only reference to 0C8006 in the 2 MiB image is the per-frame call in
 * FUN_000C5704:
 *   0C5738  bsr.w 0C80DE
 *   0C573C  bsr.w 0C8006
 *   0C5740  tst.l 0x1C42(A5) ; 0C5746 jsr ([0x1C42,A5])
 * so gameplay reaches it every frame, with no argument and no useful input.
 *
 * Consequence: the routine's only effect is the return itself -- SP += 4 and
 * the popped PC; every register and every byte of memory is unchanged.
 * Captured with the hook on the real bsr site 0C573C (recipe
 * elvactr/work/recipes/0C8006.env): 20 pairs, SP delta +4 in all 20, 0 of
 * 0x500000 Work RAM bytes changed, D0-D7/A0-A6 identical, 20/20 bit-exact.
 * Forcing D0/D1/A0/A1 and two stack args changes nothing (the same values come
 * back and the args are not popped).
 *
 * This cannot have a strong capture: the draft harness (ALLREGS = D0, D1, A0,
 * A1 + WRAM/GFX/SPR/DPRAM, stack window skipped, SP not compared) cannot see
 * an rts, and strata_game.null_passes' baseline is literally `a[7] += 4` --
 * the exact correct translation -- so a do-nothing draft is also 20/20. */
#include "ea_auto.h"

int Ea_0C8006(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] = r->a[7] + 4u;                        /* 0x0C8006 rts: pops the return PC */
    return 0;
}
