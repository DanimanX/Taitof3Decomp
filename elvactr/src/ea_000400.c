/* ROM 0x000400: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x000400: Exc_Spurious — the shared "unassigned exception" return. The
 * ROM vector table installs 0x000400 as the handler for vectors 0x18 (spurious
 * interrupt), 0x19, 0x1C, 0x1E, 0x1F and 0x40-0xFF, and nothing in the 2 MiB
 * image jsr/bsr/lea's it, so it is entered only as an exception. The body is a
 * single instruction:
 *
 *   000400  rte            ; pop SR.w, PC.l and the 16-bit vector word (8 bytes)
 *
 * The 68020 format-0 frame is 8 bytes: SR at entry SP, PC.l at SP+2, the vector
 * word at SP+6. No data/address register and no byte of RAM changes: the only
 * effects are SR, PC and A7 = entry SP + 8. */
#include "ea_auto.h"

int Ea_000400(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->sr = rd16(m, sp);                           /* 0x000400 rte: SR word */
    r->pc = rd32(m, sp + 2u);                      /* ... PC long ... */
    r->a[7] = sp + 8u;                             /* ... and the vector word */
    return 0;
}
