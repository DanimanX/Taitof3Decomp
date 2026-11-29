/* ROM 0x005CBE: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x005CBE: the stackless epilogue of the EEPROM block writer at 0x5C72 --
 * it pops the D2/A6 that 0x5C72's `movem.l d2/a6,-(a7)` prologue saved and
 * returns to 0x5C72's caller.
 *
 *   005CBE  movem.l (a7)+, D2/A6      (mask 0x4004 = 4C DF 40 04; SP += 8)
 *   005CC2  rts                       (SP += 4)
 *
 * 0x5C72 is entered only by `jsr 0x5C72` from 0x6244 (return to 0x624A) and
 * 0x6636 (return to 0x663C), and reaches this tail as an A6 continuation:
 * `lea 0x5CBE(pc),A6` at 0x5CAC, then `jmp 0x5DC4` (the bit-bang helper), which
 * comes back with `jmp (a6)`. So on entry the frame is
 *
 *   [SP+0] saved D2      [SP+4] saved A6      [SP+8] return address
 *
 * and the routine restores exactly those two registers before the rts.
 *
 * Nothing in Work RAM is read or written; only D2, A6 and SP are observable,
 * SP ending at the entry SP + 12. */
#include "ea_auto.h"

int Ea_005CBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->d[2] = rd32(m, sp + 0u);                     /* 0x005CBE movem.l (a7)+,d2/a6 */
    r->a[6] = rd32(m, sp + 4u);                     /* 0x005CBE same movem, second pop */
    r->a[7] = sp + 12u;                             /* 8 popped + 4 for the rts */
    return 0;
}
