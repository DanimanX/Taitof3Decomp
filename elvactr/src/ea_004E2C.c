/* ROM 0x004E2C: add 0x4000 to the long counter at A5-0x610E (0x401EF2) and
 * return. No data register or address register is touched; only that Work RAM
 * long and the CCR change:
 *
 *   004E2C  addi.l #$4000,-$610E(A5)
 *   004E34  rts
 *
 * A5 = 0x408000, so -$610E(A5) = 0x401EF2. The add wraps modulo 2^32 and the
 * long is big-endian (unaligned store at a word-aligned address). */
#include "ea_auto.h"

int Ea_004E2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t addr = a5 - 0x610Eu;                  /* 0x401EF2 */
    uint32_t v = rd32(m, addr);

    v += 0x4000u;                                  /* 0x004E2C addi.l */
    wr32(m, addr, v);

    r->a[7] += 4u;                                 /* 0x004E34 rts pops PC */
    return 0;
}
