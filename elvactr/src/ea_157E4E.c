/* ROM 0x157E4E: set the current object's state/timer word at A4+0x44 to 1
 * and return. It is a table handler address (referenced once in ROM, in the
 * 6-byte {state word, handler long} table at 0x157E90 as state 0 ->
 * 0x00157E4E), so it is entered with A4 = the object base, not by jsr:
 *
 *   157E4E  move.w #$1,$44(a4)
 *   157E54  rts
 *
 * Nothing else changes: no data register, no other RAM byte; only the word
 * at A4+0x44 becomes 0x0001 and SP advances by 4 (the rts). */
#include "ea_auto.h"

int Ea_157E4E(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x44u, 1u);              /* 0x157E4E move.w #$1,$44(a4) */

    r->a[7] = r->a[7] + 4u;                    /* 0x157E54 rts */
    return 0;
}
