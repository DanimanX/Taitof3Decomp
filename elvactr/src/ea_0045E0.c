/* ROM 0x0045E0: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0045E0: shared "return" tail of the 0x45B2 box-query routine — a bare rts.
 *
 *   0045B2  move.w $46(A4),D0 ; move.w $4A(A4),D1 ; addq.w #1,D1
 *   0045BC  jsr 0xBD546                 ; box query -> D0 = -1 / 0 / 1 / 2
 *   0045C2  blt.w 0x45D6                ; -1: move.w #-1,D0
 *   0045C6  beq.w 0x45DC                ;  0: move.w #0,D0
 *   0045CA  cmpi.w #2,D0 ; beq 0x45D4   ;  2: (D0 already 2)
 *   0045D0  bra.w 0x45E0                ;  1: -> here
 *   0045D4  bra.b 0x45E0                ;     -> here
 *   0045D6  move.w #-1,D0 ; bra 0x45E0
 *   0045DC  move.w #0,D0                ; (falls through)
 *   0045E0  rts
 *
 * The entry itself contains no instruction but the rts: every arm of the query
 * converges here, so the "function" FUN_000045e0 (functions.tsv, 2 bytes) is
 * just the pop of the return address.  No register is written, no memory is
 * touched; only SP advances by 4.
 *
 *   0045E0  rts
 */
#include "ea_auto.h"

int Ea_0045E0(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->a[7] += 4u;   /* 0x0045E0 rts: pop the return address, nothing else */
    return 0;
}
