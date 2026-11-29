/* ROM 0x000C16: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x000C16: bare rts — the "queue empty" arm of the colour-upload
 * dispatcher at 0x000C0C:
 *
 *   000C0C  move.w $417242.l,d0
 *   000C12  jmp    $c16(pc,d0.w)      ; base = ext word 0xC14 + disp 2
 *
 * d0 = 0 lands here (0xC18 + 0), d0 = 2 lands on the real upload at 0xC18.
 * The whole routine is one instruction, so the only state it changes is SP:
 * the rts pops the return address. */
#include "ea_auto.h"

int Ea_000C16(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                 /* 0x000C16 rts */
    return 0;
}
