/* ROM 0x14FCDA: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x14FCDA: bare `rts` — the shared return of the task-state check at
 * 0x14FCCA (`movea.l $4(A4),A0 ; tst.w $10(A0) ; beq.w 0x14FCDA ;
 * subq.w #1,$56(A4) ; 0x14FCDA rts`). The 2-byte entry does nothing but pop the
 * return address: no register, no memory, no condition code changes.
 *
 * Static scan of the whole 2 MiB maincpu.bin: no jsr/bsr/bra (abs.l, pc-rel or
 * .s/.w displacement) targets 0x14FCDA, and the longword 0x0014FCDA does not
 * appear anywhere (not even in a jump table). The entry exists only because
 * MAME executed the 0x14FCD2 `beq.w` target.
 *
 *   14FCCA  206c 0004            movea.l $4(a4),a0
 *   14FCCE  4a68 0010            tst.w $10(a0)
 *   14FCD2  6700 0006            beq.w 0x14FCDA
 *   14FCD6  536c 0056            subq.w #1,$56(a4)
 *   14FCDA  4e75                 rts
 *
 * Consequence for the capture: the correct translation is exactly "SP += 4",
 * which is also the checker's empty-function baseline (scripts/strata_game.py
 * null_passes: `r->a[7] += 4u; return 0;`). No register or memory state can
 * make this body observe anything, so no capture of this entry can ever be
 * "strong": the correct translation and the empty function are the same
 * function. That is a property of the 2-byte body, not of the input choice.
 */
#include "ea_auto.h"

int Ea_14FCDA(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->a[7] += 4u;                                 /* 0x14FCDA rts pops the PC */
    return 0;
}
