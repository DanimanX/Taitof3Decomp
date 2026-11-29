/* ROM 0x16A6DE: install the long 0x36DDE (an object part/script descriptor in
 * ROM) into the d16 field at A4+0xF2, i.e. the state stub a data-driven object
 * table uses to point its context at the next descriptor:
 *
 *   16A6DE  move.l #$36DDE,$F2(A4)
 *   16A6E6  rts
 *
 * No other register or memory byte changes; A4 is the object context in Work
 * RAM, so the store lands at A4+0xF2. */
#include "ea_auto.h"

int Ea_16A6DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x00F2u, 0x00036DDEu);           /* 0x16A6DE move.l #$36DDE,$F2(A4) */
    r->a[7] += 4u;                                /* 0x16A6E6 rts pops the return PC */
    return 0;
}
