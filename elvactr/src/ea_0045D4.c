/* ROM 0x0045D4: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0045D4: 2-byte thunk -- bra.s 0x45E0, where 0x45E0 is a bare rts.
 * Entered as a routine it does nothing but pop the return address:
 * D0..D7 and A0..A6 unchanged, no memory read or write, SP += 4.
 *
 *   0045D4  600a   bra.s   $45E0
 *   0045E0  4e75   rts
 *
 * (0x0045D0 is the same thunk two bytes earlier: bra.w $45E0.) */
#include "ea_auto.h"

int Ea_0045D4(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] = r->a[7] + 4u;                        /* 0x0045D4 bra.s 0x45E0 ; rts */
    return 0;
}
