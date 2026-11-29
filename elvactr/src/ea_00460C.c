/* ROM 0x00460C: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x00460C: the "body hit" exit of the object probe that starts at 0x45E2.
 * 0x45E2 reads x = word (A4+0x46), y = word (A4+0x4A), probes (x+8,y) when
 * (A4+0xAC) is set and (x-8,y) when it is clear (0x0BD546: 0 none, 1 body box,
 * 2 extra box) and then maps the result:
 *
 *   0045FE  blt  -> 004612  move.w #-1,D0
 *   004602  beq  -> 004618  clr.w D0
 *   004606  cmpi.w #2,D0 ; beq -> 004610
 *   00460C  bra.w $461A                      (D0 = 1: leave it alone)
 *   004610  bra.b $461A                      (D0 = 2: leave it alone)
 *   00461A  rts
 *
 * so the entry 0x460C is the fall-through exit for a body hit: it is just a
 * branch to the shared rts, D0 (= 1) passes through unchanged. No memory is
 * written, no register but A7 changes (the rts pops the 4-byte return). */
#include "ea_auto.h"

int Ea_00460C(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    /* 0x00460C bra.w $461A ; 0x00461A rts (pops the caller's PC) */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
