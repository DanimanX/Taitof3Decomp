/* ROM 0x0045D0: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0045D0: the "anything else" arm of the point-in-box query that starts
 * at 0x0045B2.  0xBD546 answers -1 / 0 / 1 / 2; -1 becomes D0=-1 (0x45D6),
 * 0 becomes D0=0 (0x45DC), 2 branches at 0x45CE to 0x45D4, and every other
 * answer falls through to here:
 *
 *   0045D0  bra.w $45e0
 *   0045E0  rts
 *
 * Both 0x45D0 and 0x45D4 land on the same bare rts, so this entry writes no
 * register and no memory: its only effect is the rts popping the 4-byte return
 * address (A7 = entry SP + 4).  Ghidra lists it as thunk_FUN_000045e0, 4 bytes,
 * and no jsr/bsr/jmp/lea anywhere in the 2 MiB ROM targets 0x45D0; the only way
 * into it is that fall-through (or an injected call, as in the capture). */
#include "ea_auto.h"

int Ea_0045D0(const f3mem_t *m, f3regs_t *r)
{
    (void)m;                /* the routine reads and writes no memory */

    r->a[7] += 4u;          /* 0x0045D0 bra.w 0x45E0 ; 0x0045E0 rts */
    return 0;
}
