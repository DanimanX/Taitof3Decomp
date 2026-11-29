/* ROM 0x131BD6: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x131BD6: bare `rts` (4E 75). Two roles in the elevator spawner
 * (0x131ACA / body at 0x131AF4) and nothing else:
 *
 *   - the routine's own late exit:
 *       131ACE  bgt.w $131BD6    ; frame counter A5+0x34EE still > 0
 *       131BD2  dbra  D7,$131AF4 ; loop exhausted -> falls into 0x131BD6
 *   - entry 0 of the four-long handler table at 0x131BD8
 *     { 131BD6, 131BE8, 131BF4, 131C04 }, selected by rng&3 at
 *       131B12  andi.w #3,D0 ; 131B16 movea.l (A1,D0.w*4),A2 ; 131B1A jsr (A2)
 *     so it is also the "leave the 3-word cell alone" no-op handler.
 *
 * Executing from 0x131BD6 is exactly one instruction, so the only state
 * change is the rts popping the return address (A7 += 4). Work RAM, D0-D7
 * and A0-A6 are untouched; the cell at A0 (0x40B4F4) keeps its words. */
#include "ea_auto.h"

int Ea_131BD6(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                     /* 0x131BD6 rts */
    return 0;
}
