/* ROM 0x0045DC: the "clear" arm of the 0x45B2 collision query: return 0.
 *
 *   0045B2  move.w $46(A4),D0 ; move.w $4A(A4),D1 ; addq.w #1,D1
 *   0045BC  jsr 0xBD546        ; box query, D0 = -1 / 0 / 1 / 2
 *   0045C2  blt  0x45D6        ; -1: no box      -> move.w #-1,D0
 *   0045C6  beq  0x45DC        ;  0: no overlap  -> move.w #0,D0  (THIS ENTRY)
 *   0045CA  cmpi.w #2,D0 ...
 *
 * 0x45DC is the beq target: the tail that answers 0 and returns.  Only the
 * low word of D0 is cleared (the high word survives), and only the return
 * address is popped:
 *
 *   0045DC  move.w #$0,D0
 *   0045E0  rts
 */
#include "ea_auto.h"

int Ea_0045DC(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0u;   /* 0x0045DC move.w #$0,D0 */
    r->a[7] += 4u;                            /* 0x0045E0 rts */
    return 0;
}
