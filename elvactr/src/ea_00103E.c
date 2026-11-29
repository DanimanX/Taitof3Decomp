/* ROM 0x00103E: the level-5 autovector interrupt handler (ROM vector table
 * word 0x74 -> 0x00103E, i.e. vector 0x1D / IRQ5). It bumps the 16-bit frame
 * counter at A5-0x7EBC (0x400144) by one and returns from the exception:
 *
 *   00103E  addq.w #1,-$7ebc(a5)   ; ++word[0x400144]
 *   001042  rte                    ; pop the 8-byte format-0 frame
 *
 * No general register is touched; the rte restores SR/PC and drops the frame
 * (A7 = entry SP + 8). */
#include "ea_auto.h"

int Ea_00103E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ctr = r->a[5] - 0x7EBCu;              /* 0x400144 with A5 = 0x408000 */

    wr16(m, ctr, (uint16_t)(rd16(m, ctr) + 1u));   /* 0x00103E addq.w #1,(A5-0x7EBC) */

    r->sr = rd16(m, r->a[7]);                      /* 0x001042 rte: SR word ... */
    r->pc = rd32(m, r->a[7] + 2u);                 /* ... PC long ... */
    r->a[7] += 8u;                                 /* ... and the 16-bit vector word */
    return 0;
}
